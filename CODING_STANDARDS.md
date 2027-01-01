# QAccelPlot Coding Standards

Conventions and judgement-call standards for writing and reviewing code,
documentation, and examples. Rules that CI checks (clang-format, clang-tidy,
source text, qmllint) are not repeated here; [`AGENTS.md`](AGENTS.md) lists
the commands that run them.

## C++

- Trailing `_` for all private member variables (e.g., `xAxis_`, `color_`).
- Follow Qt's signal/slot naming: `fooChanged()` signal paired with
  `setFoo()` setter.
- Declare Qt properties with the full
  `Q_PROPERTY(Type name READ getter WRITE setter NOTIFY signal)` pattern.
- Register QML elements with `QML_NAMED_ELEMENT(ClassName)` in the class body.
- Give a property whose default is computed or automatic a `RESET` function,
  so assigning `undefined` restores the default:
  - When the object knows the value in effect, the getter returns it and the
    change signal fires when it changes, as for `AxisLabel.rotation`. Use
    `Internal::ResettableValue` for the storage.
  - When it differs per consumer (a shared `Colormap`, an effect or
    transition used by several series) or reading it would force a data scan,
    the getter returns NaN, an invalid color, or `null` while unset. Document
    that readback.
  - Setters keep accepting NaN (not ±Inf), an invalid color, or `null` as a
    reset. `Q_PROPERTY` docs name only `undefined` as the reset; C++ setter
    docs may name the NaN, invalid-color, or `nullptr` reset. Exception: `null`
    assigned to a series' `xAxis` or `yAxis` means no axis, so that a binding to
    an axis the plot lacks never draws against the wrong one.
- Inside `namespace QAccelPlot`, write library types unqualified, including in
  `Q_PROPERTY`, `Q_INVOKABLE`, and signal signatures (`Axis*`,
  `InspectionNS::Status`); moc and QML resolve them. Don't name a class
  `QAccelPlot`: it would hide the namespace and force `::QAccelPlot::` prefixes.
- Keep `.hpp` / `.cpp` pairs for every class; headers organized in
  subdirectories under `src/QAccelPlot/`. Define functions in the `.cpp` in
  the order the `.hpp` declares them. Include library headers with the
  `QAccelPlot/` prefix: `"QAccelPlot/series/LineCurve.hpp"` inside `QAccelPlot/`,
  `<QAccelPlot/series/LineCurve.hpp>` in examples.
- Define the member functions of a class template in its header, below the class
  definition and in declaration order, not in the class body.
- Put library-only helpers in `QAccelPlot::Internal`. A helper used by one
  folder lives in that folder's `internal/`; a helper shared across folders
  lives in the top-level `src/QAccelPlot/internal/`.
- Give a user-facing function that sets, posts, appends, or builds from float
  data buffers an `F` suffix (the series `setDataF()` and `postDataF()`,
  `Histogram::fromSamplesF()`); the unsuffixed name takes doubles. Never tell
  float from double input by overload alone.
- When defining a variable in `.cpp`, prefer `auto v = double{};` over
  `double v{};`.
- Mark an unused parameter `[[maybe_unused]]` and keep its name; don't comment
  the name out or use `Q_UNUSED`. Remove the parameter instead when no
  override, signal, or shared signature requires it.
- Keep functions short. When a function exceeds ~50 lines, extract smaller,
  well-named helper functions.
- Prefer `qreal` for geometric values exposed to QML; use `float` for
  performance-critical internal buffers.
- Comment only what the code can't say: an unintuitive change or the reason
  behind it. Give every public C++ member a `/// \brief` documentation comment.
- In a class or struct, declare member functions before data members.
- Avoid `friend` access to another class's private members. It is justified when
  the alternative is a public API that exposes internals or invites misuse, or a
  cumbersome architecture. Operators defined as hidden friends
  (`friend bool operator==`) are fine.
- Give a literal whose meaning its line doesn't show a `k`-named constant,
  such as `constexpr auto kCenterRatio = qreal{0.5};` in the `.cpp`'s unnamed
  namespace. Reuse a value already named elsewhere, including in default
  member initializers; when another file needs it, move it to the narrowest
  shared `Internal` header as `inline constexpr`.
- Keep the per-item memory of a series fixed: a change that grows its GPU or
  CPU bytes per vertex, or vertices or texels per data point, is a finding
  unless the spec asks for it, above all when series without the feature pay
  for it too. The size `static_assert`s on vertex structs show such growth.

## QML

- The library uses a namespaced import pattern:
  `import QAccelPlot as QAccelPlot`. This keeps generic type names (like
  `Colors`) out of the application's unqualified namespace.
- Use Qt Quick property bindings rather than imperative assignments where
  practical.

## Documentation

These rules apply to all documentation: the MkDocs guide, Doxygen comments,
README, CHANGELOG, and example descriptions.

- Be concise and precise. Say what something does, how to use it, and any
  constraints or pitfalls, then stop.
- Avoid filler prose: no introductions that restate the heading, no marketing
  language, no repeating what the code or API signature already shows.
- Prefer short sentences, bullet lists, tables, and code snippets over long
  paragraphs.
- Keep `\brief` descriptions to one sentence. Add details only when they
  convey behavior, units, ranges, threading, or ownership that the signature
  does not.
- Don't refer to other plotting libraries, not even to explain a feature by
  the name it has there.
- Document only what exists. Don't describe planned features or speculate
  about future behavior.
- When updating docs, edit the existing text rather than appending new
  paragraphs that overlap with it.
- Give a new property an API reference image when a picture explains its effect,
  for example two plots with different values side by side. See
  [API reference images](docs/README.md#api-reference-images). Don't force it:
  leave the image out when the effect doesn't show in a still picture, as with a
  threading or interaction setting, or when the text already makes it clear.

## Examples

Each example describes itself with `ExampleHeader`:

- `title`: the example name.
- `subtitle`: one sentence saying what the example shows. Name the main type
  when the example is about it.
- `interactions`: at most four bullets, each one line at the default window
  size, saying what you can do. Start with a verb, use sentence case, and end
  without a period. Bold buttons, tabs, and keys with `<b>…</b>`. Name the tab
  when a bullet applies to one tab only. Leave out default pan, zoom, and reset
  unless they behave differently; leave out the list when there is nothing
  else to do.

When an example's default look changes, regenerate its gallery image:
`py scripts/update-gallery-images.py build <example> --qt-dir <Qt kit>`.
