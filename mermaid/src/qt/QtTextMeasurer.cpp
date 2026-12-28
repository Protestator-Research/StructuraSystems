#include "mermaid/qt/QtTextMeasurer.h"

#include <QFontMetricsF>
#include <QString>

namespace StructuraSystems::Mermaid {
    QFont fontForRole(const QFont &base, TextRole role) {
        QFont font(base);
        const double points = base.pointSizeF();
        const auto scale = [&](double factor) {
            if (points > 0) {
                font.setPointSizeF(points * factor);
            } else if (base.pixelSize() > 0) {
                font.setPixelSize(qMax(1, qRound(base.pixelSize() * factor)));
            }
        };
        if (role == TextRole::Title) {
            scale(1.3);
            font.setBold(true);
        } else if (role == TextRole::Heading) {
            font.setBold(true);
        } else if (role == TextRole::Emphasis) {
            font.setItalic(true);
        } else if (role == TextRole::Number) {
            scale(0.8);
            font.setBold(true);
        }
        return font;
    }

    TextSize QtTextMeasurer::measure(std::string_view line, TextRole role) const {
        const QFontMetricsF metrics(fontForRole(base, role));
        const QString text = QString::fromUtf8(line.data(), static_cast<qsizetype>(line.size()));
        return {metrics.horizontalAdvance(text), metrics.lineSpacing()};
    }
}
