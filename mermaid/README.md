# Mermaid diagrams

Reads Mermaid `sequenceDiagram`, `classDiagram`, `stateDiagram`, `erDiagram` and `flowchart` / `graph` texts, lays them out
and paints them with Qt. It does not depend on the StructuraSystems client, so that it can become a package of its own.

## Structure

| Folder | Content |
|---|---|
| `grammar/` | ANTLR 4 lexer and parser grammars, `regenerate.cmake` |
| `generated/` | C++ generated from the grammars (committed, so building needs no Java) |
| `include/mermaid/` | Public API; no ANTLR types, and no Qt outside `qt/` |
| `src/model`, `src/parser`, `src/layout` | Target `mermaid-core` (`StructuraMermaid::Core`), C++20 and the ANTLR runtime |
| `src/qt` | Target `mermaid-qt` (`StructuraMermaid::Qt`), Qt 6 Core, Gui, Qml, Quick |
| `examples/` | `mermaid-render in.mmd out.png [--dark]` |
| `tests/` | CTest tests and sample diagrams in `tests/data/` |

## Use

```cpp
const AnyDiagram any = parseDiagram(text);   // never throws; any.Model holds Diagram, ClassDiagram, StateDiagram, FlowDiagram or ErDiagram

const ClassParseResult result = parseClassDiagram(text);      // or one kind: partial model on errors
const DiagramStyle style = DiagramStyle::light();
const ClassLayout layout = layoutClassDiagram(result.Diagram, QtTextMeasurer(style.Font));
GraphDiagramPainter::paint(painter, layout, style);           // SequencePainter for sequence diagrams
```

`detectDiagramType(text)` tells which kind of diagram a code block is. `layoutGraph` (`GraphLayout.h`) is the layered
layout of class, state and entity relationship diagrams and flowcharts; it is independent of them.

In QML, after `DiagramItem::registerQmlType()`:

```qml
import StructuraSystems.Mermaid 1.0

MermaidDiagram {
    source: "stateDiagram-v2\n[*] --> Idle"
    dark: false
    // problems: [{ severity, line, column, length, message }]
}
```

`SequenceDiagram` is the former name of the same item. The diagram is read and laid out when `source` or `font`
changes. Colours that are set (`backgroundColor`, `textColor`, `lineColor`, `participantColor`,
`participantBorderColor`, `noteColor`) stay when `dark` changes, in whatever order the properties are written.
Assigning `undefined` goes back to the default of the theme.

A text of no known diagram type is read as sequence diagram and reports the missing header; another Mermaid diagram
type gives an empty diagram without problems.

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

## Regenerating the parsers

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

`classDiagram` / `classDiagram-v2` with labels, generics (`~T~`), members in braces and as `A : member`, visibility,
`*` abstract and `$` static, annotations, all relations (also two-way and lollipop) with multiplicities and labels,
namespaces (nested and dotted), notes, `direction`, `style`, `classDef`, `cssClass`, `:::`, `click` / `link` /
`callback` (kept, never executed), `accTitle`, `accDescr`, the front matter title and backtick names.

`stateDiagram` / `stateDiagram-v2` with descriptions, `state "..." as id`, transitions, `[*]`, composite states,
`<<choice>>` / `<<fork>>` / `<<join>>` (also `[[...]]`), notes (also over several lines), concurrent regions (`--`),
`direction` per composite state, `classDef`, `style`, `class`, `:::`, `click`, `hide empty description` and `scale`
(accepted, without effect), `accTitle`, `accDescr`.

`flowchart` / `graph` / `flowchart-elk` with the directions `TB`, `TD`, `BT`, `LR`, `RL` (also `>`, `<`, `^`, `v`),
`;` separators, the classic shapes and `id@{ shape: ..., label: ... }` with the documented shape names and aliases,
all link kinds (normal, thick, dotted, invisible; arrow, circle and cross heads, also at both ends; longer links by
more dashes, dots or `=`), link texts in pipes and inside the arrow, link ids, chains and `&` groups, quoted, markdown
and multi-line texts, entities and `<br/>`, nested subgraphs with title, `direction` and links to and from the
subgraph itself, collapsed subgraphs (`@{ view: collapsed }`), `style`, `classDef`, `class`, `:::`, `linkStyle`,
`click` (kept, never executed), `accTitle`, `accDescr` and the front matter title.

`erDiagram` with entities (quoted names, aliases `p[Person]`, `:::`), attributes (type, optional `?`, name, keys
`PK` / `FK` / `UK`, comment, generics, backticks), all cardinalities as symbols and words on both sides including
the parent end `u`, identifying (`--`, `to`) and non-identifying (`..`, `.-`, `-.`, `optionally to`) relationships
with their labels, `direction`, subgraphs (nested, titles, own direction, relationships to them), `classDef`,
`class`, `style`, `accTitle`, `accDescr` and the front matter title. Keywords ignore the case.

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
- Very large diagrams: `MermaidDiagram` is at most 8192 pixels wide and high (larger ones are scaled down).
- Class and state diagrams are cut off at 1000 nodes, 2000 relations and 300 members per class.
- Class diagrams: a relation inside a namespace is accepted with a warning; a bare class name declares nothing.
- State diagrams: `state X` alone declares a state; ids may contain single `-`; a transition between states of
  different composite states ends at the composite states; one between concurrent regions is not drawn; a floating
  note is accepted and not drawn.
- Entity relationship diagrams are cut off at 1000 entities, 2000 relationships and 300 attributes per entity.
- Entity relationship diagrams: as in Mermaid, a relationship needs its label (`""` for none), a `1` in front of a
  name or a line is a cardinality, and words like `one`, `many` or `to` cannot be used as names or bare labels. A
  block that is not closed is reported and ends in front of the next line with `{` or `:`. Markdown in names loses its
  marks. As in Mermaid, the parent end `u` has no mark: the plain line runs to the entity.
  `layout` and `look` settings are ignored; several relationships of an entity with itself list their labels beside it.
- Flowcharts are cut off at 1000 nodes and 2000 links; subgraphs deeper than 64 are reported.
- Flowcharts: the layout is this library's own, so positions and routes differ from Mermaid's (dagre / ELK). Links have
  rounded corners; `linkStyle ... interpolate`, `curve` and `animate` have no effect. `flowchart-elk` is laid out like
  `flowchart`.
- Flowcharts: icons and images are not loaded; `icon` / `img` nodes and `fa:fa-...` show their text only (a text of
  nothing but an icon keeps its name). Markdown texts lose their `**` / `*` / `_` marks and are not set bold or italic.
  Shapes are drawn in the style of this library, `cloud` as a simple bumpy outline; `look`, `form` and sizes in
  `@{ ... }` are ignored.
- Flowcharts: as in Mermaid, a subgraph with a node that is linked to the outside follows the direction around it. A
  link between a subgraph and something inside it ends at a node of the subgraph instead of its border.
- Flowcharts: `x` or `o` directly before an arrow is its head (`A---oB`), but the id of a node at the begin of a
  statement (`x-->y`).
