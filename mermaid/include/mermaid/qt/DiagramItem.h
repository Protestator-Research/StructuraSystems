/**
 * QML item that shows a Mermaid sequence, class or state diagram or flowchart.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_DIAGRAMITEM_H
#define STRUCTURASYSTEMS_MERMAID_DIAGRAMITEM_H

#include "mermaid/GraphDiagramLayout.h"
#include "mermaid/Layout.h"
#include "mermaid/qt/DiagramStyle.h"

#include <QQuickPaintedItem>
#include <QVariantList>
#include <qqmlregistration.h>

#include <optional>
#include <variant>

namespace StructuraSystems::Mermaid {
    /**
     * Shows the diagram of `source`; its header says which kind it is. implicitWidth and implicitHeight are the natural
     * size of the diagram (a huge one is scaled down to MaximumSide); a smaller item scales it down (keeping the aspect
     * ratio).
     *
     * The colours are the defaults of the light or dark theme (`dark`). A colour that is set stays, whatever `dark`
     * is and in whatever order the properties are set; resetting it (in QML: assigning `undefined`) goes back to the
     * theme default. The text is read and laid out when `source` or `font` changes, not when a colour does.
     * Call registerQmlType() once before loading QML that uses `MermaidDiagram`.
     */
    class DiagramItem : public QQuickPaintedItem {
        Q_OBJECT
        Q_PROPERTY(QString source READ source WRITE setSource NOTIFY sourceChanged)
        Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY darkChanged)
        Q_PROPERTY(QFont font READ font WRITE setFont NOTIFY fontChanged)
        Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor RESET resetBackgroundColor
                   NOTIFY backgroundColorChanged)
        Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor RESET resetTextColor NOTIFY textColorChanged)
        Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor RESET resetLineColor NOTIFY lineColorChanged)
        Q_PROPERTY(QColor participantColor READ participantColor WRITE setParticipantColor RESET resetParticipantColor
                   NOTIFY participantColorChanged)
        Q_PROPERTY(QColor participantBorderColor READ participantBorderColor WRITE setParticipantBorderColor
                   RESET resetParticipantBorderColor NOTIFY participantBorderColorChanged)
        Q_PROPERTY(QColor noteColor READ noteColor WRITE setNoteColor RESET resetNoteColor NOTIFY noteColorChanged)
        /** Entries with severity ("error" / "warning"), line (from 1), column (from 0), length and message. */
        Q_PROPERTY(QVariantList problems READ problems NOTIFY sourceChanged)

    public:
        /** Largest natural width and height; a texture of the GPU holds no more. */
        static constexpr double MaximumSide = 8192;

        explicit DiagramItem(QQuickItem *parent = nullptr);

        /**
         * Registers `MermaidDiagram` for `import StructuraSystems.Mermaid 1.0`, and `SequenceDiagram` as its former
         * name.
         */
        static void registerQmlType();

        void paint(QPainter *painter) override;

        QString source() const { return text; }
        void setSource(const QString &source);
        bool dark() const { return isDark; }
        void setDark(bool dark);
        QFont font() const { return style.Font; }
        void setFont(const QFont &font);

        // Setters ignore invalid colours.
        QColor backgroundColor() const { return style.Background; }
        void setBackgroundColor(const QColor &color) { setColor(overrides.Background, color); }
        void resetBackgroundColor() { resetColor(overrides.Background); }
        QColor textColor() const { return style.MessageText; }
        /** Colour of all texts but those of notes. */
        void setTextColor(const QColor &color) { setColor(overrides.Text, color); }
        void resetTextColor() { resetColor(overrides.Text); }
        QColor lineColor() const { return style.Line; }
        void setLineColor(const QColor &color) { setColor(overrides.Line, color); }
        void resetLineColor() { resetColor(overrides.Line); }
        /** Fill of participants, classes and states. */
        QColor participantColor() const { return style.ParticipantFill; }
        void setParticipantColor(const QColor &color) { setColor(overrides.Participant, color); }
        void resetParticipantColor() { resetColor(overrides.Participant); }
        QColor participantBorderColor() const { return style.ParticipantBorder; }
        void setParticipantBorderColor(const QColor &color) { setColor(overrides.ParticipantBorder, color); }
        void resetParticipantBorderColor() { resetColor(overrides.ParticipantBorder); }
        QColor noteColor() const { return style.NoteFill; }
        void setNoteColor(const QColor &color) { setColor(overrides.Note, color); }
        void resetNoteColor() { resetColor(overrides.Note); }

        QVariantList problems() const { return found; }

        /** The layout of a sequence diagram; empty for the other kinds. */
        const Layout &diagramLayout() const;

    signals:
        void sourceChanged();
        void darkChanged();
        void fontChanged();
        void backgroundColorChanged();
        void textColorChanged();
        void lineColorChanged();
        void participantColorChanged();
        void participantBorderColorChanged();
        void noteColorChanged();

    private:
        /** The colours that were set, on top of the theme. */
        struct Overrides {
            std::optional<QColor> Background;
            std::optional<QColor> Text;
            std::optional<QColor> Line;
            std::optional<QColor> Participant;
            std::optional<QColor> ParticipantBorder;
            std::optional<QColor> Note;
        };

        using AnyModel = std::variant<std::monostate, Diagram, ClassDiagram, StateDiagram, FlowDiagram, ErDiagram>;
        using AnyGeometry = std::variant<std::monostate, Layout, ClassLayout, StateLayout, FlowLayout, ErLayout>;

        void relayout();
        /** Natural size of the diagram. */
        QSizeF naturalSize() const;
        /** Computes the style from the theme and the overrides and announces the colours that changed. */
        void restyle();
        void setColor(std::optional<QColor> &target, const QColor &color);
        void resetColor(std::optional<QColor> &target);

        QString text;
        bool isDark = false;
        Overrides overrides;
        DiagramStyle style = DiagramStyle::light();  ///< Effective: theme, overrides and font.
        AnyModel model;
        AnyGeometry geometry;
        QVariantList found;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_DIAGRAMITEM_H
