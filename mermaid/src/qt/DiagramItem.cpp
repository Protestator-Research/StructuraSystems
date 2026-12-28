#include "mermaid/qt/DiagramItem.h"

#include "mermaid/Parser.h"
#include "mermaid/qt/GraphDiagramPainter.h"
#include "mermaid/qt/QtTextMeasurer.h"
#include "mermaid/qt/SequencePainter.h"

#include <QPainter>
#include <QVariantMap>
#include <qqml.h>

#include <algorithm>

namespace StructuraSystems::Mermaid {
    DiagramItem::DiagramItem(QQuickItem *parent) : QQuickPaintedItem(parent) {
        setAntialiasing(true);
    }

    void DiagramItem::registerQmlType() {
        qmlRegisterType<DiagramItem>("StructuraSystems.Mermaid", 1, 0, "MermaidDiagram");
        qmlRegisterType<DiagramItem>("StructuraSystems.Mermaid", 1, 0, "SequenceDiagram");
    }

    const Layout &DiagramItem::diagramLayout() const {
        static const Layout none;
        const Layout *sequence = std::get_if<Layout>(&geometry);
        return sequence != nullptr ? *sequence : none;
    }

    QSizeF DiagramItem::naturalSize() const {
        return std::visit([](const auto &layout) {
            if constexpr (std::is_same_v<std::decay_t<decltype(layout)>, std::monostate>) {
                return QSizeF(0, 0);
            } else {
                return QSizeF(layout.Width, layout.Height);
            }
        }, geometry);
    }

    void DiagramItem::paint(QPainter *painter) {
        const QSizeF natural = naturalSize();
        if (painter == nullptr || natural.width() <= 0 || natural.height() <= 0) return;
        double scale = std::min({1.0, MaximumSide / natural.width(), MaximumSide / natural.height()});
        if (width() > 0) scale = std::min(scale, width() / natural.width());
        if (height() > 0) scale = std::min(scale, height() / natural.height());
        painter->save();
        painter->scale(scale, scale);
        std::visit([this, painter](const auto &layout) {
            using Kind = std::decay_t<decltype(layout)>;
            if constexpr (std::is_same_v<Kind, Layout>) {
                SequencePainter::paint(*painter, layout, style);
            } else if constexpr (!std::is_same_v<Kind, std::monostate>) {
                GraphDiagramPainter::paint(*painter, layout, style);
            }
        }, geometry);
        painter->restore();
    }

    void DiagramItem::setSource(const QString &source) {
        if (source == text) return;
        text = source;
        found.clear();
        model = std::monostate();
        if (!text.isEmpty()) {
            const QByteArray utf8 = text.toUtf8();
            AnyDiagram result = parseDiagram(std::string_view(utf8.constData(), static_cast<std::size_t>(utf8.size())));
            model = std::move(result.Model);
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

    void DiagramItem::relayout() {
        const QtTextMeasurer measurer(style.Font);
        geometry = std::visit([&measurer](const auto &diagram) -> AnyGeometry {
            using Kind = std::decay_t<decltype(diagram)>;
            if constexpr (std::is_same_v<Kind, Diagram>) {
                return layoutSequenceDiagram(diagram, measurer);
            } else if constexpr (std::is_same_v<Kind, ClassDiagram>) {
                return layoutClassDiagram(diagram, measurer);
            } else if constexpr (std::is_same_v<Kind, StateDiagram>) {
                return layoutStateDiagram(diagram, measurer);
            } else if constexpr (std::is_same_v<Kind, FlowDiagram>) {
                return layoutFlowchart(diagram, measurer);
            } else if constexpr (std::is_same_v<Kind, ErDiagram>) {
                return layoutErDiagram(diagram, measurer);
            } else {
                return std::monostate();
            }
        }, model);
        const QSizeF natural = naturalSize();
        const double scale = natural.isEmpty()
                ? 1.0 : std::min({1.0, MaximumSide / natural.width(), MaximumSide / natural.height()});
        setImplicitSize(natural.width() * scale, natural.height() * scale);
        update();
    }

    void DiagramItem::restyle() {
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

    void DiagramItem::setDark(bool dark) {
        if (dark == isDark) return;
        isDark = dark;
        restyle();
        emit darkChanged();
    }

    void DiagramItem::setFont(const QFont &font) {
        if (font == style.Font) return;
        style.Font = font;
        relayout();
        emit fontChanged();
    }

    void DiagramItem::setColor(std::optional<QColor> &target, const QColor &color) {
        // The override is recorded even if the colour is the current one: it must survive a change of the theme.
        if (!color.isValid() || target == color) return;
        target = color;
        restyle();
    }

    void DiagramItem::resetColor(std::optional<QColor> &target) {
        if (!target) return;
        target.reset();
        restyle();
    }
}
