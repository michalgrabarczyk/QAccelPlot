<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Building the documentation

The documentation site combines an authored MkDocs guide with API reference
pages extracted by Doxygen and rendered by MkDoxy. GitHub Actions publishes the
result as one MkDocs Material site with shared navigation, styling, and search.

## Complete site

Install Python 3.9 or newer, Doxygen, and the documentation dependencies, then
run a strict build from the repository root:

```sh
python -m pip install -r docs/requirements.txt
python scripts/build-docs.py build
```

Use `python scripts/build-docs.py serve` for a local development server. The
guide source is in `docs/guide`, and the site is written to `build/site`.

The CMake documentation target builds the same site when its selected
Python environment has the packages from `docs/requirements.txt` installed:

```sh
cmake -S . -B build-docs -DQACCELPLOT_BUILD_DOCS=ON
cmake --build build-docs --target qaccelplot_docs
```

This route configures the complete QAccelPlot build and therefore requires the
normal Qt development dependencies. CMake must be able to find Doxygen. The API
configuration lives in `mkdocs.yml` under the `mkdoxy` plugin.

## API reference images

`\image html Axis_logScale.webp` in a header comment shows
`docs/guide/assets/api/Axis_logScale.webp`, which is rendered from the scene
`docs/api_images/scenes/Axis_logScale.qml`. After adding or changing a scene, or
the default look of a plot, render all images from a build with
`-DQACCELPLOT_BUILD_EXAMPLES=ON`:

```sh
cmake --build build --config Release --target qaccelplot_api_images
```

On Windows, put the `bin` directory of the Qt kit on `PATH` first. Saving WebP
requires the Qt Image Formats module.
