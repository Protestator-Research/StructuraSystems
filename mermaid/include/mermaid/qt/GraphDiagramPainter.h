/**
 * Painting of class, state and entity relationship diagram and flowchart layouts.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_GRAPHDIAGRAMPAINTER_H
#define STRUCTURASYSTEMS_MERMAID_GRAPHDIAGRAMPAINTER_H

#include "mermaid/GraphDiagramLayout.h"
#include "mermaid/qt/DiagramStyle.h"

class QPainter;

namespace StructuraSystems::Mermaid {
    /**
     * As SequencePainter: the diagram with its top left corner at (0, 0), background included. The participant colours
     * of the style fill and frame the classes and states.
     */
    class GraphDiagramPainter {
    public:
        static void paint(QPainter &painter, const ClassLayout &layout, const DiagramStyle &style);
        static void paint(QPainter &painter, const StateLayout &layout, const DiagramStyle &style);
        static void paint(QPainter &painter, const FlowLayout &layout, const DiagramStyle &style);
        static void paint(QPainter &painter, const ErLayout &layout, const DiagramStyle &style);
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_GRAPHDIAGRAMPAINTER_H
