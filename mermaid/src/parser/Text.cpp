#include "Text.h"

#include "Preprocessor.h"

namespace StructuraSystems::Mermaid::Text {
    namespace {
        struct Entity {
            std::string_view Name;
            char32_t Value;
        };

        constexpr Entity Entities[] = {
            {"amp", U'&'}, {"apos", U'\''}, {"gt", U'>'}, {"lt", U'<'}, {"quot", U'"'}, {"nbsp", 0xA0},
            {"colon", U':'}, {"semi", U';'}, {"comma", U','}, {"num", U'#'}, {"lpar", U'('}, {"rpar", U')'},
            {"lbrace", U'{'}, {"rbrace", U'}'}, {"lsqb", U'['}, {"rsqb", U']'}, {"plus", U'+'}, {"equals", U'='},
            {"percnt", U'%'}, {"excl", U'!'}, {"quest", U'?'}, {"ast", U'*'}, {"commat", U'@'}, {"dollar", U'$'},
            {"copy", 0xA9}, {"reg", 0xAE}, {"deg", 0xB0}, {"plusmn", 0xB1}, {"micro", 0xB5}, {"middot", 0xB7},
            {"times", 0xD7}, {"divide", 0xF7}, {"euro", 0x20AC}, {"pound", 0xA3}, {"yen", 0xA5}, {"cent", 0xA2},
            {"sect", 0xA7}, {"para", 0xB6}, {"trade", 0x2122}, {"ndash", 0x2013}, {"mdash", 0x2014},
            {"hellip", 0x2026}, {"bull", 0x2022}, {"larr", 0x2190}, {"uarr", 0x2191}, {"rarr", 0x2192},
            {"darr", 0x2193}, {"harr", 0x2194}, {"rArr", 0x21D2}, {"lArr", 0x21D0}, {"infin", 0x221E},
            {"ne", 0x2260}, {"le", 0x2264}, {"ge", 0x2265}, {"sum", 0x2211}, {"radic", 0x221A}, {"alpha", 0x3B1},
            {"beta", 0x3B2}, {"gamma", 0x3B3}, {"delta", 0x3B4}, {"lambda", 0x3BB}, {"mu", 0x3BC}, {"pi", 0x3C0},
            {"hearts", 0x2665}, {"spades", 0x2660}, {"clubs", 0x2663}, {"diams", 0x2666}, {"check", 0x2713},
            {"cross", 0x2717}, {"star", 0x2606}, {"starf", 0x2605}
        };

        bool isBlank(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v'; }

        bool isWordCharacter(char c) {
            return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
        }

        /** @return the length of a `<br>`, `<br/>` or `<br />` at the position, 0 if there is none. */
        std::size_t lineBreakAt(std::string_view text, std::size_t position) {
            if (position + 3 >= text.size() || text[position] != '<' || (text[position + 1] | 0x20) != 'b'
                || (text[position + 2] | 0x20) != 'r') {
                return 0;
            }
            std::size_t i = position + 3;
            while (i < text.size() && isBlank(text[i])) ++i;
            if (i < text.size() && text[i] == '/') ++i;
            return i < text.size() && text[i] == '>' ? i + 1 - position : 0;
        }

        /** Decodes the entity name between '#' and ';'. @return false if it is unknown. */
        bool entityValue(std::string_view name, char32_t &value) {
            if (name.find_first_not_of("0123456789") == std::string_view::npos) {
                value = 0;
                for (const char c : name) {
                    value = value * 10 + static_cast<char32_t>(c - '0');
                    if (value > 0x10FFFF) break;
                }
                if (value == 0 || value > 0x10FFFF || (value >= 0xD800 && value <= 0xDFFF)) {
                    value = 0xFFFD;
                }
                return true;
            }
            for (const Entity &entity : Entities) {
                if (entity.Name == name) {
                    value = entity.Value;
                    return true;
                }
            }
            return false;
        }
    }

    std::string_view trimmed(std::string_view text) {
        while (!text.empty() && isBlank(text.front())) text.remove_prefix(1);
        while (!text.empty() && isBlank(text.back())) text.remove_suffix(1);
        return text;
    }

    std::string lower(std::string_view text) {
        std::string result(text);
        for (char &c : result) {
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        }
        return result;
    }

    std::string_view takeWrapPrefix(std::string_view text, bool &wrap) {
        std::string_view rest = trimmed(text);
        const std::string start = lower(rest.substr(0, 8));
        std::size_t offset = !start.empty() && start[0] == ':' ? 1 : 0;
        if (start.compare(offset, 5, "wrap:") == 0) {
            wrap = true;
            return trimmed(rest.substr(offset + 5));
        }
        if (start.compare(offset, 7, "nowrap:") == 0) {
            wrap = false;
            return trimmed(rest.substr(offset + 7));
        }
        return rest;
    }

    std::string decode(std::string_view text) {
        text = trimmed(text);
        std::string result;
        result.reserve(text.size());
        for (std::size_t i = 0; i < text.size();) {
            if (text[i] == '<') {
                const std::size_t length = lineBreakAt(text, i);
                if (length > 0) {
                    result += '\n';
                    i += length;
                    continue;
                }
            } else if (text[i] == '#') {
                std::size_t end = i + 1;
                while (end < text.size() && isWordCharacter(text[end])) ++end;
                char32_t value = 0;
                if (end > i + 1 && end < text.size() && text[end] == ';'
                    && entityValue(text.substr(i + 1, end - i - 1), value)) {
                    result += toUtf8(std::u32string_view(&value, 1));
                    i = end + 1;
                    continue;
                }
            }
            result += text[i++];
        }
        return result;
    }

    bool readObject(std::string_view text, std::map<std::string, std::string> &entries) {
        text = trimmed(text);
        std::size_t i = 0;
        const auto skip = [&]() {
            while (i < text.size() && isBlank(text[i])) ++i;
        };
        const auto readString = [&](std::string &value) {
            if (i >= text.size() || text[i] != '"') return false;
            for (++i; i < text.size(); ++i) {
                if (text[i] == '"') {
                    ++i;
                    return true;
                }
                if (text[i] == '\\' && i + 1 < text.size()) ++i;
                value += text[i];
            }
            return false;
        };
        if (i >= text.size() || text[i] != '{') return false;
        ++i;
        skip();
        while (i < text.size() && text[i] != '}') {
            std::string key;
            std::string value;
            if (!readString(key)) return false;
            skip();
            if (i >= text.size() || text[i] != ':') return false;
            ++i;
            skip();
            if (i < text.size() && text[i] == '"') {
                if (!readString(value)) return false;
            } else {
                const std::size_t start = i;
                while (i < text.size() && text[i] != ',' && text[i] != '}') ++i;
                value = std::string(trimmed(text.substr(start, i - start)));
            }
            entries[key] = value;
            skip();
            if (i < text.size() && text[i] == ',') {
                ++i;
                skip();
            }
        }
        return i < text.size() && text[i] == '}';
    }
}
