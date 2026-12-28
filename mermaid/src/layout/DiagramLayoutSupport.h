/**
 * What the class and state layouts share.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_DIAGRAMLAYOUTSUPPORT_H
#define STRUCTURASYSTEMS_MERMAID_DIAGRAMLAYOUTSUPPORT_H

#include "mermaid/GraphDiagramLayout.h"
#include "mermaid/GraphLayout.h"

#include <map>
#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    /** The style of a box: classDef default, its classes in their order, then its `style` statements. */
    BoxStyle styleFor(const std::map<std::string, std::string> &definitions, const std::vector<std::string> &classes,
                      const std::vector<std::string> &styles);

    /** Puts the block, centred, at the middle of the given rectangle of a graph layout. */
    void centre(TextBlock &block, const Rect &bounds);

    /** Moves the content of a layout down and to the right so that the title fits above it. */
    struct TitlePlace {
        double Left = 0;
        double Top = 0;
        double Width = 0;
        double Height = 0;
    };

    TitlePlace placeTitle(TextBlock &title, double contentWidth, double contentHeight, double margin);

    inline void shift(Rect &rect, double x, double y) {
        rect.X += x;
        rect.Y += y;
    }

    inline void shift(std::vector<Point> &points, double x, double y) {
        for (Point &point : points) {
            point.X += x;
            point.Y += y;
        }
    }

    inline void shift(TextBlock &block, double x, double y) {
        if (!block.Lines.empty()) shift(block.Bounds, x, y);
    }
}

#endif //STRUCTURASYSTEMS_MERMAID_DIAGRAMLAYOUTSUPPORT_H
