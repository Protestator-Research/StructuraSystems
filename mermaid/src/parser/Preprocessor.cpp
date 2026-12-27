#include "Preprocessor.h"

#include <algorithm>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr int MaximumEncodingProblems = 20;

        void appendUtf8(std::string &out, char32_t c) {
            if (c < 0x80) {
                out += static_cast<char>(c);
            } else if (c < 0x800) {
                out += static_cast<char>(0xC0 | (c >> 6));
                out += static_cast<char>(0x80 | (c & 0x3F));
            } else if (c < 0x10000) {
                out += static_cast<char>(0xE0 | (c >> 12));
                out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (c & 0x3F));
            } else {
                out += static_cast<char>(0xF0 | (c >> 18));
                out += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
                out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (c & 0x3F));
            }
        }

        /** @return the length of the valid sequence at the position, 0 if there is none. */
        std::size_t decodeOne(std::string_view text, std::size_t position, char32_t &result) {
            const auto first = static_cast<unsigned char>(text[position]);
            std::size_t length = 0;
            char32_t value = 0;
            char32_t minimum = 0;
            if (first < 0x80) {
                result = first;
                return 1;
            }
            if ((first & 0xE0) == 0xC0) {
                length = 2;
                value = first & 0x1F;
                minimum = 0x80;
            } else if ((first & 0xF0) == 0xE0) {
                length = 3;
                value = first & 0x0F;
                minimum = 0x800;
            } else if ((first & 0xF8) == 0xF0) {
                length = 4;
                value = first & 0x07;
                minimum = 0x10000;
            } else {
                return 0;
            }
            if (position + length > text.size()) {
                return 0;
            }
            for (std::size_t i = 1; i < length; ++i) {
                const auto next = static_cast<unsigned char>(text[position + i]);
                if ((next & 0xC0) != 0x80) {
                    return 0;
                }
                value = (value << 6) | (next & 0x3F);
            }
            if (value < minimum || value > 0x10FFFF || (value >= 0xD800 && value <= 0xDFFF)) {
                return 0;
            }
            result = value;
            return length;
        }

        /** Decodes and unifies line breaks: CRLF becomes blank + LF, a single CR becomes LF. */
        std::u32string decode(std::string_view utf8, std::vector<Problem> &problems) {
            if (utf8.substr(0, 3) == "\xEF\xBB\xBF") {
                utf8.remove_prefix(3);
            }
            std::u32string result;
            result.reserve(utf8.size() + 1);
            int line = 1;
            int column = 0;
            int invalid = 0;
            for (std::size_t position = 0; position < utf8.size();) {
                char32_t c = 0;
                std::size_t length = decodeOne(utf8, position, c);
                if (length == 0) {
                    length = 1;
                    c = 0xFFFD;
                    if (++invalid <= MaximumEncodingProblems) {
                        problems.push_back({Severity::Warning, line, column, 1, "Invalid UTF-8 byte"});
                    }
                }
                position += length;
                if (c == U'\r') {
                    c = position < utf8.size() && utf8[position] == '\n' ? U' ' : U'\n';
                }
                result += c;
                if (c == U'\n') {
                    ++line;
                    column = 0;
                } else {
                    ++column;
                }
            }
            if (result.empty() || result.back() != U'\n') {
                result += U'\n';
            }
            return result;
        }

        bool isSpace(char32_t c) { return c == U' ' || c == U'\t' || c == U'\f' || c == U'\v' || c == 0xA0; }

        std::u32string_view trimmed(std::u32string_view text) {
            while (!text.empty() && isSpace(text.front())) text.remove_prefix(1);
            while (!text.empty() && isSpace(text.back())) text.remove_suffix(1);
            return text;
        }

        void blank(std::u32string &text, std::size_t from, std::size_t to) {
            for (std::size_t i = from; i < to && i < text.size(); ++i) {
                if (text[i] != U'\n') {
                    text[i] = U' ';
                }
            }
        }

        /** Blanks a YAML front matter at the start of the text and takes over its title. */
        void removeFrontMatter(PreprocessedText &result) {
            std::u32string &text = result.Text;
            std::size_t start = 0;
            while (start < text.size() && (isSpace(text[start]) || text[start] == U'\n')) {
                ++start;
            }
            std::size_t lineEnd = text.find(U'\n', start);
            if (lineEnd == std::u32string::npos
                || trimmed(std::u32string_view(text).substr(start, lineEnd - start)) != U"---") {
                return;
            }
            std::u32string title;
            for (std::size_t position = lineEnd + 1; position < text.size(); position = lineEnd + 1) {
                lineEnd = text.find(U'\n', position);
                const std::u32string_view line = std::u32string_view(text).substr(position, lineEnd - position);
                if (trimmed(line) == U"---") {
                    result.Title = toUtf8(title);
                    blank(text, start, lineEnd);
                    return;
                }
                if (line.substr(0, 6) == U"title:") {
                    std::u32string_view value = trimmed(line.substr(6));
                    if (value.size() >= 2 && (value.front() == U'"' || value.front() == U'\'')
                        && value.back() == value.front()) {
                        value = value.substr(1, value.size() - 2);
                    }
                    title = std::u32string(value);
                }
            }
            const auto lines = static_cast<int>(std::count(text.begin(), text.begin() + static_cast<long>(start), U'\n'));
            result.Problems.push_back({Severity::Error, lines + 1, 0, 3, "The front matter is not closed with ---"});
        }

        /** Blanks `%%{ ... }%%` directives (they may span lines) and `%%` comment lines. */
        void removeDirectivesAndComments(PreprocessedText &result) {
            std::u32string &text = result.Text;
            for (std::size_t position = text.find(U"%%{"); position != std::u32string::npos;
                 position = text.find(U"%%{", position)) {
                const std::size_t closing = text.find(U"}%%", position + 3);
                if (closing == std::u32string::npos) {
                    break;  // no later directive can be closed either, so the scan stays linear
                }
                if (trimmed(std::u32string_view(text).substr(position + 3, closing - position - 3)) == U"wrap") {
                    result.Wrap = true;
                }
                blank(text, position, closing + 3);
                position = closing + 3;
            }
            int line = 1;
            bool reported = false;
            for (std::size_t position = 0; position < text.size(); ++line) {
                const std::size_t lineEnd = text.find(U'\n', position);
                std::size_t first = position;
                while (first < lineEnd && isSpace(text[first])) {
                    ++first;
                }
                if (text.compare(first, 2, U"%%") == 0) {
                    if (!reported && text.compare(first, 3, U"%%{") == 0) {
                        reported = true;  // later ones are a consequence of the first
                        result.Problems.push_back({Severity::Error, line, static_cast<int>(first - position), 3,
                                                   "The directive is not closed with }%%"});
                    }
                    blank(text, first, lineEnd);
                }
                position = lineEnd + 1;
            }
        }
    }

    std::string toUtf8(std::u32string_view text) {
        std::string result;
        result.reserve(text.size());
        for (const char32_t c : text) {
            appendUtf8(result, c);
        }
        return result;
    }

    PreprocessedText preprocess(std::string_view utf8) {
        PreprocessedText result;
        result.Text = decode(utf8, result.Problems);
        removeFrontMatter(result);
        removeDirectivesAndComments(result);
        return result;
    }
}
