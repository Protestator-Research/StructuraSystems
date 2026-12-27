# Mermaid sequence diagrams

Reads Mermaid `sequenceDiagram` texts, lays them out and paints them with Qt. It does not depend on the
StructuraSystems client, so that it can become a package of its own.

## Structure

| Folder | Content |
|---|---|
| `grammar/` | ANTLR 4 lexer and parser grammar, `regenerate.cmake` |
| `generated/` | C++ generated from the grammar (committed, so building needs no Java) |
| `include/mermaid/` | Public API; no ANTLR types, and no Qt outside `qt/` |
| `src/model`, `src/parser`, `src/layout` | Target `mermaid-core` (`StructuraMermaid::Core`), C++20 and the ANTLR runtime |
| `src/qt` | Target `mermaid-qt` (`StructuraMermaid::Qt`), Qt 6 Core, Gui, Qml, Quick |
| `examples/` | `mermaid-render in.mmd out.png [--dark]` |
| `tests/` | CTest tests and sample diagrams in `tests/data/` |

## Use

```cpp
const ParseResult result = parseSequenceDiagram(text);          // never throws, partial model on errors
const DiagramStyle style = DiagramStyle::light();
const Layout layout = layoutSequenceDiagram(result.Diagram, QtTextMeasurer(style.Font));
SequencePainter::paint(painter, layout, style);
```

`detectDiagramType(text)` tells whether a code block is a sequence diagram at all.

In QML, after `SequenceDiagramItem::registerQmlType()`:

```qml
import StructuraSystems.Mermaid 1.0

SequenceDiagram {
    source: "sequenceDiagram\nAlice->>Bob: Hi"
    dark: false
    // problems: [{ severity, line, column, length, message }]
}
```

Colours that are set (`backgroundColor`, `textColor`, `lineColor`, `participantColor`, `participantBorderColor`,
`noteColor`) stay when `dark` changes, in whatever order the properties are written. Assigning `undefined` goes back
to the default of the theme.

A text without the `sequenceDiagram` header is an error; its statements are still read. If it is recognisably another
diagram type, this is the only problem reported and the diagram stays empty.

`Problem::Line` counts from 1, `Problem::Column` from 0 in Unicode code points.

Options: `MERMAID_BUILD_QT` (ON), `MERMAID_BUILD_TESTS`, `MERMAID_BUILD_EXAMPLES` and
`MERMAID_WARNINGS_AS_ERRORS` (ON only if this folder is the top level project).

## Standalone build and test

From the repository root, with the files Conan generated for the client (Debug shown):

```sh
G="$PWD/build/Debug/generators"
cmake -S mermaid -B build/mermaid -DCMAKE_TOOLCHAIN_FILE="$G/conan_toolchain.cmake" -DCMAKE_BUILD_TYPE=Debug \
      -DSTRUCTURA_QT_HOST_PATH=<Qt host package folder>
cmake --build build/mermaid -j
source "$G/conanrun.sh"
ctest --test-dir build/mermaid -j8 --output-on-failure
```

`STRUCTURA_QT_HOST_PATH` is only needed outside the Conan build environment; the value is in
`build/Debug/CMakeCache.txt`. The tests use `QT_QPA_PLATFORM=offscreen`. If Conan's fontconfig prints
"Cannot load default config file", set `FONTCONFIG_FILE=/etc/fonts/fonts.conf`.

## Regenerating the parser

Only after a change of the `.g4` files. The tool version must match the runtime (4.13.2):

```sh
cmake -DANTLR_JAR=/path/to/antlr4-4.13.2-complete.jar -P mermaid/grammar/regenerate.cmake
```

or configure with `-DMERMAID_ANTLR_JAR=...` and build the target `mermaid-regenerate`.

## Supported syntax

`sequenceDiagram` with `participant` / `actor` (alias `as`, `@{ "type": ..., "alias": ... }` with the types
participant, actor, boundary, control, entity, database, collections, queue), `create` / `destroy`, all arrows
including half arrows and `()` central connections, `+` / `-` and `activate` / `deactivate`, notes, `autonumber`
(start, step, `off`), `loop`, `opt`, `break`, `alt` / `else`, `par` / `and`, `par_over`, `critical` / `option`,
`rect`, `box`, `title`, `accTitle`, `accDescr`, `link`, `links`, `properties`, `details` (kept in the model, not
drawn), `;` separators, `#` and `%%` comments, `<br/>`, `#name;` / `#123;` entities, `wrap:` / `nowrap:`,
YAML front matter (only `title` is used) and `%%{ }%%` directives (only `%%{wrap}%%` is used).

As in Mermaid, `--`, `-\` and `-/` end a participant name, and a keyword at the start of a name is read as keyword.

## Differences and limits

- Other diagram types are not supported.
- Directive and front matter configuration (themes, `mirrorActors`, ...) is ignored.
- Extension: `rect` and `box` also accept `#hex` colours (Mermaid reads `#` there as a comment).
- `hsl()` colours are recognised as colour but not drawn.
- Entity names are a fixed list of common ones; unknown names stay as written. No hexadecimal `#x..;`.
- Trailing blanks never swallow the following line break.
- Blocks nested deeper than 64 are reported and ignored.
- `par_over` is drawn like `par`.
- Colours from the text are made more transparent if the theme's text could not be read on them.
- Very large diagrams: `SequenceDiagramItem` paints into one texture, so the GPU texture size limits it.
