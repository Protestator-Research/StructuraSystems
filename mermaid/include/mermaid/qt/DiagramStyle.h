/**
 * Colours and fonts of a painted sequence diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_DIAGRAMSTYLE_H
#define STRUCTURASYSTEMS_MERMAID_DIAGRAMSTYLE_H

#include <QColor>
#include <QFont>

namespace StructuraSystems::Mermaid {
    struct DiagramStyle {
        QColor Background;
        QColor ParticipantFill;
        QColor ParticipantBorder;
        QColor ParticipantText;
        QColor Lifeline;
        QColor Line;            ///< Message lines and arrow heads.
        QColor MessageText;
        QColor NoteFill;
        QColor NoteBorder;
        QColor NoteText;
        QColor ActivationFill;
        QColor ActivationBorder;
        QColor FragmentBorder;
        QColor FragmentLabelFill;
        QColor FragmentText;
        QColor NumberFill;
        QColor NumberText;
        QColor TitleText;
        QColor BoxBorder;
        QColor RectFill;        ///< For `rect` without a valid colour.

        QFont Font;             ///< Base font; titles are larger and bold, numbers smaller.

        static DiagramStyle light();
        static DiagramStyle dark();
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_DIAGRAMSTYLE_H
