/**
 * Measuring and line breaking of the texts of all layouts.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_TEXTBLOCKS_H
#define STRUCTURASYSTEMS_MERMAID_TEXTBLOCKS_H

#include "mermaid/Layout.h"

#include <string>

namespace StructuraSystems::Mermaid {
    class TextBlocks {
    public:
        TextBlocks(const TextMeasurer &measurer, double wrapWidth) : measurer(measurer), wrapWidth(wrapWidth) {}

        /** Size of one line, never negative or not a number. */
        TextSize size(std::string_view line, TextRole role) const;

        /**
         * Lines and size of a text; its position is (0, 0). Empty text has no lines and no size.
         * @param wrap break lines that are wider than the wrap width.
         */
        TextBlock block(const std::string &value, TextRole role, bool wrap = false) const;

        static void move(TextBlock &block, double x, double y) {
            block.Bounds.X = x;
            block.Bounds.Y = y;
        }

    private:
        /** Greedy line breaking of one line. */
        void wrapLine(const std::string &line, TextRole role, std::vector<std::string> &lines) const;

        const TextMeasurer &measurer;
        double wrapWidth;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_TEXTBLOCKS_H
