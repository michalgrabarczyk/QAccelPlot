# Colormap values are uploaded as split-precision values

`HeatmapSeries` cell values and `PointCloud` per-point values given as doubles are stored as doubles and uploaded as split-precision values: a float high part `hi = float(v)` and a float low part `lo = float(v - hi)`, two texels of the RGBA8888 data texture instead of one. The colormap bounds are split the same way and passed as uniforms. The shader computes `(hi - minHi) + (lo - minLo)` and marks it `precise`, so drivers can't fuse or reorder the subtraction and lose the low parts. The GLSL 330 and 300 es outputs have no `precise` qualifier (SPIRV-Cross drops it), so on OpenGL the ordering relies on the driver; the split-precision rendering tests pass on OpenGL. One shader per series type selects the texel stride and the normalization with a `splitValues` uniform. Float input keeps one texel per value and its old memory and upload cost. Data point coordinates don't need this: they are already uploaded relative to an origin near the viewport.

Log-scale colormaps normalize the high parts only, a documented limit: they resolve relative differences at float precision, about 1e-7.

## Considered Options

- **Reference-subtracted floats** (as data point coordinates): upload `float(v - reference)`. Accurate only when the data spread is small; a colormap window much narrower than a wide spread still collapses, and moving the reference means re-uploading every value.
- **CPU normalization**: upload each value's colormap position. Exact, but every colormap range change, including an unset bound resolving anew or a colormap shared by several series, re-uploads every value.
- **Float values only**: no extra memory, but `1e6 + k * 1e-3` collapses into bands of one color, and readbacks return values the user didn't supply.
- **Separate shader variants or materials for double values**: duplicates the shaders and the material plumbing for a choice a uniform flag makes per draw.
