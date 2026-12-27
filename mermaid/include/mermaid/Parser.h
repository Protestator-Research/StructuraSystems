/**
 * Reading Mermaid sequence diagrams.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_PARSER_H
#define STRUCTURASYSTEMS_MERMAID_PARSER_H

#include "mermaid/Diagram.h"
#include "mermaid/Problem.h"

#include <string>
#include <string_view>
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

    /** Blocks (`loop`, `alt`, `rect`, ...) nested deeper than this are reported and ignored. */
    inline constexpr int MaximumBlockDepth = 64;

    /** Reads one sequence diagram. Never throws; broken or invalid UTF-8 input gives problems. */
    ParseResult parseSequenceDiagram(std::string_view utf8);

    /**
     * Cheap look at the first meaningful word (front matter, directives and comments are skipped).
     * @return for example "sequenceDiagram" (always in this spelling), "flowchart" or "gantt"; empty if there is none.
     */
    std::string detectDiagramType(std::string_view utf8);
}

#endif //STRUCTURASYSTEMS_MERMAID_PARSER_H
