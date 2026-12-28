/**
 * Model of a class diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_CLASSDIAGRAM_H
#define STRUCTURASYSTEMS_MERMAID_CLASSDIAGRAM_H

#include "mermaid/Geometry.h"

#include <map>
#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    /** One attribute or method. */
    struct ClassMember {
        std::string Text;         ///< As shown, with visibility and `<T>` for `~T~`, without classifier.
        char Visibility = 0;      ///< '+', '-', '#', '~' or 0.
        bool Method = false;      ///< Has parentheses.
        bool Abstract = false;    ///< `*`
        bool Static = false;      ///< `$`
    };

    struct ClassNode {
        std::string Id;       ///< Name without generic type.
        std::string Label;    ///< Text to show, with generic type.
        std::vector<std::string> Annotations;  ///< Without `<<` `>>`.
        std::vector<ClassMember> Attributes;
        std::vector<ClassMember> Methods;
        int Namespace = -1;                    ///< Index in ClassDiagram::Namespaces.
        std::vector<std::string> StyleClasses;
        std::vector<std::string> Styles;       ///< `style` statements, CSS declarations.
        std::string Link;                      ///< `link` / `click href`; never opened.
        std::string Callback;                  ///< `callback` / `click call`; never run.
        std::string Tooltip;
        bool Interface = false;                ///< Lollipop interface: drawn as small circle.
        int Line = 0;                          ///< First line that names it.
    };

    enum class RelationLine { Solid, Dashed };

    /** Shape at one end of a relation. */
    enum class RelationEnd { None, Inheritance, Composition, Aggregation, Arrow, Lollipop };

    struct ClassRelation {
        int From = 0;  ///< Index in ClassDiagram::Classes, the left side of the text.
        int To = 0;
        RelationLine Line = RelationLine::Solid;
        RelationEnd HeadAtFrom = RelationEnd::None;
        RelationEnd HeadAtTo = RelationEnd::None;
        std::string FromMultiplicity;
        std::string ToMultiplicity;
        std::string Label;
    };

    struct ClassNamespace {
        std::string Id;     ///< Full dotted name.
        std::string Label;  ///< Text to show.
        int Parent = -1;
    };

    struct ClassNote {
        std::string Text;
        int Class = -1;      ///< -1 for a note of the whole diagram.
        int Namespace = -1;
    };

    struct ClassDiagram {
        std::string Title;
        std::string AccTitle;
        std::string AccDescription;
        Direction Flow = Direction::TopToBottom;
        std::vector<ClassNode> Classes;
        std::vector<ClassRelation> Relations;
        std::vector<ClassNamespace> Namespaces;
        std::vector<ClassNote> Notes;
        std::map<std::string, std::string> StyleDefinitions;  ///< `classDef` name -> CSS declarations.
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_CLASSDIAGRAM_H
