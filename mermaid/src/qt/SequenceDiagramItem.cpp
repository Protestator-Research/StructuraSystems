#include "mermaid/qt/SequenceDiagramItem.h"

#include "mermaid/Parser.h"
#include "mermaid/qt/QtTextMeasurer.h"
#include "mermaid/qt/SequencePainter.h"

#include <QPainter>
#include <QVariantMap>
#include <qqml.h>

#include <algorithm>

namespace StructuraSystems::Mermaid {
    SequenceDiagramItem::SequenceDiagramItem(QQuickItem *parent) : QQuickPaintedItem(parent) {
        setAntialiasing(true);
    }

    void SequenceDiagramItem::registerQmlType() {
        qmlRegisterType<SequenceDiagramItem>("StructuraSystems.Mermaid", 1, 0, "SequenceDiagram");
    }

    void SequenceDiagramItem::paint(QPainter *painter) {
        if (painter == nullptr || layout.Width <= 0 || layout.Height <= 0) return;
        double scale = 1;
        if (width() > 0) scale = std::min(scale, width() / layout.Width);
        if (height() > 0) scale = std::min(scale, height() / layout.Height);
        painter->save();
        painter->scale(scale, scale);
        SequencePainter::paint(*painter, layout, style);
        painter->restore();
    }

    void SequenceDiagramItem::setSource(const QString &source) {
        if (source == text) return;
        text = source;
        found.clear();
        diagram = Diagram();
        if (!text.isEmpty()) {
            const QByteArray utf8 = text.toUtf8();
            ParseResult result = parseSequenceDiagram(std::string_view(utf8.constData(), static_cast<std::size_t>(utf8.size())));
            diagram = std::move(result.Diagram);
            for (const Problem &problem : result.Problems) {
                QVariantMap entry;
                entry.insert("severity", problem.Level == Severity::Error ? "error" : "warning");
                entry.insert("line", problem.Line);
                entry.insert("column", problem.Column);
                entry.insert("length", problem.Length);
                entry.insert("message", QString::fromStdString(problem.Message));
                found.append(entry);
            }
        }
        relayout();
        emit sourceChanged();
    }

    void SequenceDiagramItem::relayout() {
        if (text.isEmpty()) {
            layout = Layout();
        } else {
            layout = layoutSequenceDiagram(diagram, QtTextMeasurer(style.Font));
        }
        setImplicitSize(layout.Width, layout.Height);
        update();
    }

    void SequenceDiagramItem::restyle() {
        DiagramStyle next = isDark ? DiagramStyle::dark() : DiagramStyle::light();
        next.Font = style.Font;
        next.Background = overrides.Background.value_or(next.Background);
        if (overrides.Text) {
            next.MessageText = next.ParticipantText = next.FragmentText = next.TitleText = *overrides.Text;
        }
        next.Line = overrides.Line.value_or(next.Line);
        next.ParticipantFill = overrides.Participant.value_or(next.ParticipantFill);
        next.ParticipantBorder = overrides.ParticipantBorder.value_or(next.ParticipantBorder);
        next.NoteFill = overrides.Note.value_or(next.NoteFill);

        const DiagramStyle previous = style;
        style = next;
        update();
        // Every property has its own signal: with a shared one, a binding that reads `dark` and writes a colour
        // would be triggered by its own write.
        if (previous.Background != style.Background) emit backgroundColorChanged();
        if (previous.MessageText != style.MessageText) emit textColorChanged();
        if (previous.Line != style.Line) emit lineColorChanged();
        if (previous.ParticipantFill != style.ParticipantFill) emit participantColorChanged();
        if (previous.ParticipantBorder != style.ParticipantBorder) emit participantBorderColorChanged();
        if (previous.NoteFill != style.NoteFill) emit noteColorChanged();
    }

    void SequenceDiagramItem::setDark(bool dark) {
        if (dark == isDark) return;
        isDark = dark;
        restyle();
        emit darkChanged();
    }

    void SequenceDiagramItem::setFont(const QFont &font) {
        if (font == style.Font) return;
        style.Font = font;
        relayout();
        emit fontChanged();
    }

    void SequenceDiagramItem::setColor(std::optional<QColor> &target, const QColor &color) {
        // The override is recorded even if the colour is the current one: it must survive a change of the theme.
        if (!color.isValid() || target == color) return;
        target = color;
        restyle();
    }

    void SequenceDiagramItem::resetColor(std::optional<QColor> &target) {
        if (!target) return;
        target.reset();
        restyle();
    }
}
