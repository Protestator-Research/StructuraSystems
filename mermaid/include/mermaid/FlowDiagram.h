/**
 * Model of a flowchart.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_FLOWDIAGRAM_H
#define STRUCTURASYSTEMS_MERMAID_FLOWDIAGRAM_H

#include "mermaid/Geometry.h"

#include <map>
#include <optional>
#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    /** Outline of a node. Named as in Mermaid; the other names of a shape map to these. */
    enum class FlowShape {
        Rectangle, Rounded, Stadium, Subroutine, Cylinder, Circle, DoubleCircle, Odd, Diamond, Hexagon, LeanRight,
        LeanLeft, Trapezoid, InvertedTrapezoid, Ellipse,
        // Only as `@{ shape: ... }`.
        Text, NotchedRectangle, LinedRectangle, SmallCircle, FramedCircle, Fork, Hourglass, BraceLeft, BraceRight,
        Braces, Bolt, Document, Delay, HorizontalCylinder, LinedCylinder, CurvedTrapezoid, DividedRectangle,
        Triangle, WindowPane, FilledCircle, LinedDocument, NotchedPentagon, FlippedTriangle, SlopedRectangle,
        StackedDocument, StackedRectangle, Flag, BowRectangle, CrossedCircle, TaggedDocument, TaggedRectangle,
        Cloud, Datastore
    };

    /** @return the shape of a Mermaid shape name or alias such as "database" or "diam". */
    std::optional<FlowShape> flowShapeByName(const std::string &name);

    struct FlowNode {
        std::string Id;
        std::string Label;  ///< Decoded, with '\n'; the id without a label.
        FlowShape Shape = FlowShape::Rectangle;
        int Subgraph = -1;  ///< Index in FlowDiagram::Subgraphs.
        std::vector<std::string> StyleClasses;
        std::vector<std::string> Styles;  ///< `style` statements, CSS declarations.
        std::string Link;                 ///< `click`; never opened.
        std::string Callback;             ///< `click`; never run.
        std::string Tooltip;
        int Line = 0;                     ///< First line that names it.
    };

    enum class FlowStroke { Normal, Thick, Dotted, Invisible };
    enum class FlowHead { None, Arrow, Circle, Cross };

    /** One end of a link: a node or a subgraph. */
    struct FlowEnd {
        int Index = 0;
        bool Subgraph = false;

        bool operator==(const FlowEnd &other) const { return Index == other.Index && Subgraph == other.Subgraph; }
    };

    struct FlowLink {
        FlowEnd From;
        FlowEnd To;
        FlowStroke Stroke = FlowStroke::Normal;
        FlowHead HeadAtFrom = FlowHead::None;
        FlowHead HeadAtTo = FlowHead::None;
        std::string Label;
        std::string Id;      ///< `e1@-->`; empty without.
        int Length = 1;      ///< Least distance in ranks: extra dashes, dots or equals signs make it longer.
        std::vector<std::string> Styles;  ///< `linkStyle`, `class` of the link id: CSS declarations.
        int Line = 0;
    };

    struct FlowSubgraph {
        std::string Id;
        std::string Title;
        int Parent = -1;  ///< Index in FlowDiagram::Subgraphs.
        std::optional<Direction> Flow;
        std::vector<std::string> StyleClasses;
        std::vector<std::string> Styles;
        int Line = 0;
    };

    struct FlowDiagram {
        std::string Title;
        std::string AccTitle;
        std::string AccDescription;
        Direction Flow = Direction::TopToBottom;
        std::vector<FlowNode> Nodes;
        std::vector<FlowLink> Links;
        std::vector<FlowSubgraph> Subgraphs;
        std::map<std::string, std::string> StyleDefinitions;  ///< `classDef` name -> CSS declarations.
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_FLOWDIAGRAM_H
