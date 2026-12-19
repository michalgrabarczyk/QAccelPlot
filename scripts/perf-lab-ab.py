#!/usr/bin/env python3
#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
"""Compares two builds of the Performance Lab by running their benchmark mode in alternation.

    python scripts/perf-lab-ab.py build-main/Release/QAccelPlotExamplePerformance.exe \\
        build/Release/QAccelPlotExamplePerformance.exe --rounds 5 -- --page lineCurve --count 2000000

Each round runs both builds with the same benchmark arguments, the ones after "--", and swaps
which build goes first every round, so the machine's drift does not favor one build. Prints the
median of each summary metric for each build and the change from A to B. The JSON reports stay
in --output-dir.
"""

from __future__ import annotations

import argparse
import json
import pathlib
import statistics
import subprocess
import sys
import tempfile

# Summary metrics of the benchmark report, in the order the lab's panel shows them.
METRICS = [
    "fps",
    "frameP50Ms",
    "frameP95Ms",
    "frameP99Ms",
    "frameMaxMs",
    "onePercentLowFps",
    "hitchesPerMinute",
    "missedRefreshesPerSecond",
    "dataToScreenP50Ms",
    "dataToScreenP95Ms",
    "guiMs",
    "syncMs",
    "renderMs",
    "swapMs",
    "gpuMs",
    "guiIdle",
    "processCpu",
    "updateRate",
    "allPresentsFps",
    "dataCopyMs",
    "coldCostMs",
    "datasetBytes",
]

# Options the benchmark arguments may not hold, and why.
RESERVED_OPTIONS = {
    "--benchmark": "the script sets it",
    "--ramp": "a ramp report has no summary to compare",
    "--screenshot": "a screenshot run writes no report",
}


def parse_arguments() -> argparse.Namespace:
    # Everything after "--" goes to the lab, so options of this script may come before or after the builds.
    script_arguments, lab_arguments = sys.argv[1:], []
    if "--" in script_arguments:
        separator = script_arguments.index("--")
        script_arguments, lab_arguments = script_arguments[:separator], script_arguments[separator + 1 :]

    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
        usage="%(prog)s [-h] [--rounds N] [--output-dir DIR] build_a build_b -- [benchmark arguments]",
    )
    parser.add_argument("build_a", type=pathlib.Path, help="Performance Lab executable A, usually the baseline")
    parser.add_argument("build_b", type=pathlib.Path, help="Performance Lab executable B")
    parser.add_argument("--rounds", type=int, default=5, help="runs of each build (default: 5)")
    parser.add_argument("--output-dir", type=pathlib.Path, help="directory for the JSON reports (default: a new temporary directory)")
    arguments = parser.parse_args(script_arguments)
    arguments.lab_arguments = lab_arguments
    if arguments.rounds < 1:
        parser.error("--rounds requires at least 1")
    for argument in lab_arguments:
        name = argument.split("=", 1)[0]
        if name in RESERVED_OPTIONS:
            parser.error(f"{name} is not allowed in the benchmark arguments: {RESERVED_OPTIONS[name]}")
    for build in (arguments.build_a, arguments.build_b):
        if not build.is_file():
            parser.error(f"{build} is not a file")
    return arguments


def run_benchmark(build: pathlib.Path, lab_arguments: list[str], report: pathlib.Path) -> dict:
    """Runs one benchmark of build and returns the summary of its report."""
    command = [str(build), *lab_arguments, "--benchmark", str(report)]
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError(f"{build} exited with status {result.returncode}:\n{result.stderr.strip()}")
    return json.loads(report.read_text(encoding="utf-8"))["summary"]


def median(summaries: list[dict], metric: str) -> float | None:
    """Returns the median of metric over the summaries that have a value for it."""
    values = [summary[metric] for summary in summaries if summary.get(metric) is not None]
    return statistics.median(values) if values else None


def format_value(value: float | None) -> str:
    if value is None:
        return "n/a"
    return f"{value:.0f}" if abs(value) >= 1000 else f"{value:.3g}"


def format_change(a: float | None, b: float | None) -> str:
    if a is None or b is None or a == 0:
        return ""
    return f"{(b - a) / abs(a) * 100:+.1f}%"


def print_table(summaries: dict[str, list[dict]]) -> None:
    rows = [("metric", "A", "B", "B vs A")]
    for metric in METRICS:
        a = median(summaries["A"], metric)
        b = median(summaries["B"], metric)
        rows.append((metric, format_value(a), format_value(b), format_change(a, b)))
    widths = [max(len(row[column]) for row in rows) for column in range(4)]
    for row in rows:
        print(f"{row[0]:<{widths[0]}}  {row[1]:>{widths[1]}}  {row[2]:>{widths[2]}}  {row[3]:>{widths[3]}}")


def main() -> int:
    arguments = parse_arguments()
    output_dir = arguments.output_dir or pathlib.Path(tempfile.mkdtemp(prefix="perf-lab-ab-"))
    output_dir.mkdir(parents=True, exist_ok=True)
    builds = {"A": arguments.build_a, "B": arguments.build_b}
    summaries: dict[str, list[dict]] = {"A": [], "B": []}

    for round_index in range(1, arguments.rounds + 1):
        order = ["A", "B"] if round_index % 2 == 1 else ["B", "A"]
        for label in order:
            print(f"Round {round_index}/{arguments.rounds}: {label}", file=sys.stderr, flush=True)
            report = output_dir / f"{label.lower()}-{round_index}.json"
            try:
                summaries[label].append(run_benchmark(builds[label], arguments.lab_arguments, report))
            except RuntimeError as error:
                print(error, file=sys.stderr)
                return 1

    print(f"A: {arguments.build_a}")
    print(f"B: {arguments.build_b}")
    print(f"Medians of {arguments.rounds} runs each; reports in {output_dir}")
    print()
    print_table(summaries)
    return 0


if __name__ == "__main__":
    sys.exit(main())
