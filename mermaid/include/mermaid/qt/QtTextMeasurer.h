/**
 * Text sizes with the fonts of Qt.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_QTTEXTMEASURER_H
#define STRUCTURASYSTEMS_MERMAID_QTTEXTMEASURER_H

#include "mermaid/TextMeasurer.h"

#include <QFont>

namespace StructuraSystems::Mermaid {
    /** The font of a role, derived from the base font. */
    QFont fontForRole(const QFont &base, TextRole role);

    /** Needs a QGuiApplication. */
    class QtTextMeasurer : public TextMeasurer {
    public:
        explicit QtTextMeasurer(QFont base) : base(std::move(base)) {}

        TextSize measure(std::string_view line, TextRole role) const override;

    private:
        QFont base;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_QTTEXTMEASURER_H
