/**
 * Builds the model of a flowchart from its statements. The work is linear in the size of the text, except that a
 * link between two groups of nodes (`A & B --> C & D`) makes every pair, up to the limit of links.
 */

#include "StatementReader.h"
#include "Text.h"

#include "MermaidFlowchartLexer.h"
#include "MermaidFlowchartParser.h"

#include <set>
#include <unordered_map>

namespace StructuraSystems::Mermaid {
    namespace {
        using P = MermaidFlowchartParser;
        using L = MermaidFlowchartLexer;

        constexpr const char *MissingHeader = "A flowchart starts with 'flowchart' or 'graph'";

        const std::pair<const char *, FlowShape> ShapeNames[] = {
            {"rect", FlowShape::Rectangle}, {"proc", FlowShape::Rectangle}, {"process", FlowShape::Rectangle},
            {"rectangle", FlowShape::Rectangle}, {"rounded", FlowShape::Rounded}, {"event", FlowShape::Rounded},
            {"stadium", FlowShape::Stadium}, {"pill", FlowShape::Stadium}, {"terminal", FlowShape::Stadium},
            {"fr-rect", FlowShape::Subroutine}, {"framed-rectangle", FlowShape::Subroutine},
            {"subproc", FlowShape::Subroutine}, {"subprocess", FlowShape::Subroutine},
            {"subroutine", FlowShape::Subroutine}, {"cyl", FlowShape::Cylinder}, {"cylinder", FlowShape::Cylinder},
            {"database", FlowShape::Cylinder}, {"db", FlowShape::Cylinder}, {"circle", FlowShape::Circle},
            {"circ", FlowShape::Circle}, {"dbl-circ", FlowShape::DoubleCircle},
            {"double-circle", FlowShape::DoubleCircle}, {"odd", FlowShape::Odd}, {"diam", FlowShape::Diamond},
            {"diamond", FlowShape::Diamond}, {"decision", FlowShape::Diamond}, {"question", FlowShape::Diamond},
            {"hex", FlowShape::Hexagon}, {"hexagon", FlowShape::Hexagon}, {"prepare", FlowShape::Hexagon},
            {"lean-r", FlowShape::LeanRight}, {"lean-right", FlowShape::LeanRight}, {"in-out", FlowShape::LeanRight},
            {"lean-l", FlowShape::LeanLeft}, {"lean-left", FlowShape::LeanLeft}, {"out-in", FlowShape::LeanLeft},
            {"trap-b", FlowShape::Trapezoid}, {"trapezoid", FlowShape::Trapezoid},
            {"trapezoid-bottom", FlowShape::Trapezoid}, {"priority", FlowShape::Trapezoid},
            {"trap-t", FlowShape::InvertedTrapezoid}, {"inv-trapezoid", FlowShape::InvertedTrapezoid},
            {"trapezoid-top", FlowShape::InvertedTrapezoid}, {"manual", FlowShape::InvertedTrapezoid},
            {"ellipse", FlowShape::Ellipse}, {"text", FlowShape::Text},
            {"notch-rect", FlowShape::NotchedRectangle}, {"notched-rectangle", FlowShape::NotchedRectangle},
            {"card", FlowShape::NotchedRectangle}, {"lin-rect", FlowShape::LinedRectangle},
            {"lin-proc", FlowShape::LinedRectangle}, {"lined-process", FlowShape::LinedRectangle},
            {"lined-rectangle", FlowShape::LinedRectangle}, {"shaded-process", FlowShape::LinedRectangle},
            {"sm-circ", FlowShape::SmallCircle}, {"small-circle", FlowShape::SmallCircle},
            {"start", FlowShape::SmallCircle}, {"fr-circ", FlowShape::FramedCircle},
            {"framed-circle", FlowShape::FramedCircle}, {"stop", FlowShape::FramedCircle}, {"fork", FlowShape::Fork},
            {"join", FlowShape::Fork}, {"hourglass", FlowShape::Hourglass}, {"collate", FlowShape::Hourglass},
            {"brace", FlowShape::BraceLeft}, {"brace-l", FlowShape::BraceLeft}, {"comment", FlowShape::BraceLeft},
            {"brace-r", FlowShape::BraceRight}, {"braces", FlowShape::Braces}, {"bolt", FlowShape::Bolt},
            {"com-link", FlowShape::Bolt}, {"lightning-bolt", FlowShape::Bolt}, {"doc", FlowShape::Document},
            {"document", FlowShape::Document}, {"delay", FlowShape::Delay},
            {"half-rounded-rectangle", FlowShape::Delay}, {"h-cyl", FlowShape::HorizontalCylinder},
            {"das", FlowShape::HorizontalCylinder}, {"horizontal-cylinder", FlowShape::HorizontalCylinder},
            {"lin-cyl", FlowShape::LinedCylinder}, {"disk", FlowShape::LinedCylinder},
            {"lined-cylinder", FlowShape::LinedCylinder}, {"curv-trap", FlowShape::CurvedTrapezoid},
            {"curved-trapezoid", FlowShape::CurvedTrapezoid}, {"display", FlowShape::CurvedTrapezoid},
            {"div-rect", FlowShape::DividedRectangle}, {"div-proc", FlowShape::DividedRectangle},
            {"divided-process", FlowShape::DividedRectangle}, {"divided-rectangle", FlowShape::DividedRectangle},
            {"tri", FlowShape::Triangle}, {"triangle", FlowShape::Triangle}, {"extract", FlowShape::Triangle},
            {"win-pane", FlowShape::WindowPane}, {"window-pane", FlowShape::WindowPane},
            {"internal-storage", FlowShape::WindowPane}, {"f-circ", FlowShape::FilledCircle},
            {"filled-circle", FlowShape::FilledCircle}, {"junction", FlowShape::FilledCircle},
            {"lin-doc", FlowShape::LinedDocument}, {"lined-document", FlowShape::LinedDocument},
            {"notch-pent", FlowShape::NotchedPentagon}, {"notched-pentagon", FlowShape::NotchedPentagon},
            {"loop-limit", FlowShape::NotchedPentagon}, {"flip-tri", FlowShape::FlippedTriangle},
            {"flipped-triangle", FlowShape::FlippedTriangle}, {"manual-file", FlowShape::FlippedTriangle},
            {"sl-rect", FlowShape::SlopedRectangle}, {"sloped-rectangle", FlowShape::SlopedRectangle},
            {"manual-input", FlowShape::SlopedRectangle}, {"docs", FlowShape::StackedDocument},
            {"documents", FlowShape::StackedDocument}, {"st-doc", FlowShape::StackedDocument},
            {"stacked-document", FlowShape::StackedDocument}, {"st-rect", FlowShape::StackedRectangle},
            {"procs", FlowShape::StackedRectangle}, {"processes", FlowShape::StackedRectangle},
            {"stacked-rectangle", FlowShape::StackedRectangle}, {"flag", FlowShape::Flag},
            {"paper-tape", FlowShape::Flag}, {"bow-rect", FlowShape::BowRectangle},
            {"bow-tie-rectangle", FlowShape::BowRectangle}, {"stored-data", FlowShape::BowRectangle},
            {"cross-circ", FlowShape::CrossedCircle}, {"crossed-circle", FlowShape::CrossedCircle},
            {"summary", FlowShape::CrossedCircle}, {"tag-doc", FlowShape::TaggedDocument},
            {"tagged-document", FlowShape::TaggedDocument}, {"tag-rect", FlowShape::TaggedRectangle},
            {"tag-proc", FlowShape::TaggedRectangle}, {"tagged-process", FlowShape::TaggedRectangle},
            {"tagged-rectangle", FlowShape::TaggedRectangle}, {"cloud", FlowShape::Cloud},
            {"datastore", FlowShape::Datastore}, {"data-store", FlowShape::Datastore}
        };

        /** The text as written in the source, from the first to the last token of the context. */
        std::string sourceOf(const antlr4::ParserRuleContext *context) {
            antlr4::Token *start = context->getStart();
            antlr4::Token *stop = context->getStop();
            if (start == nullptr || stop == nullptr || stop->getStopIndex() + 1 <= start->getStartIndex()) return {};
            return start->getInputStream()->getText(
                    antlr4::misc::Interval(start->getStartIndex(), stop->getStopIndex()));
        }

        /** `**bold**` and `*italic*` of a markdown text without their marks. */
        std::string withoutEmphasis(std::string_view text) {
            std::string result;
            result.reserve(text.size());
            const auto word = [](char c) {
                return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
                       || static_cast<unsigned char>(c) >= 0x80;
            };
            for (std::size_t i = 0; i < text.size(); ++i) {
                const char c = text[i];
                if (c == '*') continue;
                // '_' inside a word, as in update_variable, is part of it.
                if (c == '_' && !(i > 0 && word(text[i - 1]) && i + 1 < text.size() && word(text[i + 1]))) continue;
                result += c;
            }
            return result;
        }

        /** Without the `fa:fa-name` of icons, which are not drawn. */
        std::string withoutIcons(std::string_view text) {
            std::string result;
            result.reserve(text.size());
            for (std::size_t i = 0; i < text.size(); ++i) {
                if (text[i] == 'f' && i + 1 < text.size() && text[i + 1] == 'a') {
                    std::size_t end = i + 2;
                    if (end < text.size() && std::string_view("bklrsd").find(text[end]) != std::string_view::npos) ++end;
                    if (text.substr(end, 4) == ":fa-") {
                        end += 4;
                        while (end < text.size() && ((text[end] >= 'a' && text[end] <= 'z')
                                                     || (text[end] >= '0' && text[end] <= '9') || text[end] == '-')) {
                            ++end;
                        }
                        while (end < text.size() && text[end] == ' ') ++end;
                        i = end - 1;
                        continue;
                    }
                }
                result += text[i];
            }
            // A label of nothing but an icon keeps its name, so that the node is not empty.
            return std::string(Text::trimmed(Text::trimmed(result).empty() ? text : std::string_view(result)));
        }

        /** A label as written: quotes, markdown, line breaks and entities resolved. */
        std::string labelOf(std::string_view text) {
            text = Text::trimmed(text);
            if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
                text = text.substr(1, text.size() - 2);
            }
            std::string plain;
            if (text.size() >= 2 && text.front() == '`' && text.back() == '`') {
                plain = withoutEmphasis(text.substr(1, text.size() - 2));
                text = plain;
            }
            // Lines of a label in the source lose their indentation.
            std::string lines;
            std::size_t start = 0;
            while (start <= text.size()) {
                std::size_t end = text.find('\n', start);
                if (end == std::string_view::npos) end = text.size();
                if (start > 0) lines += '\n';
                lines += Text::trimmed(text.substr(start, end - start));
                start = end + 1;
            }
            std::string result = Text::decode(withoutIcons(lines));
            for (std::size_t p = result.find("\\n"); p != std::string::npos; p = result.find("\\n", p)) {
                result.replace(p, 2, "\n");
            }
            return result;
        }

        std::vector<std::string> splitList(std::string_view list) {
            std::vector<std::string> names;
            while (true) {
                const std::size_t comma = list.find(',');
                const std::string_view name = Text::trimmed(list.substr(0, comma));
                if (!name.empty()) names.emplace_back(name);
                if (comma == std::string_view::npos) break;
                list.remove_prefix(comma + 1);
            }
            return names;
        }

        std::string withoutSemicolon(std::string_view text) {
            text = Text::trimmed(text);
            while (!text.empty() && (text.back() == ';' || text.back() == ',')) text.remove_suffix(1);
            return std::string(text);
        }

        std::string unquote(std::string_view value) {
            value = Text::trimmed(value);
            if (value.size() >= 2 && (value.front() == '"' || value.front() == '\'') && value.back() == value.front()) {
                value = value.substr(1, value.size() - 2);
            }
            return std::string(value);
        }

        /** The `key: value` entries of `@{ ... }`, separated by ',' or line breaks. */
        std::map<std::string, std::string> entriesOf(std::string_view data) {
            std::map<std::string, std::string> entries;
            std::vector<std::string_view> parts;
            std::size_t start = 0;
            char quote = 0;
            for (std::size_t i = 0; i <= data.size(); ++i) {
                const char c = i < data.size() ? data[i] : '\n';
                if (quote != 0 && i < data.size()) {
                    if (c == quote) quote = 0;
                } else if (c == '"' || c == '\'') {
                    quote = c;
                } else if (c == ',' || c == '\n') {
                    parts.push_back(data.substr(start, i - start));
                    start = i + 1;
                }
            }
            std::string block;  // key whose value is a YAML block on the following lines
            for (const std::string_view part : parts) {
                const std::string_view line = Text::trimmed(part);
                const std::size_t colon = line.find(':');
                const std::string_view key = Text::trimmed(line.substr(0, colon));
                const bool isEntry = colon != std::string_view::npos && !key.empty()
                                     && key.find_first_of(" \t\"'") == std::string_view::npos;
                if (!isEntry) {
                    if (!block.empty() && !line.empty()) {
                        std::string &value = entries[block];
                        value += (value.empty() ? "" : "\n") + std::string(line);
                    }
                    continue;
                }
                const std::string_view value = Text::trimmed(line.substr(colon + 1));
                const std::string name(key);
                if (value == "|" || value == ">" || value == "|-" || value == ">-") {
                    block = name;
                    entries[name] = "";
                } else {
                    block.clear();
                    entries[name] = unquote(value);
                }
            }
            return entries;
        }

        /** Strokes, heads and length of a link from its arrow text(s). */
        void describeArrow(std::string_view start, std::string_view end, FlowLink &link) {
            const auto headOf = [](char c) {
                return c == '<' || c == '>' ? FlowHead::Arrow : c == 'o' ? FlowHead::Circle
                       : c == 'x' ? FlowHead::Cross : FlowHead::None;
            };
            start = Text::trimmed(start);
            end = Text::trimmed(end);
            if (!start.empty() && headOf(start.front()) != FlowHead::None) {
                link.HeadAtFrom = headOf(start.front());
                if (start.data() == end.data()) end.remove_prefix(1);
            }
            if (end.empty()) return;
            link.HeadAtTo = headOf(end.back());
            int length = 1;
            if (end.find('~') != std::string_view::npos) {
                link.Stroke = FlowStroke::Invisible;
                length = static_cast<int>(end.size()) - 2;
            } else if (end.find('.') != std::string_view::npos) {
                link.Stroke = FlowStroke::Dotted;
                length = static_cast<int>(std::count(end.begin(), end.end(), '.'));
            } else {
                link.Stroke = end.find('=') != std::string_view::npos ? FlowStroke::Thick : FlowStroke::Normal;
                length = static_cast<int>(end.size()) - 2;
            }
            link.Length = std::clamp(length, 1, 16);
        }

        class Builder {
        public:
            static constexpr std::size_t BlockKeyword = L::SUBGRAPH;

            explicit Builder(FlowParseResult &result) : diagram(result.Diagram), sink(result.Problems) {}

            void title(const std::string &text) { diagram.Title = text; }

            void skipped(bool opensBlock) {
                if (opensBlock) push(-1, Place());
            }

            void add(P::ItemContext *item) {
                if (auto *c = dynamic_cast<P::HeaderItemContext *>(item)) {
                    header(c);
                } else if (auto *c = dynamic_cast<P::ChainItemContext *>(item)) {
                    chain(c->chain());
                } else if (auto *c = dynamic_cast<P::SubgraphItemContext *>(item)) {
                    subgraph(c);
                } else if (dynamic_cast<P::EndItemContext *>(item) != nullptr) {
                    if (open.empty()) {
                        sink.report(Severity::Error, item->getStart(), "'end' without a 'subgraph'");
                    } else {
                        close();
                    }
                } else if (auto *c = dynamic_cast<P::DirectionItemContext *>(item)) {
                    // Outside of a subgraph the direction of the header counts, as in Mermaid.
                    const int index = current();
                    if (index < 0) return;
                    const std::string text = c->DIRECTION()->getText();
                    diagram.Subgraphs[at(index)].Flow = directionOf(text.substr(text.size() - 2));
                } else if (auto *c = dynamic_cast<P::StyleItemContext *>(item)) {
                    if (c->REST() == nullptr) return;
                    for (const std::string &id : splitList(c->NAMES()->getText())) {
                        const int index = nodeOf(id, c->NAMES()->getSymbol());
                        if (index >= 0) diagram.Nodes[at(index)].Styles.push_back(withoutSemicolon(c->REST()->getText()));
                    }
                } else if (auto *c = dynamic_cast<P::ClassDefItemContext *>(item)) {
                    for (const std::string &name : splitList(c->NAMES()->getText())) {
                        std::string &styles = diagram.StyleDefinitions[name];
                        if (c->REST() != nullptr) {
                            styles += (styles.empty() ? "" : ",") + withoutSemicolon(c->REST()->getText());
                        }
                    }
                } else if (auto *c = dynamic_cast<P::ClassApplyItemContext *>(item)) {
                    if (c->REST() == nullptr) {
                        sink.report(Severity::Error, c->getStart(), "'class' needs the name of a style");
                        return;
                    }
                    const std::string name = withoutSemicolon(c->REST()->getText());
                    usedStyles.emplace(name, placeOf(c->REST()->getSymbol()));
                    for (const std::string &id : splitList(c->NAMES()->getText())) classes.emplace_back(id, name);
                } else if (auto *c = dynamic_cast<P::LinkStyleItemContext *>(item)) {
                    linkStyle(c);
                } else if (auto *c = dynamic_cast<P::ClickItemContext *>(item)) {
                    click(c->CLICK()->getSymbol(), c->CLICK()->getText());
                } else if (auto *c = dynamic_cast<P::AccTitleItemContext *>(item)) {
                    if (c->ACC_TITLE_VALUE() != nullptr) diagram.AccTitle = Text::decode(c->ACC_TITLE_VALUE()->getText());
                } else if (auto *c = dynamic_cast<P::AccDescrItemContext *>(item)) {
                    if (c->ACC_DESCR_VALUE() != nullptr) {
                        diagram.AccDescription = Text::decode(c->ACC_DESCR_VALUE()->getText());
                    }
                } else if (auto *c = dynamic_cast<P::AccDescrBlockItemContext *>(item)) {
                    if (c->ACC_DESCR_MULTILINE_VALUE() != nullptr) {
                        diagram.AccDescription = Text::decode(c->ACC_DESCR_MULTILINE_VALUE()->getText());
                    }
                    if (c->close == nullptr) {
                        sink.report(Severity::Error, c->getStart(), "'accDescr {' is not closed with '}'");
                    }
                }
            }

            void finish() {
                if (!open.empty()) {
                    for (const Level &level : open) {
                        if (level.Subgraph >= 0) {
                            sink.report(Severity::Error, level.Start, "This subgraph is not closed with 'end'");
                        }
                    }
                    while (!open.empty()) close();
                }
                resolveSubgraphLinks();
                applyClasses();
                for (const auto &[name, place] : usedStyles) {
                    if (diagram.StyleDefinitions.count(name) == 0 && name != "default") {
                        sink.report(Severity::Warning, place, "There is no classDef '" + name + "'");
                    }
                }
                if (!defaultLinkStyles.empty()) {
                    for (FlowLink &link : diagram.Links) {
                        link.Styles.insert(link.Styles.begin(), defaultLinkStyles.begin(), defaultLinkStyles.end());
                    }
                }
                collapse();
            }

        private:
            struct Level {
                int Subgraph = -1;  ///< -1 for a block that could not be read.
                Place Start;
                int Nearest = -1;   ///< Index in `open` of the innermost level with a subgraph, up to this one.
                int Depth = 0;      ///< Number of levels with a subgraph, up to this one.
                std::vector<int> Mentioned;  ///< Nodes named directly inside.
            };

            static std::size_t at(int index) { return static_cast<std::size_t>(index); }

            static Direction directionOf(const std::string &text) {
                const std::string value = Text::lower(text);
                if (value == "bt" || value == "^") return Direction::BottomToTop;
                if (value == "lr" || value == ">") return Direction::LeftToRight;
                if (value == "rl" || value == "<") return Direction::RightToLeft;
                return Direction::TopToBottom;
            }

            void push(int subgraph, const Place &start) {
                Level level;
                level.Subgraph = subgraph;
                level.Start = start;
                if (!open.empty()) {
                    level.Nearest = open.back().Nearest;
                    level.Depth = open.back().Depth;
                }
                if (subgraph >= 0) {
                    level.Nearest = static_cast<int>(open.size());
                    ++level.Depth;
                }
                open.push_back(std::move(level));
            }

            /** The subgraph around the current statement, -1 outside all. */
            int current() const {
                if (open.empty() || open.back().Nearest < 0) return -1;
                return open[at(open.back().Nearest)].Subgraph;
            }

            /** A node belongs to the first subgraph that is closed with a mention of it: inner ones come first. */
            void close() {
                for (const int node : open.back().Mentioned) {
                    int &owner = diagram.Nodes[at(node)].Subgraph;
                    if (owner < 0) owner = open.back().Subgraph;
                }
                open.pop_back();
            }

            void tooLarge(const antlr4::Token *token) {
                if (reportedTooLarge) return;
                reportedTooLarge = true;
                sink.report(Severity::Warning, token, "The diagram is too large, not everything is drawn");
            }

            void header(P::HeaderItemContext *context) {
                if (context->DIR() == nullptr) return;
                const std::string text = context->DIR()->getText();
                diagram.Flow = directionOf(text == "BR" ? std::string("tb") : text);
            }

            /** The node of the id, made if there is none; -1 beyond the limit. */
            int nodeOf(const std::string &id, const antlr4::Token *token) {
                const auto found = ids.find(id);
                if (found != ids.end()) return found->second;
                if (diagram.Nodes.size() >= static_cast<std::size_t>(MaximumNodes)) {
                    tooLarge(token);
                    return -1;
                }
                FlowNode node;
                node.Id = id;
                node.Label = id;
                node.Line = static_cast<int>(token->getLine());
                diagram.Nodes.push_back(std::move(node));
                const int index = static_cast<int>(diagram.Nodes.size()) - 1;
                ids.emplace(id, index);
                return index;
            }

            void useStyle(int index, const std::string &name, const antlr4::Token *token) {
                usedStyles.emplace(name, placeOf(token));
                auto &names = diagram.Nodes[at(index)].StyleClasses;
                if (std::find(names.begin(), names.end(), name) == names.end()) names.push_back(name);
            }

            /** One mention of a node with what it says about it. @return -1 if it is none. */
            int node(P::NodeContext *context) {
                const std::string id = context->NAME(0)->getText();
                std::map<std::string, std::string> data;
                if (context->shapeData() != nullptr) {
                    P::ShapeDataContext *shape = context->shapeData();
                    if (shape->DATA_CLOSE() == nullptr) return -1;
                    const std::string source = sourceOf(shape);
                    data = entriesOf(std::string_view(source).substr(2, source.size() >= 3 ? source.size() - 3 : 0));
                }
                // `e1@{ animate: true }` is about a link, not a new node.
                if (context->shape() == nullptr && context->shapeData() != nullptr && linkIds.count(id) != 0) return -1;
                const int index = nodeOf(id, context->NAME(0)->getSymbol());
                if (index < 0) return -1;
                if (!open.empty() && open.back().Subgraph >= 0) open.back().Mentioned.push_back(index);
                FlowNode &result = diagram.Nodes[at(index)];
                if (context->shape() != nullptr) shapeOf(result, context->shape());
                if (const auto shape = data.find("shape"); shape != data.end()) {
                    if (const auto known = flowShapeByName(shape->second)) {
                        result.Shape = *known;
                    } else {
                        sink.report(Severity::Error, context->shapeData()->getStart(),
                                    "There is no shape '" + shape->second + "'");
                    }
                }
                if (const auto label = data.find("label"); label != data.end()) result.Label = labelOf(label->second);
                if (const auto view = data.find("view"); view != data.end() && view->second == "collapsed") {
                    collapsed.insert(id);
                }
                if (context->style != nullptr) useStyle(index, context->style->getText(), context->style);
                return index;
            }

            static void shapeOf(FlowNode &node, P::ShapeContext *context) {
                if (context->labelText() != nullptr) node.Label = labelOf(sourceOf(context->labelText()));
                const std::size_t opener = context->getStart()->getType();
                const std::size_t closer = context->getStop()->getType();
                switch (opener) {
                    case L::OPEN_DOUBLE_CIRCLE: node.Shape = FlowShape::DoubleCircle; break;
                    case L::OPEN_CIRCLE: node.Shape = FlowShape::Circle; break;
                    case L::OPEN_STADIUM: node.Shape = FlowShape::Stadium; break;
                    case L::OPEN_CYLINDER: node.Shape = FlowShape::Cylinder; break;
                    case L::OPEN_SUBROUTINE: node.Shape = FlowShape::Subroutine; break;
                    case L::OPEN_ELLIPSE: node.Shape = FlowShape::Ellipse; break;
                    case L::OPEN_TRAPEZOID:
                        node.Shape = closer == L::TRAPEZOID_CLOSE ? FlowShape::LeanRight : FlowShape::Trapezoid;
                        break;
                    case L::OPEN_INV_TRAPEZOID:
                        node.Shape = closer == L::TRAPEZOID_CLOSE ? FlowShape::InvertedTrapezoid : FlowShape::LeanLeft;
                        break;
                    case L::OPEN_SQUARE: node.Shape = FlowShape::Rectangle; break;
                    case L::OPEN_ROUND: node.Shape = FlowShape::Rounded; break;
                    case L::OPEN_HEXAGON: node.Shape = FlowShape::Hexagon; break;
                    case L::OPEN_DIAMOND: node.Shape = FlowShape::Diamond; break;
                    case L::OPEN_ODD: node.Shape = FlowShape::Odd; break;
                    default: break;
                }
            }

            std::vector<int> group(P::GroupContext *context) {
                std::vector<int> nodes;
                for (P::NodeContext *one : context->node()) {
                    const int index = node(one);
                    if (index >= 0) nodes.push_back(index);
                }
                return nodes;
            }

            void chain(P::ChainContext *context) {
                const auto groups = context->group();
                const auto arrows = context->link();
                if (groups.empty()) return;
                std::vector<int> from = group(groups[0]);
                for (std::size_t i = 0; i < arrows.size() && i + 1 < groups.size(); ++i) {
                    std::vector<int> to = group(groups[i + 1]);
                    connect(arrows[i], from, to);
                    from = std::move(to);
                }
            }

            void connect(P::LinkContext *context, const std::vector<int> &from, const std::vector<int> &to) {
                FlowLink link;
                link.Line = static_cast<int>(context->getStart()->getLine());
                if (context->open != nullptr) {
                    const std::string arrow = context->open->getText();
                    if (context->open->getType() == L::LINK) {
                        describeArrow(arrow, arrow, link);
                    }
                    if (context->labelText() != nullptr) link.Label = labelOf(sourceOf(context->labelText()));
                } else if (context->close != nullptr) {
                    const std::string start = context->START_LINK()->getText();
                    const std::string end = context->close->getText();
                    describeArrow(start, end, link);
                    if (context->labelText() != nullptr) link.Label = labelOf(sourceOf(context->labelText()));
                }
                if (context->id != nullptr) {
                    link.Id = context->id->getText();
                    link.Id.pop_back();  // the '@'
                }
                for (const int a : from) {
                    for (const int b : to) {
                        if (diagram.Links.size() >= static_cast<std::size_t>(MaximumEdges)) {
                            tooLarge(context->getStart());
                            return;
                        }
                        link.From = {a, false};
                        link.To = {b, false};
                        if (!link.Id.empty()) linkIds.emplace(link.Id, static_cast<int>(diagram.Links.size()));
                        diagram.Links.push_back(link);
                    }
                }
            }

            void subgraph(P::SubgraphItemContext *context) {
                const Place start = placeOf(context->getStart());
                const int depth = open.empty() ? 0 : open.back().Depth;
                if (depth >= MaximumBlockDepth || diagram.Subgraphs.size() >= static_cast<std::size_t>(MaximumNodes)) {
                    sink.report(Severity::Error, context->getStart(), "Subgraphs are nested too deeply or too many");
                    push(-1, start);
                    return;
                }
                FlowSubgraph result;
                result.Line = start.Line;
                result.Parent = current();
                if (P::SubgraphHeadContext *head = context->subgraphHead()) {
                    std::string name;
                    if (head->STRING() != nullptr) {
                        name = labelOf(head->STRING()->getText());
                    } else {
                        const auto words = head->subgraphWord();
                        if (!words.empty()) {
                            antlr4::Token *first = words.front()->getStart();
                            name = first->getInputStream()->getText(antlr4::misc::Interval(
                                    first->getStartIndex(), words.back()->getStop()->getStopIndex()));
                        }
                    }
                    if (head->labelText() != nullptr) {
                        result.Id = name;
                        result.Title = labelOf(sourceOf(head->labelText()));
                    } else {
                        result.Title = name;
                        if (name.find_first_of(" \t\n") == std::string::npos) result.Id = name;
                    }
                }
                const int index = static_cast<int>(diagram.Subgraphs.size());
                if (result.Id.empty()) {
                    result.Id = "subGraph" + std::to_string(index);
                } else {
                    subgraphIds.emplace(result.Id, index);
                }
                diagram.Subgraphs.push_back(std::move(result));
                push(index, start);
            }

            void linkStyle(P::LinkStyleItemContext *context) {
                if (context->REST() == nullptr) return;
                std::string styles = withoutSemicolon(context->REST()->getText());
                if (styles.rfind("interpolate", 0) == 0) {
                    // The curve is always the same here.
                    const std::size_t curve = styles.find_first_not_of(" \t", 11);
                    const std::size_t end = curve == std::string::npos ? std::string::npos
                                                                       : styles.find_first_of(" \t", curve);
                    styles = end == std::string::npos ? std::string() : withoutSemicolon(styles.substr(end));
                }
                for (const std::string &name : splitList(context->NAMES()->getText())) {
                    if (name == "default") {
                        if (!styles.empty()) defaultLinkStyles.push_back(styles);
                        continue;
                    }
                    std::size_t index = 0;
                    bool number = name.size() < 8;
                    for (const char c : name) number = number && c >= '0' && c <= '9';
                    if (number) index = static_cast<std::size_t>(std::stoul(name));
                    if (!number || index >= diagram.Links.size()) {
                        sink.report(Severity::Error, context->NAMES()->getSymbol(), "There is no link " + name);
                    } else if (!styles.empty()) {
                        diagram.Links[index].Styles.push_back(styles);
                    }
                }
            }

            void click(const antlr4::Token *token, const std::string &statement) {
                std::string_view rest = Text::trimmed(std::string_view(statement).substr(5));
                if (!rest.empty() && rest.back() == ';') rest = Text::trimmed(rest.substr(0, rest.size() - 1));
                const std::size_t space = rest.find_first_of(" \t");
                Click click;
                click.Id = std::string(rest.substr(0, space));
                rest = space == std::string_view::npos ? std::string_view() : Text::trimmed(rest.substr(space));
                const auto takeString = [&](std::string &into) {
                    if (rest.empty() || rest.front() != '"') return false;
                    const std::size_t end = rest.find('"', 1);
                    if (end == std::string_view::npos) return false;
                    into = std::string(rest.substr(1, end - 1));
                    rest = Text::trimmed(rest.substr(end + 1));
                    return true;
                };
                const bool href = rest.substr(0, 5) == "href ";
                if (href) rest = Text::trimmed(rest.substr(5));
                if (!takeString(click.Link)) {
                    if (rest.substr(0, 5) == "call ") rest = Text::trimmed(rest.substr(5));
                    const std::size_t bracket = rest.find(')');
                    const std::size_t blank = rest.find_first_of(" \t");
                    const std::size_t parenthesis = rest.find('(');
                    std::size_t length = blank;
                    if (parenthesis < blank && bracket != std::string_view::npos) length = bracket + 1;
                    click.Callback = std::string(rest.substr(0, length));
                    rest = length >= rest.size() ? std::string_view() : Text::trimmed(rest.substr(length));
                    if (href) click.Callback.clear();
                }
                takeString(click.Tooltip);
                if (rest == "_self" || rest == "_blank" || rest == "_parent" || rest == "_top") rest = {};
                if (click.Id.empty() || (click.Link.empty() && click.Callback.empty()) || !rest.empty()) {
                    sink.report(Severity::Error, token, "Expected 'click <node> <callback or \"url\"> \"tooltip\"'");
                    return;
                }
                clicks.push_back(std::move(click));
            }

            /** A node whose id is the one of a subgraph stands for the subgraph. */
            void resolveSubgraphLinks() {
                std::vector<FlowEnd> place(diagram.Nodes.size());
                std::vector<FlowNode> kept;
                for (std::size_t i = 0; i < diagram.Nodes.size(); ++i) {
                    FlowNode &node = diagram.Nodes[i];
                    const auto found = subgraphIds.find(node.Id);
                    if (found == subgraphIds.end()) {
                        place[i] = {static_cast<int>(kept.size()), false};
                        kept.push_back(std::move(node));
                        continue;
                    }
                    place[i] = {found->second, true};
                    FlowSubgraph &subgraph = diagram.Subgraphs[at(found->second)];
                    subgraph.StyleClasses.insert(subgraph.StyleClasses.end(), node.StyleClasses.begin(),
                                                 node.StyleClasses.end());
                    subgraph.Styles.insert(subgraph.Styles.end(), node.Styles.begin(), node.Styles.end());
                }
                diagram.Nodes = std::move(kept);
                for (FlowLink &link : diagram.Links) {
                    link.From = place[at(link.From.Index)];
                    link.To = place[at(link.To.Index)];
                }
                ids.clear();
                for (std::size_t i = 0; i < diagram.Nodes.size(); ++i) ids.emplace(diagram.Nodes[i].Id, static_cast<int>(i));
            }

            /** `class` and `click`, which may name what is defined later. Unknown names are ignored, as in Mermaid. */
            void applyClasses() {
                for (const auto &[id, name] : classes) {
                    const auto add = [&name](std::vector<std::string> &names) {
                        if (std::find(names.begin(), names.end(), name) == names.end()) names.push_back(name);
                    };
                    if (const auto node = ids.find(id); node != ids.end()) {
                        add(diagram.Nodes[at(node->second)].StyleClasses);
                    } else if (const auto subgraph = subgraphIds.find(id); subgraph != subgraphIds.end()) {
                        add(diagram.Subgraphs[at(subgraph->second)].StyleClasses);
                    } else if (const auto link = linkIds.find(id); link != linkIds.end()) {
                        const auto definition = diagram.StyleDefinitions.find(name);
                        if (definition != diagram.StyleDefinitions.end()) {
                            diagram.Links[at(link->second)].Styles.push_back(definition->second);
                        }
                    }
                }
                for (const Click &click : clicks) {
                    const auto node = ids.find(click.Id);
                    if (node == ids.end()) continue;
                    FlowNode &target = diagram.Nodes[at(node->second)];
                    target.Link = click.Link;
                    target.Callback = click.Callback;
                    target.Tooltip = click.Tooltip;
                }
            }

            /** `id@{ view: collapsed }`: the subgraph becomes one node; links into it end there. */
            void collapse() {
                std::set<int> wanted;
                for (const std::string &id : collapsed) {
                    if (const auto found = subgraphIds.find(id); found != subgraphIds.end()) wanted.insert(found->second);
                }
                if (wanted.empty()) return;
                const std::size_t count = diagram.Subgraphs.size();
                // The outermost collapsed subgraph around each one (parents come before their children).
                std::vector<int> into(count, -1);
                for (std::size_t s = 0; s < count; ++s) {
                    const int parent = diagram.Subgraphs[s].Parent;
                    if (parent >= 0 && into[at(parent)] >= 0) {
                        into[s] = into[at(parent)];
                    } else if (wanted.count(static_cast<int>(s)) != 0) {
                        into[s] = static_cast<int>(s);
                    }
                }
                std::vector<FlowNode> nodes;
                std::vector<FlowSubgraph> subgraphs;
                std::vector<FlowEnd> ofSubgraph(count);
                for (std::size_t s = 0; s < count; ++s) {
                    FlowSubgraph &source = diagram.Subgraphs[s];
                    const int parent = source.Parent >= 0 ? ofSubgraph[at(source.Parent)].Index : -1;
                    if (into[s] < 0) {
                        ofSubgraph[s] = {static_cast<int>(subgraphs.size()), true};
                        subgraphs.push_back(source);
                        subgraphs.back().Parent = parent;
                    } else if (into[s] == static_cast<int>(s)) {
                        ofSubgraph[s] = {static_cast<int>(nodes.size()), false};
                        FlowNode node;
                        node.Id = source.Id;
                        node.Label = source.Title;
                        node.Shape = FlowShape::Subroutine;
                        node.Subgraph = parent;
                        node.StyleClasses = source.StyleClasses;
                        node.Styles = source.Styles;
                        node.Line = source.Line;
                        nodes.push_back(std::move(node));
                    } else {
                        ofSubgraph[s] = ofSubgraph[at(into[s])];
                    }
                }
                std::vector<FlowEnd> ofNode(diagram.Nodes.size());
                for (std::size_t i = 0; i < diagram.Nodes.size(); ++i) {
                    FlowNode &node = diagram.Nodes[i];
                    if (node.Subgraph >= 0 && into[at(node.Subgraph)] >= 0) {
                        ofNode[i] = ofSubgraph[at(node.Subgraph)];
                        continue;
                    }
                    if (node.Subgraph >= 0) node.Subgraph = ofSubgraph[at(node.Subgraph)].Index;
                    ofNode[i] = {static_cast<int>(nodes.size()), false};
                    nodes.push_back(std::move(node));
                }
                std::vector<FlowLink> links;
                for (FlowLink &link : diagram.Links) {
                    const FlowEnd from = link.From.Subgraph ? ofSubgraph[at(link.From.Index)] : ofNode[at(link.From.Index)];
                    const FlowEnd to = link.To.Subgraph ? ofSubgraph[at(link.To.Index)] : ofNode[at(link.To.Index)];
                    const bool inner = from == to && !(link.From == link.To);
                    if (inner) continue;
                    link.From = from;
                    link.To = to;
                    links.push_back(std::move(link));
                }
                diagram.Nodes = std::move(nodes);
                diagram.Subgraphs = std::move(subgraphs);
                diagram.Links = std::move(links);
            }

            struct Click {
                std::string Id;
                std::string Link;
                std::string Callback;
                std::string Tooltip;
            };

            FlowDiagram &diagram;
            ProblemSink sink;
            std::unordered_map<std::string, int> ids;
            std::unordered_map<std::string, int> subgraphIds;
            std::unordered_map<std::string, int> linkIds;
            std::vector<Level> open;
            std::map<std::string, Place> usedStyles;
            std::vector<std::pair<std::string, std::string>> classes;
            std::vector<Click> clicks;
            std::vector<std::string> defaultLinkStyles;
            std::set<std::string> collapsed;
            bool reportedTooLarge = false;
        };
    }

    std::optional<FlowShape> flowShapeByName(const std::string &name) {
        const std::string wanted = Text::lower(name);
        for (const auto &[known, shape] : ShapeNames) {
            if (wanted == known) return shape;
        }
        return std::nullopt;
    }

    bool FlowParseResult::hasErrors() const {
        return std::any_of(Problems.begin(), Problems.end(),
                           [](const Problem &problem) { return problem.Level == Severity::Error; });
    }

    FlowParseResult parseFlowchart(std::string_view utf8) {
        FlowParseResult result;
        readSafely(result.Problems, [&]() {
            Builder builder(result);
            if (!readStatements<MermaidFlowchartLexer, MermaidFlowchartParser>(utf8, MermaidFlowchartLexer::GRAPH,
                                                                               MissingHeader, result.Problems, builder)) {
                result.Diagram = FlowDiagram();
                result.OtherType = true;
            }
        });
        return result;
    }
}
