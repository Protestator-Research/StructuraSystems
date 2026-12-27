#include "mermaid/qt/SequencePainter.h"

#include "mermaid/Color.h"
#include "mermaid/qt/QtTextMeasurer.h"

#include <QPainter>
#include <QPainterPath>

#include <cmath>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr double HeadLength = 10;
        constexpr double HeadWidth = 5;

        QRectF toQt(const Rect &rect) { return {rect.X, rect.Y, rect.Width, rect.Height}; }

        QColor colorOr(const std::string &css, const QColor &fallback) {
            const auto color = parseCssColor(css);
            return color ? QColor(color->Red, color->Green, color->Blue, color->Alpha) : fallback;
        }

        double luminance(const QColor &color) {
            return 0.299 * color.redF() + 0.587 * color.greenF() + 0.114 * color.blueF();
        }

        /** The opaque colour seen when `over` lies on the opaque colour `under`. */
        QColor blend(const QColor &over, const QColor &under) {
            const double alpha = over.alphaF();
            const auto mix = [&](double a, double b) { return static_cast<float>(a * alpha + b * (1 - alpha)); };
            return QColor::fromRgbF(mix(over.redF(), under.redF()), mix(over.greenF(), under.greenF()),
                                    mix(over.blueF(), under.blueF()));
        }

        /**
         * A colour of the diagram text as fill. It is made more transparent until the text colour of the theme can be
         * read on it (a light `box` in the dark theme becomes a tint).
         */
        QColor readableFill(QColor fill, const QColor &background, const QColor &text) {
            for (int i = 0; i < 12 && std::abs(luminance(blend(fill, background)) - luminance(text)) < 0.65; ++i) {
                fill.setAlphaF(fill.alphaF() * 0.75F);
            }
            return fill;
        }

        class Painting {
        public:
            Painting(QPainter &painter, const Layout &layout, const DiagramStyle &style)
                    : painter(painter), layout(layout), style(style) {}

            void run() {
                painter.save();
                painter.setRenderHint(QPainter::Antialiasing);
                painter.setRenderHint(QPainter::TextAntialiasing);
                painter.fillRect(QRectF(0, 0, layout.Width, layout.Height), style.Background);
                text(layout.Title, style.TitleText);
                boxes();
                backgrounds();
                lifelines();
                activations();
                fragments();
                messages();
                notes();
                participants();
                painter.restore();
            }

        private:
            QPen pen(const QColor &color, double width = 1.2, Qt::PenStyle line = Qt::SolidLine) const {
                QPen result(color, width, line);
                result.setCapStyle(Qt::FlatCap);
                result.setJoinStyle(Qt::MiterJoin);
                if (line == Qt::DashLine) result.setDashPattern({5, 3});
                return result;
            }

            void text(const TextBlock &block, const QColor &color) {
                if (block.Lines.empty()) return;
                painter.setFont(fontForRole(style.Font, block.Role));
                painter.setPen(color);
                double y = block.Bounds.Y;
                for (const std::string &line : block.Lines) {
                    painter.drawText(QRectF(block.Bounds.X - 2, y, block.Bounds.Width + 4, block.LineHeight),
                                     Qt::AlignCenter | Qt::TextDontClip | Qt::TextSingleLine,
                                     QString::fromStdString(line));
                    y += block.LineHeight;
                }
            }

            void boxes() {
                for (const BoxLayout &box : layout.Boxes) {
                    const QColor fill = boxFill(box);
                    painter.setPen(pen(style.BoxBorder));
                    painter.setBrush(fill);
                    painter.drawRect(toQt(box.Bounds));
                    text(box.Label, style.FragmentText);
                }
            }

            QColor boxFill(const BoxLayout &box) const {
                return readableFill(colorOr(box.Color, Qt::transparent), style.Background, style.MessageText);
            }

            void backgrounds() {
                for (const BackgroundLayout &background : layout.Backgrounds) {
                    painter.fillRect(toQt(background.Bounds),
                                     readableFill(colorOr(background.Color, style.RectFill), style.Background,
                                                  style.MessageText));
                }
            }

            void lifelines() {
                for (const ParticipantLayout &participant : layout.Participants) {
                    painter.setPen(pen(style.Lifeline, 1, Qt::DashLine));
                    painter.drawLine(QPointF(participant.LifelineX, participant.LifelineStart),
                                     QPointF(participant.LifelineX, participant.LifelineEnd));
                }
            }

            void activations() {
                painter.setPen(pen(style.ActivationBorder));
                painter.setBrush(style.ActivationFill);
                for (const ActivationLayout &activation : layout.Activations) {
                    painter.drawRect(toQt(activation.Bounds));
                }
            }

            void labelWithBackground(const TextBlock &block, const QColor &color) {
                if (block.Lines.empty()) return;
                // Hides the lines behind the text, in the colour of the box it stands on.
                QColor background = style.Background;
                for (const BoxLayout &box : layout.Boxes) {
                    if (toQt(box.Bounds).contains(toQt(block.Bounds).center())) {
                        background = blend(boxFill(box), style.Background);
                    }
                }
                background.setAlpha(215);
                painter.fillRect(toQt(block.Bounds).adjusted(-2, 0, 2, 0), background);
                text(block, color);
            }

            void fragments() {
                for (const FragmentLayout &fragment : layout.Fragments) {
                    painter.setBrush(Qt::NoBrush);
                    painter.setPen(pen(style.FragmentBorder));
                    painter.drawRect(toQt(fragment.Bounds));
                    for (const SectionLayout &section : fragment.Sections) {
                        painter.setPen(pen(style.FragmentBorder, 1, Qt::DashLine));
                        painter.drawLine(QPointF(fragment.Bounds.X, section.Y),
                                         QPointF(fragment.Bounds.right(), section.Y));
                        labelWithBackground(section.Label, style.FragmentText);
                    }
                    const QRectF tab = toQt(fragment.Tab);
                    QPainterPath corner;
                    corner.moveTo(tab.topLeft());
                    corner.lineTo(tab.topRight());
                    corner.lineTo(tab.right(), tab.bottom() - 6);
                    corner.lineTo(tab.right() - 6, tab.bottom());
                    corner.lineTo(tab.bottomLeft());
                    corner.closeSubpath();
                    painter.setPen(pen(style.FragmentBorder));
                    painter.setBrush(style.FragmentLabelFill);
                    painter.drawPath(corner);
                    text(fragment.Keyword, style.FragmentText);
                    labelWithBackground(fragment.Condition, style.FragmentText);
                }
            }

            /** Arrow head with its tip at `tip`; `direction` is +1 if the line arrives from the left. */
            void head(ArrowHead kind, const QPointF &tip, double direction) {
                const double back = tip.x() - direction * HeadLength;
                painter.setPen(pen(style.Line));
                painter.setBrush(style.Line);
                switch (kind) {
                    case ArrowHead::None:
                        break;
                    case ArrowHead::Filled:
                        painter.drawPolygon(QPolygonF({tip, {back, tip.y() - HeadWidth}, {back, tip.y() + HeadWidth}}));
                        break;
                    case ArrowHead::Cross: {
                        const double x = tip.x() - direction * HeadWidth;
                        painter.setPen(pen(style.Line, 1.8));
                        painter.drawLine(QPointF(x - 5, tip.y() - 5), QPointF(x + 5, tip.y() + 5));
                        painter.drawLine(QPointF(x - 5, tip.y() + 5), QPointF(x + 5, tip.y() - 5));
                        break;
                    }
                    case ArrowHead::Async:
                        painter.drawLine(QPointF(back, tip.y() - HeadWidth), tip);
                        painter.drawLine(QPointF(back, tip.y() + HeadWidth), tip);
                        break;
                    case ArrowHead::HalfTop:
                        painter.drawPolygon(QPolygonF({tip, {back, tip.y() - HeadWidth - 1}, {back, tip.y()}}));
                        break;
                    case ArrowHead::HalfBottom:
                        painter.drawPolygon(QPolygonF({tip, {back, tip.y() + HeadWidth + 1}, {back, tip.y()}}));
                        break;
                    case ArrowHead::StickTop:
                        painter.drawLine(QPointF(back, tip.y() - HeadWidth - 1), tip);
                        break;
                    case ArrowHead::StickBottom:
                        painter.drawLine(QPointF(back, tip.y() + HeadWidth + 1), tip);
                        break;
                }
            }

            void messages() {
                for (const MessageLayout &message : layout.Messages) {
                    const QPointF start(message.Start.X, message.Start.Y);
                    const QPointF end(message.End.X, message.End.Y);
                    const Qt::PenStyle line = message.Style == LineStyle::Dotted ? Qt::DashLine : Qt::SolidLine;
                    painter.setBrush(Qt::NoBrush);
                    painter.setPen(pen(style.Line, 1.3, line));
                    if (message.Self) {
                        QPainterPath loop(start);
                        loop.cubicTo(QPointF(message.LoopRight + 8, start.y() - 2),
                                     QPointF(message.LoopRight + 8, end.y() + 2), end);
                        painter.drawPath(loop);
                        head(message.HeadAtTarget, end, -1);
                        head(message.HeadAtSource, start, -1);
                    } else {
                        const double direction = end.x() >= start.x() ? 1 : -1;
                        // Arrow heads end at the circle of a central connection.
                        const QPointF tail = start + QPointF(message.CentralAtSource ? direction * 4 : 0, 0);
                        const QPointF tip = end - QPointF(message.CentralAtTarget ? direction * 4 : 0, 0);
                        painter.drawLine(tail, tip);
                        head(message.HeadAtTarget, tip, direction);
                        head(message.HeadAtSource, tail, -direction);
                    }
                    painter.setPen(pen(style.Line));
                    painter.setBrush(style.Background);
                    if (message.CentralAtSource) painter.drawEllipse(start, 4, 4);
                    if (message.CentralAtTarget) painter.drawEllipse(end, 4, 4);
                    text(message.Text, style.MessageText);
                    if (!message.Number.empty()) {
                        painter.setPen(Qt::NoPen);
                        painter.setBrush(style.NumberFill);
                        painter.drawEllipse(toQt(message.NumberBounds));
                        painter.setFont(fontForRole(style.Font, TextRole::Number));
                        painter.setPen(style.NumberText);
                        painter.drawText(toQt(message.NumberBounds), Qt::AlignCenter | Qt::TextDontClip,
                                         QString::fromStdString(message.Number));
                    }
                }
            }

            void notes() {
                for (const NoteLayout &note : layout.Notes) {
                    painter.setPen(pen(style.NoteBorder));
                    painter.setBrush(style.NoteFill);
                    painter.drawRect(toQt(note.Bounds));
                    text(note.Text, style.NoteText);
                }
            }

            /** Figure of the participant types that are no plain box. */
            void icon(ParticipantType type, const Rect &bounds) {
                const QRectF r = toQt(bounds);
                const double w = r.width();
                const double h = r.height();
                const QPointF c = r.center();
                painter.setPen(pen(style.ParticipantBorder, 1.6));
                painter.setBrush(style.ParticipantFill);
                switch (type) {
                    case ParticipantType::Participant:
                        break;
                    case ParticipantType::Actor: {
                        const double radius = h * 0.16;
                        const double neck = r.top() + 2 * radius;
                        const double hip = r.top() + h * 0.68;
                        painter.drawEllipse(QPointF(c.x(), r.top() + radius), radius, radius);
                        painter.drawLine(QPointF(c.x(), neck), QPointF(c.x(), hip));
                        painter.drawLine(QPointF(c.x() - w * 0.3, neck + h * 0.12),
                                         QPointF(c.x() + w * 0.3, neck + h * 0.12));
                        painter.drawLine(QPointF(c.x(), hip), QPointF(c.x() - w * 0.25, r.bottom()));
                        painter.drawLine(QPointF(c.x(), hip), QPointF(c.x() + w * 0.25, r.bottom()));
                        break;
                    }
                    case ParticipantType::Boundary:
                        painter.drawEllipse(QPointF(c.x() + w * 0.12, c.y()), h * 0.36, h * 0.36);
                        painter.drawLine(QPointF(r.left() + w * 0.02, c.y()), QPointF(c.x() + w * 0.12 - h * 0.36, c.y()));
                        painter.drawLine(QPointF(r.left() + w * 0.02, c.y() - h * 0.3),
                                         QPointF(r.left() + w * 0.02, c.y() + h * 0.3));
                        break;
                    case ParticipantType::Control:
                        painter.drawEllipse(c, h * 0.38, h * 0.38);
                        painter.drawLine(QPointF(c.x() - 2, c.y() - h * 0.38), QPointF(c.x() + 4, c.y() - h * 0.38 - 5));
                        painter.drawLine(QPointF(c.x() - 2, c.y() - h * 0.38), QPointF(c.x() + 4, c.y() - h * 0.38 + 4));
                        break;
                    case ParticipantType::Entity:
                        painter.drawEllipse(QPointF(c.x(), c.y() - h * 0.06), h * 0.36, h * 0.36);
                        painter.drawLine(QPointF(c.x() - h * 0.4, r.bottom() - h * 0.08),
                                         QPointF(c.x() + h * 0.4, r.bottom() - h * 0.08));
                        break;
                    case ParticipantType::Database: {
                        const double left = c.x() - w * 0.38;
                        const double width = w * 0.76;
                        const double cap = h * 0.24;
                        QPainterPath body;
                        body.moveTo(left, r.top() + cap / 2);
                        body.lineTo(left, r.bottom() - cap / 2);
                        body.arcTo(QRectF(left, r.bottom() - cap, width, cap), 180, 180);
                        body.lineTo(left + width, r.top() + cap / 2);
                        painter.drawPath(body);
                        painter.drawEllipse(QRectF(left, r.top(), width, cap));
                        break;
                    }
                    case ParticipantType::Collections:
                        painter.drawRect(QRectF(r.left() + w * 0.2, r.top() + 1, w * 0.7, h * 0.72));
                        painter.drawRect(QRectF(r.left() + w * 0.08, r.top() + h * 0.2, w * 0.7, h * 0.72));
                        break;
                    case ParticipantType::Queue: {
                        const double top = r.top() + h * 0.18;
                        const double height = h * 0.64;
                        const double cap = w * 0.22;
                        QPainterPath body;
                        body.moveTo(r.left() + cap / 2, top);
                        body.lineTo(r.right() - cap / 2, top);
                        body.arcTo(QRectF(r.right() - cap, top, cap, height), 90, -180);
                        body.lineTo(r.left() + cap / 2, top + height);
                        body.arcTo(QRectF(r.left(), top, cap, height), 270, -180);
                        painter.drawPath(body);
                        painter.drawArc(QRectF(r.right() - cap, top, cap, height), 90 * 16, 180 * 16);
                        break;
                    }
                }
            }

            void participant(ParticipantType type, const ParticipantShape &shape) {
                if (type == ParticipantType::Participant) {
                    painter.setPen(pen(style.ParticipantBorder, 1.4));
                    painter.setBrush(style.ParticipantFill);
                    painter.drawRoundedRect(toQt(shape.Bounds), 3, 3);
                    text(shape.Label, style.ParticipantText);
                } else {
                    icon(type, shape.Icon);
                    text(shape.Label, style.MessageText);
                }
            }

            void participants() {
                for (const ParticipantLayout &p : layout.Participants) {
                    participant(p.Type, p.Top);
                    if (p.HasBottom) participant(p.Type, p.Bottom);
                    if (p.Destroyed) {
                        painter.setPen(pen(style.Line, 2.2));
                        const QPointF c(p.LifelineX, p.LifelineEnd);
                        painter.drawLine(c + QPointF(-7, -7), c + QPointF(7, 7));
                        painter.drawLine(c + QPointF(-7, 7), c + QPointF(7, -7));
                    }
                }
            }

            QPainter &painter;
            const Layout &layout;
            const DiagramStyle &style;
        };
    }

    void SequencePainter::paint(QPainter &painter, const Layout &layout, const DiagramStyle &style) {
        Painting(painter, layout, style).run();
    }
}
