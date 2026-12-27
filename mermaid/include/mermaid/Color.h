/**
 * Validation of the colours a diagram text may contain.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_COLOR_H
#define STRUCTURASYSTEMS_MERMAID_COLOR_H

#include <cstdint>
#include <optional>
#include <string_view>

namespace StructuraSystems::Mermaid {
    /** A colour with 8 bit per channel. */
    struct Rgba {
        std::uint8_t Red = 0;
        std::uint8_t Green = 0;
        std::uint8_t Blue = 0;
        std::uint8_t Alpha = 255;
    };

    /**
     * Reads a CSS colour: a named colour (or `transparent`), #rgb, #rgba, #rrggbb, #rrggbbaa, rgb() or rgba().
     * @return nothing for everything else.
     */
    std::optional<Rgba> parseCssColor(std::string_view text);
}

#endif //STRUCTURASYSTEMS_MERMAID_COLOR_H
