/**
 * Painting of a sequence diagram layout.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_SEQUENCEPAINTER_H
#define STRUCTURASYSTEMS_MERMAID_SEQUENCEPAINTER_H

#include "mermaid/Layout.h"
#include "mermaid/qt/DiagramStyle.h"

class QPainter;

namespace StructuraSystems::Mermaid {
    class SequencePainter {
    public:
        /**
         * Paints the diagram with its top left corner at (0, 0) of the painter, background included. The layout must
         * come from a QtTextMeasurer with the font of the style. The state of the painter is restored.
         */
        static void paint(QPainter &painter, const Layout &layout, const DiagramStyle &style);
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_SEQUENCEPAINTER_H
