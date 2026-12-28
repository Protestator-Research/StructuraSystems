/**
 * Sizes and outlines of the node shapes of flowcharts.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_FLOWSHAPES_H
#define STRUCTURASYSTEMS_MERMAID_FLOWSHAPES_H

#include "mermaid/GraphDiagramLayout.h"

namespace StructuraSystems::Mermaid::FlowShapes {
    /** Shapes such as the small circle or the fork never show a text. */
    bool hasLabel(FlowShape shape);

    /** Links end in the middle of a side only. */
    bool centerPorts(FlowShape shape);

    /**
     * @param label size of the text.
     * @param horizontal the flow goes to the left or right.
     * @return the size of the node.
     */
    Size size(FlowShape shape, Size label, bool horizontal);

    /** Draws the shape into node.Bounds and places node.Label in it. */
    void draw(FlowNodeLayout &node);

    /**
     * Where a link ends: the point where the line from `previous` through `end` (a point on node.Bounds) reaches the
     * outline; the nearest point of the outline if it misses it.
     */
    Point attach(const FlowNodeLayout &node, const Point &previous, const Point &end);
}

#endif //STRUCTURASYSTEMS_MERMAID_FLOWSHAPES_H
