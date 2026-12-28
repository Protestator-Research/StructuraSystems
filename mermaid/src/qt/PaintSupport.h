/**
 * What the painters share: colours of the diagram text and how to keep texts readable.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_PAINTSUPPORT_H
#define STRUCTURASYSTEMS_MERMAID_PAINTSUPPORT_H

#include "mermaid/Layout.h"
#include "mermaid/qt/DiagramStyle.h"

#include <QColor>
#include <QPainter>
#include <QPen>

#include <optional>
#include <string>

namespace StructuraSystems::Mermaid::Painting {
    inline QRectF toQt(const Rect &rect) { return {rect.X, rect.Y, rect.Width, rect.Height}; }

    /** The colour of a CSS text; nothing for what the validation does not accept. */
    std::optional<QColor> cssColor(const std::string &css);

    double luminance(const QColor &color);

    /** The opaque colour seen when `over` lies on the opaque colour `under`. */
    QColor blend(const QColor &over, const QColor &under);

    /**
     * A colour of the diagram text as fill. It is made more transparent until the text colour of the theme can be
     * read on it (a light `box` in the dark theme becomes a tint).
     */
    QColor readableFill(QColor fill, const QColor &background, const QColor &text);

    QPen pen(const QColor &color, double width = 1.2, Qt::PenStyle line = Qt::SolidLine);

    /** The lines of a block, each centred. */
    void drawText(QPainter &painter, const QFont &font, const TextBlock &block, const QColor &color);
}

#endif //STRUCTURASYSTEMS_MERMAID_PAINTSUPPORT_H
