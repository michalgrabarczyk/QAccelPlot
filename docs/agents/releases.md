# Releases

`CHANGELOG.md` is the source of truth for release notes. `main` carries the
version of the next release in the top-level CMake project version. Before
creating a release tag:

1. Check that the top-level CMake project version is the release version.
2. Move the relevant changelog entries from `[Unreleased]` into a dated section
   for that exact version, keeping `[Unreleased]` for future work.
3. Update migration or compatibility documentation for breaking changes.
4. Update the `GIT_TAG` examples in `docs/guide/getting-started.md` and
   `docs/guide/versioning.md` to the new tag, since the release documentation is
   built from the tagged commit, and regenerate `llms-full.txt`.
5. Merge the release change into `main` and ensure normal CI passes.
6. Run the macOS workflow on `main` with `gh workflow run macos.yml --ref main`
   and wait for it to pass. Pull requests do not run the macOS jobs.

Create and push the matching tag from `main`:

```sh
git tag v<version>
git push origin v<version>
```

The release workflow requires the tag to match the CMake version and a
non-empty changelog section. Before 1.0, releases must increment `MINOR` and
keep `PATCH` at zero. The tagged commit must be reachable from `main`.

Right after publishing, bump the CMake project version on `main` to the next
release (`0.<N+1>.0` before 1.0).

Published release tags are immutable. Never move or reuse a tag after its
GitHub Release has been created.
