/**
 * Reading Mermaid sequence, class, state and entity relationship diagrams and flowcharts.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_PARSER_H
#define STRUCTURASYSTEMS_MERMAID_PARSER_H

#include "mermaid/ClassDiagram.h"
#include "mermaid/Diagram.h"
#include "mermaid/ErDiagram.h"
#include "mermaid/FlowDiagram.h"
#include "mermaid/Problem.h"
#include "mermaid/StateDiagram.h"

#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace StructuraSystems::Mermaid {
    struct ParseResult {
        Mermaid::Diagram Diagram;       ///< Partial if there are errors.
        std::vector<Problem> Problems;  ///< Ordered by line and column.
        /**
         * The text is another kind of Mermaid diagram (flowchart, gantt, ...): the diagram is empty and the only problem is
         * the missing header.
         */
        bool OtherType = false;

        /** @return true if at least one problem is an error. */
        bool hasErrors() const;
    };

    /** As ParseResult, for class diagrams. */
    struct ClassParseResult {
        ClassDiagram Diagram;
        std::vector<Problem> Problems;
        bool OtherType = false;

        bool hasErrors() const;
    };

    /** As ParseResult, for state diagrams. */
    struct StateParseResult {
        StateDiagram Diagram;
        std::vector<Problem> Problems;
        bool OtherType = false;

        bool hasErrors() const;
    };

    /** As ParseResult, for flowcharts. */
    struct FlowParseResult {
        FlowDiagram Diagram;
        std::vector<Problem> Problems;
        bool OtherType = false;

        bool hasErrors() const;
    };

    /** As ParseResult, for entity relationship diagrams. */
    struct ErParseResult {
        ErDiagram Diagram;
        std::vector<Problem> Problems;
        bool OtherType = false;

        bool hasErrors() const;
    };

    enum class DiagramType { Sequence, Class, State, Flowchart, Er, Other };

    /** Any diagram, for clients that do not care which kind a text is. */
    struct AnyDiagram {
        DiagramType Type = DiagramType::Sequence;
        /** std::monostate for DiagramType::Other. */
        std::variant<std::monostate, Diagram, ClassDiagram, StateDiagram, FlowDiagram, ErDiagram> Model;
        std::vector<Problem> Problems;
        std::string Title;        ///< accTitle, else the title of the diagram.
        std::string Description;  ///< accDescr
        bool HasContent = false;  ///< There is something to draw.

        bool hasErrors() const;
    };

    /** Blocks (`loop`, `alt`, `rect`, namespaces, composite states, ...) nested deeper are reported and ignored. */
    inline constexpr int MaximumBlockDepth = 64;

    /** Larger class, state and entity relationship diagrams are cut off with a warning. */
    inline constexpr int MaximumNodes = 1000;
    inline constexpr int MaximumEdges = 2000;
    inline constexpr int MaximumMembers = 300;  ///< Per class; attributes per entity.

    /** Reads one sequence diagram. Never throws; broken or invalid UTF-8 input gives problems. */
    ParseResult parseSequenceDiagram(std::string_view utf8);
    ClassParseResult parseClassDiagram(std::string_view utf8);
    StateParseResult parseStateDiagram(std::string_view utf8);
    /** `flowchart`, `graph` and `flowchart-elk`. */
    FlowParseResult parseFlowchart(std::string_view utf8);
    ErParseResult parseErDiagram(std::string_view utf8);

    /**
     * Detects the kind of the text and reads it. A text of no known kind is read as sequence diagram (and reports the
     * missing header); other Mermaid diagram types give an empty result without problems.
     */
    AnyDiagram parseDiagram(std::string_view utf8);

    /**
     * Cheap look at the first meaningful word (front matter, directives and comments are skipped).
     * @return for example "sequenceDiagram" (always in this spelling), "flowchart" or "gantt"; empty if there is none.
     */
    std::string detectDiagramType(std::string_view utf8);
}

#endif //STRUCTURASYSTEMS_MERMAID_PARSER_H
