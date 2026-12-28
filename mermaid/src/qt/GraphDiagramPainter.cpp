#include "mermaid/qt/GraphDiagramPainter.h"

#include "PaintSupport.h"
#include "mermaid/qt/QtTextMeasurer.h"

#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

namespace StructuraSystems::Mermaid {
    namespace {
        using Painting::blend;
        using Painting::cssColor;
        using Painting::luminance;
        using Painting::pen;
        using Painting::readableFill;
        using Painting::toQt;

        constexpr double CornerRadius = 8;

        QPointF toPoint(const Point &p) { return {p.X, p.Y}; }

        /** The colour, or black or white if it cannot be read on what is behind it. */
        QColor contrasting(const QColor &colour, const QColor &behind) {
            if (std::abs(luminance(colour) - luminance(behind)) >= 0.3) return colour;
            return luminance(behind) > 0.5 ? QColor(Qt::black) : QColor(Qt::white);
        }

        /** The lines of a block, aligned at its left edge. */
        void drawLeft(QPainter &painter, const QFont &font, const TextBlock &block, const QColor &colour) {
            painter.setFont(fontForRole(font, block.Role));
            painter.setPen(colour);
            double y = block.Bounds.Y;
            for (const std::string &line : block.Lines) {
                painter.drawText(QRectF(block.Bounds.X, y, block.Bounds.Width + 4, block.LineHeight),
                                 Qt::AlignLeft | Qt::AlignVCenter | Qt::TextDontClip | Qt::TextSingleLine,
                                 QString::fromStdString(line));
                y += block.LineHeight;
            }
        }

        /** `share` of the second colour in the first. */
        QColor mix(const QColor &first, const QColor &second, double share) {
            const auto part = [share](int a, int b) { return static_cast<int>(a + (b - a) * share + 0.5); };
            return {part(first.red(), second.red()), part(first.green(), second.green()),
                    part(first.blue(), second.blue())};
        }

        /** A polyline with rounded corners. */
        QPainterPath rounded(const std::vector<Point> &points) {
            std::vector<QPointF> clean;
            for (const Point &point : points) {
                const QPointF p = toPoint(point);
                if (clean.empty() || QLineF(clean.back(), p).length() > 0.5) clean.push_back(p);
            }
            QPainterPath path;
            if (clean.size() < 2) return path;
            path.moveTo(clean.front());
            for (std::size_t i = 1; i + 1 < clean.size(); ++i) {
                const QLineF in(clean[i], clean[i - 1]);
                const QLineF out(clean[i], clean[i + 1]);
                const double radius = std::min({CornerRadius, in.length() / 2, out.length() / 2});
                path.lineTo(in.pointAt(radius / in.length()));
                path.quadTo(clean[i], out.pointAt(radius / out.length()));
            }
            path.lineTo(clean.back());
            return path;
        }

        /** Unit vector along the last part of the line, towards its end. */
        QPointF directionAt(const std::vector<Point> &points, bool atEnd) {
            const std::size_t n = points.size();
            const QPointF tip = toPoint(atEnd ? points[n - 1] : points[0]);
            for (std::size_t i = 1; i < n; ++i) {
                const QPointF from = toPoint(atEnd ? points[n - 1 - i] : points[i]);
                const QLineF line(from, tip);
                if (line.length() > 1) return (tip - from) / line.length();
            }
            return {0, 1};
        }

        class GraphPainting {
        public:
            GraphPainting(QPainter &painter, const DiagramStyle &style) : painter(painter), style(style) {
                painter.save();
                painter.setRenderHint(QPainter::Antialiasing);
                painter.setRenderHint(QPainter::TextAntialiasing);
            }

            ~GraphPainting() { painter.restore(); }

            void background(double width, double height) {
                painter.fillRect(QRectF(0, 0, width, height), style.Background);
            }

            void text(const TextBlock &block, const QColor &color) {
                Painting::drawText(painter, style.Font, block, color);
            }

            /** A translucent area that groups things: namespaces and composite states. */
            void container(const Rect &bounds, const BoxStyle &box, double radius) {
                QColor fill = style.ParticipantFill;
                fill.setAlphaF(0.28F);
                if (const auto own = cssColor(box.Fill)) fill = readableFill(*own, under(bounds), style.MessageText);
                const QColor seen = blend(fill, under(bounds));
                QPen border = pen(cssColor(box.Stroke).value_or(style.ParticipantBorder),
                                  box.StrokeWidth > 0 ? box.StrokeWidth : 1.2);
                if (box.Dashed) border.setStyle(Qt::DashLine);
                painter.setPen(border);
                painter.setBrush(fill);
                painter.drawRoundedRect(toQt(bounds), radius, radius);
                containers.emplace_back(toQt(bounds), seen);
            }

            /** The colour that is seen behind the given area. */
            QColor under(const Rect &bounds) const {
                QColor colour = style.Background;
                const QPointF centre = toQt(bounds).center();
                for (const auto &[area, seen] : containers) {
                    if (area.contains(centre) && area != toQt(bounds)) colour = seen;
                }
                return colour;
            }

            /** Fill, frame and text colour of a box. */
            struct Colours {
                QColor Fill;
                QColor Stroke;
                QColor Text;
            };

            Colours colours(const BoxStyle &box, const Rect &bounds) const {
                Colours result{style.ParticipantFill, style.ParticipantBorder, style.ParticipantText};
                const QColor behind = under(bounds);
                const auto fill = cssColor(box.Fill);
                const auto text = cssColor(box.Text);
                if (fill) result.Fill = text ? *fill : readableFill(*fill, behind, style.ParticipantText);
                result.Stroke = cssColor(box.Stroke).value_or(result.Stroke);
                if (text) result.Text = *text;
                // A colour of the diagram text must be readable on what is behind it.
                const QColor seen = blend(result.Fill, behind);
                if (std::abs(luminance(result.Text) - luminance(seen)) < 0.3) {
                    result.Text = luminance(seen) > 0.5 ? QColor(Qt::black) : QColor(Qt::white);
                }
                return result;
            }

            void boxShape(const BoxStyle &box, const Colours &colour, const Rect &bounds, double radius) {
                QPen border = pen(colour.Stroke, box.StrokeWidth > 0 ? box.StrokeWidth : 1.4);
                if (box.Dashed) border.setStyle(Qt::DashLine);
                painter.setPen(border);
                painter.setBrush(colour.Fill);
                painter.drawRoundedRect(toQt(bounds), radius, radius);
            }

            void line(const std::vector<Point> &points, bool dashed, const QColor &colour) {
                painter.setBrush(Qt::NoBrush);
                painter.setPen(pen(colour, 1.3, dashed ? Qt::DashLine : Qt::SolidLine));
                painter.drawPath(rounded(points));
            }

            /** A head at one end of a line, pointing to the end. */
            void head(const std::vector<Point> &points, bool atEnd, RelationEnd kind) {
                if (kind == RelationEnd::None || points.size() < 2) return;
                const QPointF tip = toPoint(atEnd ? points.back() : points.front());
                const QPointF d = directionAt(points, atEnd);
                const QPointF n(-d.y(), d.x());
                painter.setPen(pen(style.Line, 1.3));
                switch (kind) {
                    case RelationEnd::None:
                        break;
                    case RelationEnd::Inheritance:
                        painter.setBrush(style.Background);
                        painter.drawPolygon(QPolygonF({tip, tip - d * 13 + n * 7, tip - d * 13 - n * 7}));
                        break;
                    case RelationEnd::Composition:
                    case RelationEnd::Aggregation:
                        painter.setBrush(kind == RelationEnd::Composition ? style.Line : style.Background);
                        painter.drawPolygon(
                                QPolygonF({tip, tip - d * 8 + n * 5, tip - d * 16, tip - d * 8 - n * 5}));
                        break;
                    case RelationEnd::Arrow:
                        painter.setBrush(Qt::NoBrush);
                        painter.drawPolyline(QPolygonF({tip - d * 11 + n * 6, tip, tip - d * 11 - n * 6}));
                        break;
                    case RelationEnd::Lollipop:
                        painter.setBrush(style.Background);
                        painter.drawEllipse(tip - d * 6, 6, 6);
                        break;
                }
            }

            /**
             * The marks of a cardinality at one end of a relationship: what says "one" or "many" at the entity, what
             * says "zero" or "one" further away.
             */
            void cardinality(const std::vector<Point> &points, bool atEnd, ErCardinality kind) {
                if (points.size() < 2) return;
                const QPointF tip = toPoint(atEnd ? points.back() : points.front());
                const QPointF d = directionAt(points, atEnd);
                const QPointF n(-d.y(), d.x());
                const auto bar = [&](double at) {
                    painter.drawLine(tip - d * at + n * 7, tip - d * at - n * 7);
                };
                const auto foot = [&]() {
                    const QPointF heel = tip - d * 11;
                    painter.drawLine(heel, tip + n * 7);
                    painter.drawLine(heel, tip - n * 7);
                };
                const auto ring = [&](double at) {
                    painter.setBrush(style.Background);
                    painter.drawEllipse(tip - d * at, 4.5, 4.5);
                };
                painter.setPen(pen(style.Line, 1.3));
                painter.setBrush(Qt::NoBrush);
                switch (kind) {
                    case ErCardinality::ZeroOrOne:
                        bar(7);
                        ring(15);
                        break;
                    case ErCardinality::ExactlyOne:
                        bar(7);
                        bar(12);
                        break;
                    case ErCardinality::ZeroOrMore:
                        foot();
                        ring(16.5);
                        break;
                    case ErCardinality::OneOrMore:
                        foot();
                        bar(14);
                        break;
                    case ErCardinality::Parent:
                        break;  // Mermaid has no mark for it: the line runs to the entity.
                }
            }

            void labelWithBackground(const TextBlock &block, const QColor &color) {
                if (block.Lines.empty()) return;
                QColor background = under(block.Bounds);
                background.setAlpha(255);  // the line must not shine through the text
                painter.fillRect(toQt(block.Bounds).adjusted(-3, 0, 3, 0), background);
                text(block, color);
            }

            void note(const Rect &bounds, const TextBlock &content) {
                painter.setPen(pen(style.NoteBorder));
                painter.setBrush(style.NoteFill);
                painter.drawRect(toQt(bounds));
                text(content, style.NoteText);
            }

            QPainter &painter;
            const DiagramStyle &style;
            std::vector<std::pair<QRectF, QColor>> containers;
        };

        void members(GraphPainting &g, const ClassBoxLayout &box, const QColor &color) {
            for (const MemberLayout &member : box.Members) {
                QFont font = fontForRole(g.style.Font, member.Abstract ? TextRole::Emphasis : TextRole::Message);
                if (member.Static) font.setUnderline(true);
                if (box.Style.Italic) font.setItalic(true);
                if (box.Style.Bold) font.setBold(true);
                g.painter.setFont(font);
                g.painter.setPen(color);
                g.painter.drawText(toQt(member.Bounds).adjusted(0, 0, 4, 0),
                                   Qt::AlignLeft | Qt::AlignVCenter | Qt::TextDontClip | Qt::TextSingleLine,
                                   QString::fromStdString(member.Text));
            }
        }
    }

    namespace {
        QPolygonF polygon(const std::vector<Point> &points) {
            QPolygonF result;
            result.reserve(static_cast<qsizetype>(points.size()));
            for (const Point &point : points) result.append(toPoint(point));
            return result;
        }

        /** The head of a flowchart link, pointing to one end of it. */
        void flowHead(QPainter &painter, const std::vector<Point> &points, bool atEnd, FlowHead kind,
                      const QColor &colour, const QColor &background, double width) {
            if (kind == FlowHead::None || points.size() < 2) return;
            const QPointF tip = toPoint(atEnd ? points.back() : points.front());
            const QPointF d = directionAt(points, atEnd);
            const QPointF n(-d.y(), d.x());
            const double scale = 1 + std::max(0.0, std::min(width, 8.0) - 1.3) * 0.2;
            switch (kind) {
                case FlowHead::None:
                    break;
                case FlowHead::Arrow:
                    painter.setPen(pen(colour, 1));
                    painter.setBrush(colour);
                    painter.drawPolygon(QPolygonF({tip, tip - (d * 10 - n * 5) * scale,
                                                   tip - (d * 10 + n * 5) * scale}));
                    break;
                case FlowHead::Circle:
                    painter.setPen(pen(colour, 1.4));
                    painter.setBrush(background);
                    painter.drawEllipse(tip - d * 5 * scale, 4.5 * scale, 4.5 * scale);
                    break;
                case FlowHead::Cross: {
                    painter.setPen(pen(colour, 2));
                    const QPointF centre = tip - d * 6 * scale;
                    painter.drawLine(centre + (d + n) * 4.5 * scale, centre - (d + n) * 4.5 * scale);
                    painter.drawLine(centre + (d - n) * 4.5 * scale, centre - (d - n) * 4.5 * scale);
                    break;
                }
            }
        }

        double widthOf(const FlowLinkLayout &link) {
            if (link.Style.StrokeWidth > 0) return std::min(link.Style.StrokeWidth, 12.0);
            return link.Stroke == FlowStroke::Thick ? 3.2 : 1.3;
        }
    }

    void GraphDiagramPainter::paint(QPainter &painter, const FlowLayout &layout, const DiagramStyle &style) {
        GraphPainting g(painter, style);
        g.background(layout.Width, layout.Height);
        g.text(layout.Title, style.TitleText);
        // Outer subgraphs come first.
        for (const FlowContainerLayout &space : layout.Subgraphs) {
            g.container(space.Bounds, space.Style, 4);
            const QColor seen = g.containers.back().second;
            QColor text = cssColor(space.Style.Text).value_or(style.MessageText);
            if (std::abs(luminance(text) - luminance(seen)) < 0.3) {
                text = luminance(seen) > 0.5 ? QColor(Qt::black) : QColor(Qt::white);
            }
            g.text(space.Title, text);
        }
        for (const FlowLinkLayout &link : layout.Links) {
            if (link.Points.size() < 2) continue;
            QPen line = pen(cssColor(link.Style.Stroke).value_or(style.Line), widthOf(link),
                            link.Style.Dashed ? Qt::DashLine : Qt::SolidLine);
            if (link.Stroke == FlowStroke::Dotted) {
                line.setStyle(Qt::CustomDashLine);
                line.setDashPattern({2.5, 3});
            }
            painter.setBrush(Qt::NoBrush);
            painter.setPen(line);
            painter.drawPath(rounded(link.Points));
        }
        for (const FlowNodeLayout &node : layout.Nodes) {
            const auto colour = g.colours(node.Style, node.Bounds);
            QPen border = pen(colour.Stroke, node.Style.StrokeWidth > 0 ? std::min(node.Style.StrokeWidth, 12.0) : 1.4);
            if (node.Style.Dashed) border.setStyle(Qt::DashLine);
            border.setJoinStyle(Qt::RoundJoin);
            painter.setPen(border);
            painter.setBrush(colour.Fill);
            for (const auto &sheet : node.Behind) painter.drawPolygon(polygon(sheet));
            if (node.Outlined) {
                // A closed path has a join where the outline starts, too.
                QPainterPath outline;
                outline.addPolygon(polygon(node.Outline));
                outline.closeSubpath();
                outline.setFillRule(Qt::WindingFill);
                painter.drawPath(outline);
            }
            painter.setBrush(Qt::NoBrush);
            for (const auto &line : node.Decorations) painter.drawPolyline(polygon(line));
            const bool bar = node.Shape == FlowShape::Fork || node.Shape == FlowShape::FilledCircle;
            painter.setBrush(bar ? cssColor(node.Style.Fill).value_or(style.Line)
                                 : cssColor(node.Style.Stroke).value_or(style.Line));
            for (const auto &area : node.Solid) painter.drawPolygon(polygon(area));

            // Without a drawn outline the text stands on what is behind the node.
            QColor text = colour.Text;
            if (!node.Outlined) text = cssColor(node.Style.Text).value_or(style.MessageText);
            painter.save();
            QFont font = style.Font;
            if (node.Style.Italic) font.setItalic(true);
            if (node.Style.Bold) font.setBold(true);
            Painting::drawText(painter, font, node.Label, text);
            painter.restore();
        }
        // Heads and labels lie over the nodes.
        for (const FlowLinkLayout &link : layout.Links) {
            const QColor colour = cssColor(link.Style.Stroke).value_or(style.Line);
            flowHead(painter, link.Points, false, link.HeadAtFrom, colour, style.Background, widthOf(link));
            flowHead(painter, link.Points, true, link.HeadAtTo, colour, style.Background, widthOf(link));
        }
        for (const FlowLinkLayout &link : layout.Links) {
            QColor text = cssColor(link.Style.Text).value_or(style.MessageText);
            const QColor seen = g.under(link.Label.Bounds);
            if (std::abs(luminance(text) - luminance(seen)) < 0.3) {
                text = luminance(seen) > 0.5 ? QColor(Qt::black) : QColor(Qt::white);
            }
            g.labelWithBackground(link.Label, text);
        }
    }

    void GraphDiagramPainter::paint(QPainter &painter, const ErLayout &layout, const DiagramStyle &style) {
        GraphPainting g(painter, style);
        g.background(layout.Width, layout.Height);
        g.text(layout.Title, style.TitleText);
        // Outer subgraphs come first.
        for (const FlowContainerLayout &space : layout.Subgraphs) {
            g.container(space.Bounds, space.Style, 4);
            const QColor seen = g.containers.back().second;
            g.text(space.Title, contrasting(cssColor(space.Style.Text).value_or(style.MessageText), seen));
        }
        for (const ErRelationshipLayout &relationship : layout.Relationships) {
            if (relationship.Points.size() < 2) continue;
            g.line(relationship.Points, !relationship.Identifying, style.Line);
        }
        for (const ErEntityLayout &entity : layout.Entities) {
            const QColor behind = g.under(entity.Bounds);
            auto colour = g.colours(entity.Style, entity.Bounds);
            const QColor header = blend(colour.Fill, behind);
            const bool own = cssColor(entity.Style.Fill).has_value();
            const QRectF box = toQt(entity.Bounds);
            QPainterPath shape;
            shape.addRoundedRect(box, 3, 3);
            painter.fillPath(shape, header);
            painter.save();
            painter.setClipPath(shape);
            QFont font = style.Font;
            if (entity.Style.Italic) font.setItalic(true);
            if (entity.Style.Bold) font.setBold(true);
            Painting::drawText(painter, fontForRole(font, TextRole::Heading), entity.Name,
                               contrasting(colour.Text, header));
            bool odd = true;
            for (const ErRowLayout &row : entity.Rows) {
                // Every other row is closer to the colour of the header.
                // A fill of the diagram stays close to itself: its text colour was chosen for it.
                const double share = odd ? (own ? 0.12 : 0.2) : (own ? 0.3 : 0.75);
                const QColor shade = mix(header, style.Background, share);
                odd = !odd;
                painter.fillRect(toQt(row.Bounds), shade);
                const QColor text = contrasting(colour.Text, shade);
                for (const TextBlock &cell : row.Cells) drawLeft(painter, font, cell, text);
            }
            if (!entity.Rows.empty()) {
                const double top = entity.Rows.front().Bounds.Y;
                painter.setPen(pen(colour.Stroke, 1));
                painter.drawLine(QPointF(box.left(), top), QPointF(box.right(), top));
                for (const double x : entity.Columns) {
                    painter.drawLine(QPointF(x, top), QPointF(x, box.bottom()));
                }
            }
            painter.restore();
            QPen border = pen(colour.Stroke, entity.Style.StrokeWidth > 0 ? std::min(entity.Style.StrokeWidth, 12.0)
                                                                          : 1.4);
            if (entity.Style.Dashed) border.setStyle(Qt::DashLine);
            painter.setPen(border);
            painter.setBrush(Qt::NoBrush);
            painter.drawPath(shape);
        }
        // The marks and labels lie over the entities.
        for (const ErRelationshipLayout &relationship : layout.Relationships) {
            g.cardinality(relationship.Points, false, relationship.FromCardinality);
            g.cardinality(relationship.Points, true, relationship.ToCardinality);
        }
        for (const ErRelationshipLayout &relationship : layout.Relationships) {
            g.labelWithBackground(relationship.Label,
                                  contrasting(style.MessageText, g.under(relationship.Label.Bounds)));
        }
    }

    void GraphDiagramPainter::paint(QPainter &painter, const ClassLayout &layout, const DiagramStyle &style) {
        GraphPainting g(painter, style);
        g.background(layout.Width, layout.Height);
        g.text(layout.Title, style.TitleText);
        for (const ContainerLayout &space : layout.Namespaces) {
            g.container(space.Bounds, BoxStyle(), 4);
            g.text(space.Title, style.MessageText);
        }
        for (const std::vector<Point> &points : layout.NoteLines) g.line(points, true, style.NoteBorder);
        for (const RelationLayout &relation : layout.Relations) {
            g.line(relation.Points, relation.Line == RelationLine::Dashed, style.Line);
        }
        for (const ClassBoxLayout &box : layout.Classes) {
            const auto colour = g.colours(box.Style, box.Bounds);
            if (box.Interface) {
                painter.setPen(pen(colour.Stroke, 1.6));
                painter.setBrush(colour.Fill);
                painter.drawEllipse(toQt(box.Bounds));
                g.text(box.Name, style.MessageText);
                continue;
            }
            g.boxShape(box.Style, colour, box.Bounds, 3);
            painter.setPen(pen(colour.Stroke, 1));
            for (const double y : {box.FirstSeparator, box.SecondSeparator}) {
                painter.drawLine(QPointF(box.Bounds.X, y), QPointF(box.Bounds.right(), y));
            }
            g.text(box.Annotations, colour.Text);
            g.text(box.Name, colour.Text);
            members(g, box, colour.Text);
        }
        for (const NoteLayout &note : layout.Notes) g.note(note.Bounds, note.Text);
        for (const RelationLayout &relation : layout.Relations) {
            g.head(relation.Points, false, relation.HeadAtFrom);
            g.head(relation.Points, true, relation.HeadAtTo);
            g.labelWithBackground(relation.Label, style.MessageText);
            g.text(relation.FromMultiplicity, style.MessageText);
            g.text(relation.ToMultiplicity, style.MessageText);
        }
    }

    void GraphDiagramPainter::paint(QPainter &painter, const StateLayout &layout, const DiagramStyle &style) {
        GraphPainting g(painter, style);
        g.background(layout.Width, layout.Height);
        g.text(layout.Title, style.TitleText);
        // Composite states come before their content.
        for (const StateBoxLayout &box : layout.States) {
            if (box.Kind != StateKind::Composite) continue;
            g.container(box.Bounds, box.Style, 10);
            const auto colour = g.colours(box.Style, box.Bounds);
            const QColor text = cssColor(box.Style.Text) ? colour.Text : style.MessageText;
            painter.setPen(pen(cssColor(box.Style.Stroke).value_or(style.ParticipantBorder), 1));
            painter.drawLine(QPointF(box.Bounds.X, box.Separator), QPointF(box.Bounds.right(), box.Separator));
            for (const auto &[from, to] : box.Dividers) {
                painter.setPen(pen(style.ParticipantBorder, 1.2, Qt::DashLine));
                painter.drawLine(toPoint(from), toPoint(to));
            }
            g.text(box.Name, text);
            g.text(box.Description, text);
        }
        for (const StateNoteLayout &note : layout.Notes) g.line(note.Line, true, style.NoteBorder);
        for (const TransitionLayout &transition : layout.Transitions) g.line(transition.Points, false, style.Line);
        for (const StateBoxLayout &box : layout.States) {
            const QRectF r = toQt(box.Bounds);
            switch (box.Kind) {
                case StateKind::Composite:
                    break;
                case StateKind::Start:
                    painter.setPen(Qt::NoPen);
                    painter.setBrush(style.Line);
                    painter.drawEllipse(r);
                    break;
                case StateKind::End:
                    painter.setPen(pen(style.Line, 1.6));
                    painter.setBrush(style.Background);
                    painter.drawEllipse(r.adjusted(0.8, 0.8, -0.8, -0.8));
                    painter.setPen(Qt::NoPen);
                    painter.setBrush(style.Line);
                    painter.drawEllipse(r.adjusted(4.5, 4.5, -4.5, -4.5));
                    break;
                case StateKind::Choice: {
                    const auto colour = g.colours(box.Style, box.Bounds);
                    painter.setPen(pen(colour.Stroke, 1.4));
                    painter.setBrush(colour.Fill);
                    painter.drawPolygon(QPolygonF({{r.center().x(), r.top()}, {r.right(), r.center().y()},
                                                   {r.center().x(), r.bottom()}, {r.left(), r.center().y()}}));
                    break;
                }
                case StateKind::Fork:
                case StateKind::Join:
                    painter.setPen(Qt::NoPen);
                    painter.setBrush(cssColor(box.Style.Fill).value_or(style.Line));
                    painter.drawRoundedRect(r, 2, 2);
                    break;
                case StateKind::Simple: {
                    const auto colour = g.colours(box.Style, box.Bounds);
                    g.boxShape(box.Style, colour, box.Bounds, CornerRadius);
                    if (box.Separator > 0) {
                        painter.setPen(pen(colour.Stroke, 1));
                        painter.drawLine(QPointF(r.left(), box.Separator), QPointF(r.right(), box.Separator));
                    }
                    painter.save();
                    if (box.Style.Italic) {
                        QFont italic = style.Font;
                        italic.setItalic(true);
                        Painting::drawText(painter, italic, box.Name, colour.Text);
                        Painting::drawText(painter, italic, box.Description, colour.Text);
                    } else {
                        g.text(box.Name, colour.Text);
                        g.text(box.Description, colour.Text);
                    }
                    painter.restore();
                    break;
                }
            }
        }
        for (const StateNoteLayout &note : layout.Notes) g.note(note.Bounds, note.Text);
        for (const TransitionLayout &transition : layout.Transitions) {
            if (transition.Points.size() >= 2) {
                const QPointF tip = toPoint(transition.Points.back());
                const QPointF d = directionAt(transition.Points, true);
                const QPointF n(-d.y(), d.x());
                painter.setPen(pen(style.Line, 1));
                painter.setBrush(style.Line);
                painter.drawPolygon(QPolygonF({tip, tip - d * 9 + n * 4.5, tip - d * 9 - n * 4.5}));
            }
            g.labelWithBackground(transition.Label, style.MessageText);
        }
    }
}
