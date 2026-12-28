/**
 * Geometry of class, state and entity relationship diagrams and flowcharts. All are drawn as graphs: see
 * GraphLayout.h.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_GRAPHDIAGRAMLAYOUT_H
#define STRUCTURASYSTEMS_MERMAID_GRAPHDIAGRAMLAYOUT_H

#include "mermaid/ClassDiagram.h"
#include "mermaid/ErDiagram.h"
#include "mermaid/FlowDiagram.h"
#include "mermaid/Layout.h"
#include "mermaid/StateDiagram.h"

#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    /** What `classDef` and `style` say about one box, as written. The painter checks the colours. */
    struct BoxStyle {
        std::string Fill;
        std::string Stroke;
        std::string Text;       ///< `color`
        double StrokeWidth = 0;  ///< 0 for the usual one.
        bool Bold = false;
        bool Italic = false;
        bool Dashed = false;
    };

    /** Reads CSS declarations separated by ',' or ';' into the style; unknown ones are ignored. */
    void applyStyle(BoxStyle &style, const std::string &declarations);

    /** One line of a class box, left aligned in Bounds. */
    struct MemberLayout {
        std::string Text;
        Rect Bounds;
        bool Abstract = false;  ///< Italic.
        bool Static = false;    ///< Underlined.
    };

    struct ClassBoxLayout {
        int Class = 0;  ///< Index in ClassDiagram::Classes.
        Rect Bounds;
        TextBlock Annotations;
        TextBlock Name;
        std::vector<MemberLayout> Members;  ///< Attributes, then methods.
        double FirstSeparator = 0;          ///< Below the name; 0 for interfaces.
        double SecondSeparator = 0;         ///< Below the attributes.
        bool Interface = false;             ///< Bounds is the circle, Name stands beside it.
        BoxStyle Style;
    };

    struct RelationLayout {
        std::vector<Point> Points;  ///< From the end at From to the end at To.
        RelationLine Line = RelationLine::Solid;
        RelationEnd HeadAtFrom = RelationEnd::None;
        RelationEnd HeadAtTo = RelationEnd::None;
        TextBlock Label;
        TextBlock FromMultiplicity;
        TextBlock ToMultiplicity;
    };

    struct ContainerLayout {
        Rect Bounds;
        TextBlock Title;
    };

    struct ClassLayout {
        double Width = 0;
        double Height = 0;
        TextBlock Title;
        std::vector<ContainerLayout> Namespaces;  ///< Outer ones first.
        std::vector<ClassBoxLayout> Classes;
        std::vector<RelationLayout> Relations;
        std::vector<NoteLayout> Notes;
        std::vector<std::vector<Point>> NoteLines;  ///< Dashed lines from notes to their classes.
    };

    ClassLayout layoutClassDiagram(const ClassDiagram &diagram, const TextMeasurer &measurer,
                                   const LayoutOptions &options = LayoutOptions());

    struct StateBoxLayout {
        int State = 0;  ///< Index in StateDiagram::States.
        StateKind Kind = StateKind::Simple;
        Rect Bounds;
        TextBlock Name;
        TextBlock Description;
        double Separator = 0;  ///< Below the name; 0 without.
        /** Dashed lines between concurrent regions. */
        std::vector<std::pair<Point, Point>> Dividers;
        BoxStyle Style;
    };

    struct TransitionLayout {
        std::vector<Point> Points;
        TextBlock Label;
    };

    struct StateNoteLayout {
        Rect Bounds;
        TextBlock Text;
        std::vector<Point> Line;  ///< To the state.
    };

    struct StateLayout {
        double Width = 0;
        double Height = 0;
        TextBlock Title;
        std::vector<StateBoxLayout> States;  ///< Composite states before what is in them.
        std::vector<TransitionLayout> Transitions;
        std::vector<StateNoteLayout> Notes;
    };

    StateLayout layoutStateDiagram(const StateDiagram &diagram, const TextMeasurer &measurer,
                                   const LayoutOptions &options = LayoutOptions());

    /** The drawing of one node: its outline and what is drawn inside or around it, all in diagram coordinates. */
    struct FlowNodeLayout {
        int Node = 0;  ///< Index in FlowDiagram::Nodes.
        FlowShape Shape = FlowShape::Rectangle;
        Rect Bounds;
        TextBlock Label;
        /** Closed polygon on which the links end. */
        std::vector<Point> Outline;
        bool Outlined = true;                          ///< False: the outline is not drawn (text, braces).
        std::vector<std::vector<Point>> Behind;        ///< Closed polygons drawn before the outline.
        std::vector<std::vector<Point>> Decorations;   ///< Open lines drawn over the outline.
        std::vector<std::vector<Point>> Solid;         ///< Closed polygons filled with the line colour.
        BoxStyle Style;
    };

    struct FlowLinkLayout {
        std::vector<Point> Points;  ///< From the end at From to the end at To; empty for invisible links.
        FlowStroke Stroke = FlowStroke::Normal;
        FlowHead HeadAtFrom = FlowHead::None;
        FlowHead HeadAtTo = FlowHead::None;
        TextBlock Label;
        BoxStyle Style;
    };

    struct FlowContainerLayout {
        int Subgraph = 0;  ///< Index in FlowDiagram::Subgraphs.
        Rect Bounds;
        TextBlock Title;
        BoxStyle Style;
    };

    struct FlowLayout {
        double Width = 0;
        double Height = 0;
        TextBlock Title;
        std::vector<FlowContainerLayout> Subgraphs;  ///< Outer ones before what is in them.
        std::vector<FlowNodeLayout> Nodes;
        std::vector<FlowLinkLayout> Links;           ///< One per link of the diagram, in its order.
    };

    FlowLayout layoutFlowchart(const FlowDiagram &diagram, const TextMeasurer &measurer,
                               const LayoutOptions &options = LayoutOptions());

    /** One row of the attribute table of an entity: type, name, keys and comment. Unused cells are empty. */
    struct ErRowLayout {
        Rect Bounds;
        TextBlock Cells[4];
    };

    struct ErEntityLayout {
        int Entity = 0;  ///< Index in ErDiagram::Entities.
        Rect Bounds;
        TextBlock Name;
        std::vector<ErRowLayout> Rows;  ///< Below the header; the first one starts at its lower edge.
        std::vector<double> Columns;    ///< Horizontal positions of the lines between the columns.
        BoxStyle Style;
    };

    struct ErRelationshipLayout {
        std::vector<Point> Points;  ///< From the end at From to the end at To; empty if it cannot be drawn.
        bool Identifying = true;
        ErCardinality FromCardinality = ErCardinality::ExactlyOne;
        ErCardinality ToCardinality = ErCardinality::ExactlyOne;
        TextBlock Label;
    };

    struct ErLayout {
        double Width = 0;
        double Height = 0;
        TextBlock Title;
        std::vector<FlowContainerLayout> Subgraphs;  ///< Outer ones before what is in them.
        std::vector<ErEntityLayout> Entities;
        std::vector<ErRelationshipLayout> Relationships;  ///< One per relationship of the diagram, in its order.
    };

    /** The longest the marks of a cardinality reach from the entity along the line. */
    inline constexpr double ErMarkerLength = 22;

    ErLayout layoutErDiagram(const ErDiagram &diagram, const TextMeasurer &measurer,
                             const LayoutOptions &options = LayoutOptions());
}

#endif //STRUCTURASYSTEMS_MERMAID_GRAPHDIAGRAMLAYOUT_H
