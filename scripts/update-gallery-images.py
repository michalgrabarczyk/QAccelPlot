#!/usr/bin/env python3
#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
"""Regenerates the example gallery images in docs/guide/assets/examples from a build.

    py scripts/update-gallery-images.py build --qt-dir C:/Qt/6.7.3/msvc2022_64
    py scripts/update-gallery-images.py build quickstart histogram

Each <name>.webp belongs to the example target QAccelPlotExample<Name in CamelCase>
(bar_chart -> QAccelPlotExampleBarChart), found anywhere under the build directory.
The script runs it with --screenshot, which opens a window, then scales the PNG to
the gallery width and encodes it as lossy WebP with ffmpeg (libwebp). ffmpeg is taken
from --ffmpeg, the FFMPEG environment variable, or PATH.
"""

from __future__ import annotations

import argparse
import os
import pathlib
import shutil
import subprocess
import sys
import tempfile

GALLERY = pathlib.Path(__file__).resolve().parent.parent / "docs" / "guide" / "assets" / "examples"


def parse_arguments() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("build", type=pathlib.Path, help="build directory configured with -DQACCELPLOT_BUILD_EXAMPLES=ON")
    parser.add_argument("examples", nargs="*", help="gallery image names without .webp, such as bar_chart (default: all)")
    parser.add_argument("--qt-dir", type=pathlib.Path, help="Qt kit whose bin directory is put first on PATH")
    parser.add_argument("--output", type=pathlib.Path, default=GALLERY, help="directory to write the WebP files to (default: the gallery)")
    parser.add_argument("--width", type=int, default=720, help="image width in pixels, keeping the aspect ratio (default: 720)")
    parser.add_argument("--quality", type=int, default=80, help="WebP quality, 0 to 100 (default: 80)")
    parser.add_argument("--ffmpeg", help="path to ffmpeg")
    return parser.parse_args()


def target_name(example: str) -> str:
    return "QAccelPlotExample" + "".join(part.capitalize() for part in example.split("_"))


def find_executable(build: pathlib.Path, target: str) -> pathlib.Path | None:
    names = {target, target + ".exe"}
    matches = [path for path in build.rglob(target + "*") if path.name in names and path.is_file()]
    return max(matches, key=lambda path: path.stat().st_mtime, default=None)


def main() -> int:
    arguments = parse_arguments()
    ffmpeg = arguments.ffmpeg or os.environ.get("FFMPEG") or shutil.which("ffmpeg")
    if not ffmpeg:
        print("ffmpeg was not found. Install it, or pass --ffmpeg.", file=sys.stderr)
        return 1
    environment = dict(os.environ)
    if arguments.qt_dir:
        environment["PATH"] = str(arguments.qt_dir / "bin") + os.pathsep + environment.get("PATH", "")

    known = sorted(path.stem for path in GALLERY.glob("*.webp"))
    examples = arguments.examples or known
    unknown = [example for example in examples if example not in known]
    if unknown:
        print(f"No gallery image for: {', '.join(unknown)}. Known: {', '.join(known)}", file=sys.stderr)
        return 1

    arguments.output.mkdir(parents=True, exist_ok=True)
    failures = []
    with tempfile.TemporaryDirectory() as temporary:
        for example in examples:
            executable = find_executable(arguments.build, target_name(example))
            if not executable:
                failures.append(f"{example}: {target_name(example)} is not built in {arguments.build}")
                continue
            png = pathlib.Path(temporary) / f"{example}.png"
            webp = arguments.output / f"{example}.webp"
            run = subprocess.run([str(executable), "--screenshot", str(png)], env=environment, capture_output=True, text=True)
            if run.returncode != 0 or not png.is_file():
                failures.append(f"{example}: screenshot failed\n{run.stdout}{run.stderr}")
                continue
            # ffmpeg's -1 keeps the aspect ratio; flags=lanczos keeps text sharp when downscaling.
            subprocess.run(
                [
                    ffmpeg,
                    "-hide_banner",
                    "-loglevel",
                    "error",
                    "-y",
                    "-i",
                    str(png),
                    "-vf",
                    f"scale={arguments.width}:-1:flags=lanczos",
                    "-c:v",
                    "libwebp",
                    "-quality",
                    str(arguments.quality),
                    "-compression_level",
                    "6",
                    str(webp),
                ],
                check=True,
            )
            print(f"{webp}: {webp.stat().st_size / 1e3:.1f} kB")

    for failure in failures:
        print(failure, file=sys.stderr)
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
