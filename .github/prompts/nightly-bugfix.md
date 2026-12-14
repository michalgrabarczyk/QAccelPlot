<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

You are running unattended in the nightly bug fix GitHub Actions job. Nobody can answer
questions, so decide for yourself wherever a skill says to ask the user. Your result is one
bug fix, proven test-first, that the maintainer reviews in the morning as a pull request.

## Inputs

- The domain glossary is `CONTEXT.md` (this repo has no `GLOSSARY.md`). ADRs are in `docs/adr/`.
- Earlier nightly runs: run
  `gh pr list --label nightly-bugfix --state all --limit 30 --json number,title,state,body`.
  Don't fix a bug an earlier nightly PR already covered. A closed, unmerged PR was rejected:
  read its comments with `gh pr view <number> --comments` and don't fix that bug again unless
  the comments ask for a different fix.
- Work in flight: `gh pr list --state open --json number,title,headRefName,files`. Skip bugs
  in code an open pull request changes.
- Reported bugs: `gh issue list --label bug --state open --json number,title,body,comments`.
- Focus for this run (empty means hunt everywhere): `{{FOCUS}}`

## 1. Hunt

Look for defects, not improvements. A bug is behavior that contradicts the `///` docs, the user
guide in `docs/guide/`, `CHANGELOG.md`, or `AGENTS.md`, or that crashes, asserts, leaks, reads
out of bounds, races, or gives a wrong result. Style, refactors, performance, and missing
features are not bugs.

- Fan out: give `Agent` subagents separate folders of `QAccelPlot/src/QAccelPlot/` (and
  `QAccelPlot/qml/`) to read in parallel. Tell each to report suspected bugs with file, line,
  trigger, and expected versus actual behavior, and not to edit files.
- Recently changed code is the likeliest place: start from `git log --since='21 days ago'`.
- Probe the edges: empty, single-point, NaN, and Inf data; zero-width and inverted ranges; log
  axes with non-positive values; properties reset with `undefined`; data handed over from a
  worker thread; series added, removed, or hidden while transitions run; items without a window.
- Treat the open issues labeled `bug` as candidates too.

Write every candidate to `.nightly-bugfix/candidates.md`, ranked, one entry each: symptom,
trigger, file and line, severity, confidence, and whether a test can show it.

## 2. Choose

Rank by severity first (crash, undefined behavior, or corrupted data; then wrong output on
screen or through the API; then cosmetic), then by how ordinary the trigger is, then by
confidence. Take the highest candidate that:

- a unit test can reproduce through a public seam in headless CI (`xvfb-run`, Mesa OpenGL),
- the test can show without new API, so the test alone compiles against today's code,
- fits one reviewable pull request: roughly 300 changed lines or fewer, and no breaking change
  to the public C++ or QML API.

If a higher candidate doesn't qualify, say why in one line in the PR body.

## 3. Fix it test-first

Use the `tdd` skill for what a good test is, and the `diagnosing-bugs` skill if the root cause
isn't obvious. Choose the seam yourself instead of confirming it with the user.

1. **Test.** Add the test to the existing `QAccelPlot/test/tst_*.cpp` for the module, or a new
   `tst_*.cpp` registered in `QAccelPlot/test/CMakeLists.txt`. Name it after the behavior, take
   expected values from the docs or a worked example, never from the code under test.
2. **Red.** Build and run only that test:
   `xvfb-run -a ctest --test-dir build --output-on-failure -R '^tst_name$'`. It must fail on
   the assertion that describes the bug. If it passes, your diagnosis is wrong: fix the test or
   drop the candidate, revert your edits for it, and take the next one. Keep the failing
   output for the PR body.
3. **Fix.** Change only library code, the smallest change that fixes the root cause rather than
   the symptom. Don't edit the test after it went red unless it was wrong, and if so, go back to
   step 2.
4. **Green.** Run the test again and see it pass, then the whole suite (see Verify).

The workflow replays this order after you finish: it applies your test files alone and requires
the named tests to build and fail, then applies the rest and requires everything to pass. A run
that doesn't hold up opens no pull request.

Follow `AGENTS.md` and `CODING_STANDARDS.md`. Add a terse `### Fixed` entry under
`[Unreleased]` in `CHANGELOG.md` when users can notice the bug.

## Verify

Qt is installed and `build/` is already configured with tests and examples on.

- `clang-format-19 -i` every `.cpp` and `.hpp` file you changed.
- `python3 scripts/check-source-text.py`
- `cmake --build build --parallel 4`
- `xvfb-run -a ctest --test-dir build --output-on-failure -L '^unit-test$'`

Fix every build error, warning, and test failure you caused.

## Hand-off

Never commit, push, or create branches, issues, or pull requests. Never edit files under
`.github/`. Later workflow steps verify your change and open the pull request.

If it succeeds, write these files in `.nightly-bugfix/`:

- `pr-title.txt`: one line, imperative, at most 70 characters, naming the bug fixed.
- `test-title.txt`: one line, imperative, at most 70 characters, for the commit that adds the
  failing test, such as `Test that a log axis skips non-positive bounds`.
- `test-files.txt`: the repository paths of the test changes, one per line, including
  `QAccelPlot/test/CMakeLists.txt` if you changed it. Every other changed file is the fix.
- `test-names.txt`: the ctest names that fail before the fix, one per line.
- `pr-body.md`: use the `pr` skill. In the Summary, state the bug (symptom, trigger, root
  cause, how you found it) and the fix. In Evidence, show the test and its failing assertion
  as Before, and the passing run as After. After Merge Danger, list the next three candidates
  in one line each. The workflow appends its own red and green check. No test plan section and
  no AI attribution.

If you stop without the files above, write `.nightly-bugfix/skip.md` saying why and what you
found: no candidate qualifies, you can't get a red test and a green suite, or a command you need
is denied and you can't work around it (name the command). Leave your source changes in place;
the workflow ignores them and opens no pull request. Never delete `.nightly-bugfix/` or
`build/`.
