# Nightly bug fix

`.github/workflows/nightly-bugfix.yml` runs every day at 05:00 UTC. Claude hunts for a few bugs
on its own, without subagents, ranks them, fixes the top one test-first with the `tdd` skill from
[mattpocock/skills](https://github.com/mattpocock/skills), and opens a pull request labeled
`nightly-bugfix`, written with the `pr` skill. The rules for the unattended run are in
`.github/prompts/nightly-bugfix.md`.

## Setup

The same secrets as the [nightly architecture review](nightly-architecture.md#setup):
`CLAUDE_CODE_OAUTH_TOKEN` or `ANTHROPIC_API_KEY`, and optionally `NIGHTLY_PR_TOKEN`.

## How a run works

| Job | Token | What it does |
| --- | --- | --- |
| `gate` | read | Skips the run while a `nightly-bugfix` pull request is open. |
| `hunt` | read | Builds the project, runs Claude, checks the test-first order, and uploads the ranked candidates, the logs, the PR text or `skip.md`, Claude's transcript, and the change as the `nightly-bugfix` artifact. |
| `open-pr` | write | Commits the test, then the fix, on `fix/nightly-bugfix-<date>`, refuses changes under `.github/`, and opens the pull request. |

Claude never holds a write token and can't commit, push, or edit `.github/`.

## Test-first check

Claude lists its test files and the ctest names of its new tests. After Claude finishes, the
workflow checks the order itself:

1. **Red**: apply only the test files. The build must succeed and the named tests must fail.
2. **Green**: apply the rest. The named tests and the whole `unit-test` suite must pass.

A run that fails either step opens no pull request, and the job fails with the reason. A run
that passes opens a pull request with two commits, the failing test and then the fix, and a
**Test-first check** section quoting the failing assertion and the passing runs.

## Steering

- **Run now or aim it**: run the workflow manually with `focus` set to a module, an issue
  number, or a symptom. `force` runs it even when a nightly pull request is open.
- **Feed it bugs**: label an issue `bug`. Each run reads the open ones as candidates.
- **Reject a fix**: close the pull request with a comment saying why. Later runs read closed
  nightly pull requests and don't fix the same bug again.
- **Not a bug**: record the intended behavior in the `///` docs or as an ADR in `docs/adr/`.

## When a run opens nothing

The job summary shows Claude's report and the reason the workflow stopped: `skip.md`, a
rejection from the test-first check, or a directory Claude deleted. The artifact holds the full
transcript in `transcript.json`.
