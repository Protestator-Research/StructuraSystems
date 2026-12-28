#include "DiagramLayoutSupport.h"

#include "TextBlocks.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace StructuraSystems::Mermaid {
    namespace {
        std::string_view trimmedView(std::string_view text) {
            while (!text.empty() && (text.front() == ' ' || text.front() == '\t')) text.remove_prefix(1);
            while (!text.empty() && (text.back() == ' ' || text.back() == '\t')) text.remove_suffix(1);
            return text;
        }

        void applyDeclaration(BoxStyle &style, std::string_view declaration) {
            const std::size_t colon = declaration.find(':');
            if (colon == std::string_view::npos) return;
            std::string name(trimmedView(declaration.substr(0, colon)));
            for (char &c : name) {
                if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
            }
            std::string value(trimmedView(declaration.substr(colon + 1)));
            // `\,` is a comma that does not end the declaration.
            for (std::size_t at = value.find("\\,"); at != std::string::npos; at = value.find("\\,", at + 1)) {
                value.erase(at, 1);
            }
            const std::size_t important = value.find("!important");
            if (important != std::string::npos) value = std::string(trimmedView(std::string_view(value).substr(0, important)));
            if (name == "fill") {
                style.Fill = value;
            } else if (name == "stroke") {
                style.Stroke = value;
            } else if (name == "color") {
                style.Text = value;
            } else if (name == "stroke-width") {
                const double width = std::strtod(value.c_str(), nullptr);
                if (std::isfinite(width) && width > 0) style.StrokeWidth = std::min(width, 12.0);
            } else if (name == "stroke-dasharray") {
                style.Dashed = !value.empty() && value != "0" && value != "none";
            } else if (name == "font-weight") {
                style.Bold = value == "bold" || value == "bolder" || std::atoi(value.c_str()) >= 600;
            } else if (name == "font-style") {
                style.Italic = value == "italic" || value == "oblique";
            }
        }
    }

    void applyStyle(BoxStyle &style, const std::string &declarations) {
        std::size_t start = 0;
        int depth = 0;
        for (std::size_t i = 0; i <= declarations.size(); ++i) {
            const char c = i < declarations.size() ? declarations[i] : ';';
            if (c == '(') {
                ++depth;
            } else if (c == ')') {
                --depth;
            } else if (c == ';' || (c == ',' && depth <= 0 && (i == 0 || declarations[i - 1] != '\\'))) {
                applyDeclaration(style, std::string_view(declarations).substr(start, i - start));
                start = i + 1;
                depth = 0;
            }
        }
    }

    BoxStyle styleFor(const std::map<std::string, std::string> &definitions, const std::vector<std::string> &classes,
                      const std::vector<std::string> &styles) {
        BoxStyle style;
        const auto apply = [&](const std::string &name) {
            const auto found = definitions.find(name);
            if (found != definitions.end()) applyStyle(style, found->second);
        };
        apply("default");
        for (const std::string &name : classes) {
            if (name != "default") apply(name);
        }
        for (const std::string &declarations : styles) applyStyle(style, declarations);
        return style;
    }

    void centre(TextBlock &block, const Rect &bounds) {
        if (block.Lines.empty()) return;
        TextBlocks::move(block, bounds.centerX() - block.Bounds.Width / 2, bounds.centerY() - block.Bounds.Height / 2);
    }

    TitlePlace placeTitle(TextBlock &title, double contentWidth, double contentHeight, double margin) {
        TitlePlace place;
        place.Width = contentWidth;
        place.Height = contentHeight;
        if (title.Lines.empty()) return place;
        place.Width = std::max(contentWidth, title.Bounds.Width + 2 * margin);
        place.Left = (place.Width - contentWidth) / 2;
        place.Top = title.Bounds.Height + margin;
        place.Height = contentHeight + place.Top;
        TextBlocks::move(title, (place.Width - title.Bounds.Width) / 2, margin);
        return place;
    }
}
