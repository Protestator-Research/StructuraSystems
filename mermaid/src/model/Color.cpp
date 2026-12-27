#include "mermaid/Color.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace StructuraSystems::Mermaid {
    namespace {
        struct NamedColor {
            std::string_view Name;
            std::uint32_t Value;
        };

        /** The named colours of CSS, sorted by name. */
        constexpr NamedColor NamedColors[] = {
            {"aliceblue", 0xf0f8ff}, {"antiquewhite", 0xfaebd7}, {"aqua", 0x00ffff}, {"aquamarine", 0x7fffd4},
            {"azure", 0xf0ffff}, {"beige", 0xf5f5dc}, {"bisque", 0xffe4c4}, {"black", 0x000000},
            {"blanchedalmond", 0xffebcd}, {"blue", 0x0000ff}, {"blueviolet", 0x8a2be2}, {"brown", 0xa52a2a},
            {"burlywood", 0xdeb887}, {"cadetblue", 0x5f9ea0}, {"chartreuse", 0x7fff00}, {"chocolate", 0xd2691e},
            {"coral", 0xff7f50}, {"cornflowerblue", 0x6495ed}, {"cornsilk", 0xfff8dc}, {"crimson", 0xdc143c},
            {"cyan", 0x00ffff}, {"darkblue", 0x00008b}, {"darkcyan", 0x008b8b}, {"darkgoldenrod", 0xb8860b},
            {"darkgray", 0xa9a9a9}, {"darkgreen", 0x006400}, {"darkgrey", 0xa9a9a9}, {"darkkhaki", 0xbdb76b},
            {"darkmagenta", 0x8b008b}, {"darkolivegreen", 0x556b2f}, {"darkorange", 0xff8c00},
            {"darkorchid", 0x9932cc}, {"darkred", 0x8b0000}, {"darksalmon", 0xe9967a}, {"darkseagreen", 0x8fbc8f},
            {"darkslateblue", 0x483d8b}, {"darkslategray", 0x2f4f4f}, {"darkslategrey", 0x2f4f4f},
            {"darkturquoise", 0x00ced1}, {"darkviolet", 0x9400d3}, {"deeppink", 0xff1493}, {"deepskyblue", 0x00bfff},
            {"dimgray", 0x696969}, {"dimgrey", 0x696969}, {"dodgerblue", 0x1e90ff}, {"firebrick", 0xb22222},
            {"floralwhite", 0xfffaf0}, {"forestgreen", 0x228b22}, {"fuchsia", 0xff00ff}, {"gainsboro", 0xdcdcdc},
            {"ghostwhite", 0xf8f8ff}, {"gold", 0xffd700}, {"goldenrod", 0xdaa520}, {"gray", 0x808080},
            {"green", 0x008000}, {"greenyellow", 0xadff2f}, {"grey", 0x808080}, {"honeydew", 0xf0fff0},
            {"hotpink", 0xff69b4}, {"indianred", 0xcd5c5c}, {"indigo", 0x4b0082}, {"ivory", 0xfffff0},
            {"khaki", 0xf0e68c}, {"lavender", 0xe6e6fa}, {"lavenderblush", 0xfff0f5}, {"lawngreen", 0x7cfc00},
            {"lemonchiffon", 0xfffacd}, {"lightblue", 0xadd8e6}, {"lightcoral", 0xf08080}, {"lightcyan", 0xe0ffff},
            {"lightgoldenrodyellow", 0xfafad2}, {"lightgray", 0xd3d3d3}, {"lightgreen", 0x90ee90},
            {"lightgrey", 0xd3d3d3}, {"lightpink", 0xffb6c1}, {"lightsalmon", 0xffa07a}, {"lightseagreen", 0x20b2aa},
            {"lightskyblue", 0x87cefa}, {"lightslategray", 0x778899}, {"lightslategrey", 0x778899},
            {"lightsteelblue", 0xb0c4de}, {"lightyellow", 0xffffe0}, {"lime", 0x00ff00}, {"limegreen", 0x32cd32},
            {"linen", 0xfaf0e6}, {"magenta", 0xff00ff}, {"maroon", 0x800000}, {"mediumaquamarine", 0x66cdaa},
            {"mediumblue", 0x0000cd}, {"mediumorchid", 0xba55d3}, {"mediumpurple", 0x9370db},
            {"mediumseagreen", 0x3cb371}, {"mediumslateblue", 0x7b68ee}, {"mediumspringgreen", 0x00fa9a},
            {"mediumturquoise", 0x48d1cc}, {"mediumvioletred", 0xc71585}, {"midnightblue", 0x191970},
            {"mintcream", 0xf5fffa}, {"mistyrose", 0xffe4e1}, {"moccasin", 0xffe4b5}, {"navajowhite", 0xffdead},
            {"navy", 0x000080}, {"oldlace", 0xfdf5e6}, {"olive", 0x808000}, {"olivedrab", 0x6b8e23},
            {"orange", 0xffa500}, {"orangered", 0xff4500}, {"orchid", 0xda70d6}, {"palegoldenrod", 0xeee8aa},
            {"palegreen", 0x98fb98}, {"paleturquoise", 0xafeeee}, {"palevioletred", 0xdb7093},
            {"papayawhip", 0xffefd5}, {"peachpuff", 0xffdab9}, {"peru", 0xcd853f}, {"pink", 0xffc0cb},
            {"plum", 0xdda0dd}, {"powderblue", 0xb0e0e6}, {"purple", 0x800080}, {"rebeccapurple", 0x663399},
            {"red", 0xff0000}, {"rosybrown", 0xbc8f8f}, {"royalblue", 0x4169e1}, {"saddlebrown", 0x8b4513},
            {"salmon", 0xfa8072}, {"sandybrown", 0xf4a460}, {"seagreen", 0x2e8b57}, {"seashell", 0xfff5ee},
            {"sienna", 0xa0522d}, {"silver", 0xc0c0c0}, {"skyblue", 0x87ceeb}, {"slateblue", 0x6a5acd},
            {"slategray", 0x708090}, {"slategrey", 0x708090}, {"snow", 0xfffafa}, {"springgreen", 0x00ff7f},
            {"steelblue", 0x4682b4}, {"tan", 0xd2b48c}, {"teal", 0x008080}, {"thistle", 0xd8bfd8},
            {"tomato", 0xff6347}, {"turquoise", 0x40e0d0}, {"violet", 0xee82ee}, {"wheat", 0xf5deb3},
            {"white", 0xffffff}, {"whitesmoke", 0xf5f5f5}, {"yellow", 0xffff00}, {"yellowgreen", 0x9acd32}
        };

        constexpr std::size_t LongestText = 64;

        int hexValue(char c) {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            return -1;
        }

        std::optional<Rgba> parseHex(std::string_view digits) {
            const bool shortForm = digits.size() == 3 || digits.size() == 4;
            if (!shortForm && digits.size() != 6 && digits.size() != 8) {
                return std::nullopt;
            }
            std::uint8_t channels[4] = {0, 0, 0, 255};
            const std::size_t width = shortForm ? 1 : 2;
            for (std::size_t i = 0; i * width < digits.size(); ++i) {
                const int high = hexValue(digits[i * width]);
                const int low = shortForm ? high : hexValue(digits[i * width + 1]);
                if (high < 0 || low < 0) {
                    return std::nullopt;
                }
                channels[i] = static_cast<std::uint8_t>(high * 16 + low);
            }
            return Rgba{channels[0], channels[1], channels[2], channels[3]};
        }

        /** Reads a plain decimal number with an optional '%' at the position. Independent of the locale. */
        bool readNumber(std::string_view text, std::size_t &position, double &value, bool &percent) {
            std::size_t digits = 0;
            value = 0;
            double scale = 0;
            while (position < text.size()) {
                const char c = text[position];
                if (c >= '0' && c <= '9') {
                    if (scale > 0) {
                        value += (c - '0') * scale;
                        scale /= 10;
                    } else {
                        value = std::min(value * 10 + (c - '0'), 1e9);
                    }
                    ++digits;
                } else if (c == '.' && scale == 0) {
                    scale = 0.1;
                } else {
                    break;
                }
                ++position;
            }
            percent = position < text.size() && text[position] == '%';
            if (percent) {
                ++position;
            }
            return digits > 0;
        }

        std::optional<Rgba> parseFunction(std::string_view arguments) {
            double values[4] = {0, 0, 0, 1};
            bool percents[4] = {false, false, false, false};
            std::size_t count = 0;
            std::size_t position = 0;
            const auto skip = [&]() {
                while (position < arguments.size() && (arguments[position] == ' ' || arguments[position] == '\t'
                       || arguments[position] == ',' || arguments[position] == '/')) {
                    ++position;
                }
            };
            for (skip(); position < arguments.size(); skip()) {
                if (count == 4 || !readNumber(arguments, position, values[count], percents[count])) {
                    return std::nullopt;
                }
                ++count;
            }
            if (count < 3) {
                return std::nullopt;
            }
            const auto channel = [](double value) {
                return static_cast<std::uint8_t>(std::lround(std::clamp(value, 0.0, 255.0)));
            };
            Rgba color;
            color.Red = channel(percents[0] ? values[0] * 2.55 : values[0]);
            color.Green = channel(percents[1] ? values[1] * 2.55 : values[1]);
            color.Blue = channel(percents[2] ? values[2] * 2.55 : values[2]);
            if (count == 4) {
                color.Alpha = channel((percents[3] ? values[3] / 100 : values[3]) * 255);
            }
            return color;
        }
    }

    std::optional<Rgba> parseCssColor(std::string_view text) {
        while (!text.empty() && (text.front() == ' ' || text.front() == '\t')) text.remove_prefix(1);
        while (!text.empty() && (text.back() == ' ' || text.back() == '\t')) text.remove_suffix(1);
        if (text.empty() || text.size() > LongestText) {
            return std::nullopt;
        }
        std::string lower(text);
        for (char &c : lower) {
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        }
        const std::string_view value = lower;
        if (value.front() == '#') {
            return parseHex(value.substr(1));
        }
        if (value.back() == ')') {
            for (const std::string_view prefix : {std::string_view("rgb("), std::string_view("rgba(")}) {
                if (value.substr(0, prefix.size()) == prefix) {
                    return parseFunction(value.substr(prefix.size(), value.size() - prefix.size() - 1));
                }
            }
            return std::nullopt;
        }
        if (value == "transparent") {
            return Rgba{0, 0, 0, 0};
        }
        const auto found = std::lower_bound(std::begin(NamedColors), std::end(NamedColors), value,
                                            [](const NamedColor &color, std::string_view name) {
                                                return color.Name < name;
                                            });
        if (found == std::end(NamedColors) || found->Name != value) {
            return std::nullopt;
        }
        return Rgba{static_cast<std::uint8_t>(found->Value >> 16), static_cast<std::uint8_t>(found->Value >> 8),
                    static_cast<std::uint8_t>(found->Value), 255};
    }
}
