/**
 * Model of an entity relationship diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_ERDIAGRAM_H
#define STRUCTURASYSTEMS_MERMAID_ERDIAGRAM_H

#include "mermaid/FlowDiagram.h"

#include <map>
#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    struct ErAttribute {
        std::string Type;  ///< With a trailing '?' if optional; `~T~` written as `<T>`.
        std::string Name;
        std::string Keys;  ///< "PK", "PK,FK", ...; empty without.
        std::string Comment;
    };

    struct ErEntity {
        std::string Id;     ///< The name.
        std::string Label;  ///< The alias, else the name.
        std::vector<ErAttribute> Attributes;
        int Subgraph = -1;  ///< Index in ErDiagram::Subgraphs.
        std::vector<std::string> StyleClasses;
        std::vector<std::string> Styles;
        int Line = 0;       ///< First line that names it.
    };

    enum class ErCardinality {
        ZeroOrOne, ExactlyOne, ZeroOrMore, OneOrMore,
        Parent  ///< `u`: the parent end of a parent-child relationship; as in Mermaid it has no mark.
    };

    struct ErRelationship {
        FlowEnd From;  ///< Index in Entities, or in Subgraphs if FlowEnd::Subgraph.
        FlowEnd To;
        ErCardinality FromCardinality = ErCardinality::ExactlyOne;  ///< Drawn at From.
        ErCardinality ToCardinality = ErCardinality::ExactlyOne;
        bool Identifying = true;  ///< Solid line, else dashed.
        std::string Label;
        int Line = 0;
    };

    struct ErDiagram {
        std::string Title;
        std::string AccTitle;
        std::string AccDescription;
        Direction Flow = Direction::TopToBottom;
        std::vector<ErEntity> Entities;
        std::vector<ErRelationship> Relationships;
        std::vector<FlowSubgraph> Subgraphs;
        std::map<std::string, std::string> StyleDefinitions;  ///< `classDef` name -> CSS declarations.
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_ERDIAGRAM_H
