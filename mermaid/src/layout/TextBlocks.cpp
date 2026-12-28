#include "TextBlocks.h"

#include <algorithm>
#include <cmath>

namespace StructuraSystems::Mermaid {
    namespace {
        std::size_t characterLength(const std::string &text, std::size_t position) {
            std::size_t end = position + 1;
            while (end < text.size() && (static_cast<unsigned char>(text[end]) & 0xC0) == 0x80) {
                ++end;
            }
            return end - position;
        }
    }

    TextSize TextBlocks::size(std::string_view line, TextRole role) const {
        TextSize result = measurer.measure(line, role);
        const auto sane = [](double value) {
            return std::isfinite(value) && value > 0 ? std::min(value, 1e9) : 0.0;
        };
        result.Width = sane(result.Width);
        result.Height = sane(result.Height);
        return result;
    }

    void TextBlocks::wrapLine(const std::string &line, TextRole role, std::vector<std::string> &lines) const {
        const double limit = std::max(wrapWidth, 1.0);
        const double space = size(" ", role).Width;
        std::string current;
        double width = 0;
        const auto flush = [&]() {
            if (!current.empty()) {
                lines.push_back(current);
                current.clear();
                width = 0;
            }
        };
        for (std::size_t start = 0; start < line.size();) {
            std::size_t end = line.find(' ', start);
            if (end == std::string::npos) end = line.size();
            const std::string word = line.substr(start, end - start);
            start = end + 1;
            if (word.empty()) continue;
            const double wordWidth = size(word, role).Width;
            if (!current.empty() && width + space + wordWidth > limit) {
                flush();
            }
            if (wordWidth <= limit) {
                width += (current.empty() ? 0 : space) + wordWidth;
                current += (current.empty() ? "" : " ") + word;
                continue;
            }
            // A word longer than the line is cut between characters.
            for (std::size_t i = 0; i < word.size();) {
                const std::size_t length = characterLength(word, i);
                const std::string character = word.substr(i, length);
                const double characterWidth = size(character, role).Width;
                if (width + characterWidth > limit) flush();
                current += character;
                width += characterWidth;
                i += length;
            }
        }
        flush();
    }

    TextBlock TextBlocks::block(const std::string &value, TextRole role, bool wrap) const {
        TextBlock block;
        block.Role = role;
        block.LineHeight = size("Ag", role).Height;
        if (value.empty()) {
            return block;
        }
        for (std::size_t start = 0; start <= value.size();) {
            std::size_t end = value.find('\n', start);
            if (end == std::string::npos) end = value.size();
            const std::string line = value.substr(start, end - start);
            if (wrap) {
                wrapLine(line, role, block.Lines);
            } else {
                block.Lines.push_back(line);
            }
            start = end + 1;
        }
        for (const std::string &line : block.Lines) {
            block.Bounds.Width = std::max(block.Bounds.Width, size(line, role).Width);
        }
        block.Bounds.Height = static_cast<double>(block.Lines.size()) * block.LineHeight;
        return block;
    }
}
