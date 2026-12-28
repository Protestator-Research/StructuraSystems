/**
 * Points and rectangles of the layouts.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_GEOMETRY_H
#define STRUCTURASYSTEMS_MERMAID_GEOMETRY_H

namespace StructuraSystems::Mermaid {
    struct Point {
        double X = 0;
        double Y = 0;
    };

    struct Size {
        double Width = 0;
        double Height = 0;
    };

    struct Rect {
        double X = 0;
        double Y = 0;
        double Width = 0;
        double Height = 0;

        double right() const { return X + Width; }
        double bottom() const { return Y + Height; }
        double centerX() const { return X + Width / 2; }
        double centerY() const { return Y + Height / 2; }
    };

    /** The direction in which the edges of a graph mostly point. */
    enum class Direction { TopToBottom, BottomToTop, LeftToRight, RightToLeft };
}

#endif //STRUCTURASYSTEMS_MERMAID_GEOMETRY_H
