/**
 * QML item that shows a Mermaid sequence diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_SEQUENCEDIAGRAMITEM_H
#define STRUCTURASYSTEMS_MERMAID_SEQUENCEDIAGRAMITEM_H

#include "mermaid/Layout.h"
#include "mermaid/qt/DiagramStyle.h"

#include <QQuickPaintedItem>
#include <QVariantList>
#include <qqmlregistration.h>

#include <optional>

namespace StructuraSystems::Mermaid {
    /**
     * Shows the diagram of `source`. implicitWidth and implicitHeight are the natural size of the diagram; a smaller
     * item scales it down (keeping the aspect ratio).
     *
     * The colours are the defaults of the light or dark theme (`dark`). A colour that is set stays, whatever `dark`
     * is and in whatever order the properties are set; resetting it (in QML: assigning `undefined`) goes back to the
     * theme default. Call registerQmlType() once before loading QML that uses `SequenceDiagram`.
     */
    class SequenceDiagramItem : public QQuickPaintedItem {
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
        explicit SequenceDiagramItem(QQuickItem *parent = nullptr);

        /** Registers `SequenceDiagram` for `import StructuraSystems.Mermaid 1.0`. */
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
        /** Colour of the message, participant, fragment and title texts. */
        void setTextColor(const QColor &color) { setColor(overrides.Text, color); }
        void resetTextColor() { resetColor(overrides.Text); }
        QColor lineColor() const { return style.Line; }
        void setLineColor(const QColor &color) { setColor(overrides.Line, color); }
        void resetLineColor() { resetColor(overrides.Line); }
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

        const Layout &diagramLayout() const { return layout; }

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

        void relayout();
        /** Computes the style from the theme and the overrides and announces the colours that changed. */
        void restyle();
        void setColor(std::optional<QColor> &target, const QColor &color);
        void resetColor(std::optional<QColor> &target);

        QString text;
        bool isDark = false;
        Overrides overrides;
        DiagramStyle style = DiagramStyle::light();  ///< Effective: theme, overrides and font.
        Diagram diagram;
        Layout layout;
        QVariantList found;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_SEQUENCEDIAGRAMITEM_H
