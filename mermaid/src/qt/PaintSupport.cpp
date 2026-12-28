#include "PaintSupport.h"

#include "mermaid/Color.h"
#include "mermaid/qt/QtTextMeasurer.h"

#include <cmath>

namespace StructuraSystems::Mermaid::Painting {
    std::optional<QColor> cssColor(const std::string &css) {
        const auto color = parseCssColor(css);
        if (!color) return std::nullopt;
        return QColor(color->Red, color->Green, color->Blue, color->Alpha);
    }

    double luminance(const QColor &color) {
        return 0.299 * color.redF() + 0.587 * color.greenF() + 0.114 * color.blueF();
    }

    QColor blend(const QColor &over, const QColor &under) {
        const double alpha = over.alphaF();
        const auto mix = [&](double a, double b) { return static_cast<float>(a * alpha + b * (1 - alpha)); };
        return QColor::fromRgbF(mix(over.redF(), under.redF()), mix(over.greenF(), under.greenF()),
                                mix(over.blueF(), under.blueF()));
    }

    QColor readableFill(QColor fill, const QColor &background, const QColor &text) {
        for (int i = 0; i < 12 && std::abs(luminance(blend(fill, background)) - luminance(text)) < 0.65; ++i) {
            fill.setAlphaF(fill.alphaF() * 0.75F);
        }
        return fill;
    }

    QPen pen(const QColor &color, double width, Qt::PenStyle line) {
        QPen result(color, width, line);
        result.setCapStyle(Qt::FlatCap);
        result.setJoinStyle(Qt::MiterJoin);
        if (line == Qt::DashLine) result.setDashPattern({5, 3});
        return result;
    }

    void drawText(QPainter &painter, const QFont &font, const TextBlock &block, const QColor &color) {
        if (block.Lines.empty()) return;
        painter.setFont(fontForRole(font, block.Role));
        painter.setPen(color);
        double y = block.Bounds.Y;
        for (const std::string &line : block.Lines) {
            painter.drawText(QRectF(block.Bounds.X - 2, y, block.Bounds.Width + 4, block.LineHeight),
                             Qt::AlignCenter | Qt::TextDontClip | Qt::TextSingleLine, QString::fromStdString(line));
            y += block.LineHeight;
        }
    }
}
