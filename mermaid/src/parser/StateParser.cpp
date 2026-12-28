/**
 * Builds the model of a state diagram from its statements.
 */

#include "StatementReader.h"
#include "Text.h"

#include "MermaidStateLexer.h"
#include "MermaidStateParser.h"

#include <set>
#include <unordered_map>

namespace StructuraSystems::Mermaid {
    namespace {
        using P = MermaidStateParser;

        constexpr const char *MissingHeader = "A state diagram starts with 'stateDiagram'";

        /** The text of a DESCR token without ':', decoded. */
        std::string descriptionOf(antlr4::tree::TerminalNode *node) {
            std::string text = node->getText();
            text = Text::decode(std::string_view(text).substr(text.empty() ? 0 : 1));
            for (std::size_t position = text.find("\\n"); position != std::string::npos; position = text.find("\\n", position)) {
                text.replace(position, 2, "\n");
            }
            return text;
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

        class Builder {
        public:
            explicit Builder(StateParseResult &result) : diagram(result.Diagram), sink(result.Problems) {}

            void title(const std::string &text) { diagram.Title = text; }

            void skipped(bool opensBlock) {
                if (opensBlock) push(-1, Place());
            }

            void add(P::ItemContext *item) {
                if (auto *c = dynamic_cast<P::TransitionItemContext *>(item)) {
                    transition(c);
                } else if (auto *c = dynamic_cast<P::PlainItemContext *>(item)) {
                    // A lone `[*]` is nothing.
                    if (c->stateRef()->ID(0) == nullptr) return;
                    const int index = stateOf(c->stateRef(), true);
                    if (index >= 0 && c->DESCR() != nullptr) describe(index, descriptionOf(c->DESCR()), c->getStart());
                } else if (auto *c = dynamic_cast<P::DeclarationItemContext *>(item)) {
                    declaration(c);
                } else if (dynamic_cast<P::CloseItemContext *>(item) != nullptr) {
                    if (open.empty()) {
                        sink.report(Severity::Error, item->getStart(), "'}' without an opening '{'");
                    } else {
                        open.pop_back();
                    }
                } else if (dynamic_cast<P::DividerItemContext *>(item) != nullptr) {
                    if (open.empty()) {
                        sink.report(Severity::Error, item->getStart(),
                                    "'--' separates regions inside a composite state");
                    } else if (open.back().State >= 0) {
                        Level &level = open.back();
                        if (level.Region < MaximumBlockDepth) ++level.Region;
                        State &state = diagram.States[static_cast<std::size_t>(level.State)];
                        state.Regions = std::max(state.Regions, level.Region + 1);
                    }
                } else if (auto *c = dynamic_cast<P::NoteItemContext *>(item)) {
                    note(c);
                } else if (dynamic_cast<P::FloatingNoteItemContext *>(item) != nullptr) {
                    // Accepted and not drawn, as in Mermaid.
                } else if (auto *c = dynamic_cast<P::DirectionItemContext *>(item)) {
                    const std::string text = c->DIRECTION()->getText();
                    const std::string value = Text::lower(text.substr(text.size() - 2));
                    const Direction direction = value == "bt" ? Direction::BottomToTop
                            : value == "lr" ? Direction::LeftToRight : value == "rl" ? Direction::RightToLeft
                            : Direction::TopToBottom;
                    if (open.empty()) {
                        diagram.Flow = direction;
                    } else if (open.back().State >= 0) {
                        diagram.States[static_cast<std::size_t>(open.back().State)].Flow = direction;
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
                    for (const std::string &id : splitList(c->NAMES()->getText())) {
                        const int index = stateIndex(id, c->NAMES()->getSymbol());
                        if (index >= 0) useStyle(index, name, c->REST()->getSymbol());
                    }
                } else if (auto *c = dynamic_cast<P::StyleItemContext *>(item)) {
                    if (c->REST() == nullptr) return;
                    for (const std::string &id : splitList(c->NAMES()->getText())) {
                        const int index = stateIndex(id, c->NAMES()->getSymbol());
                        if (index >= 0) {
                            diagram.States[static_cast<std::size_t>(index)].Styles.push_back(
                                    withoutSemicolon(c->REST()->getText()));
                        }
                    }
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
                for (const Level &level : open) {
                    if (level.State >= 0) {
                        sink.report(Severity::Error, level.Start, "The '{' of this state is not closed");
                    }
                }
                for (const auto &[name, place] : usedStyles) {
                    if (diagram.StyleDefinitions.count(name) == 0 && name != "default") {
                        sink.report(Severity::Warning, place, "There is no classDef '" + name + "'");
                    }
                }
                // Mermaid cannot connect states inside different composite states.
                for (const auto &[index, place] : transitions) {
                    const Transition &transition = diagram.Transitions[static_cast<std::size_t>(index)];
                    const State &from = diagram.States[static_cast<std::size_t>(transition.From)];
                    const State &to = diagram.States[static_cast<std::size_t>(transition.To)];
                    if (from.Parent != to.Parent && from.Parent >= 0 && to.Parent >= 0) {
                        sink.report(Severity::Warning, place,
                                    "A transition between states inside different composite states");
                    } else if (from.Parent == to.Parent && from.Parent >= 0 && from.Region != to.Region) {
                        sink.report(Severity::Warning, place, "A transition between concurrent regions");
                    }
                }
            }

        private:
            struct Level {
                int State = -1;  ///< -1 for a block that could not be read.
                int Region = 0;
                Place Start;
                int Nearest = -1;  ///< Index in `open` of the innermost level with a state, up to this one.
                int Depth = 0;     ///< Number of levels with a state, up to this one.
            };

            /** Keeps Nearest and Depth, so that hostile nesting does not make every statement scan all open blocks. */
            void push(int state, const Place &start) {
                Level level{state, 0, start};
                if (!open.empty()) {
                    level.Nearest = open.back().Nearest;
                    level.Depth = open.back().Depth;
                }
                if (state >= 0) {
                    level.Nearest = static_cast<int>(open.size());
                    ++level.Depth;
                }
                open.push_back(level);
            }

            const Level *nearest() const {
                if (open.empty() || open.back().Nearest < 0) return nullptr;
                return &open[static_cast<std::size_t>(open.back().Nearest)];
            }

            int scope() const {
                const Level *level = nearest();
                return level != nullptr ? level->State : -1;
            }

            int region() const {
                const Level *level = nearest();
                return level != nullptr ? level->Region : 0;
            }

            void tooLarge(const antlr4::Token *token) {
                if (reportedTooLarge) return;
                reportedTooLarge = true;
                sink.report(Severity::Warning, token, "The diagram is too large, not everything is drawn");
            }

            bool isWithin(int state, int ancestor) const {
                for (int depth = 0; state >= 0 && depth <= MaximumBlockDepth + 1; ++depth) {
                    if (state == ancestor) return true;
                    state = diagram.States[static_cast<std::size_t>(state)].Parent;
                }
                return false;
            }

            int createState(const std::string &key, const std::string &id, StateKind kind, const antlr4::Token *token) {
                const auto found = ids.find(key);
                if (found != ids.end()) return found->second;
                if (diagram.States.size() >= static_cast<std::size_t>(MaximumNodes)) {
                    tooLarge(token);
                    return -1;
                }
                State state;
                state.Id = id;
                state.Label = id;
                state.Kind = kind;
                state.Parent = scope();
                state.Region = region();
                state.Line = static_cast<int>(token->getLine());
                diagram.States.push_back(std::move(state));
                const int index = static_cast<int>(diagram.States.size()) - 1;
                ids.emplace(key, index);
                return index;
            }

            /** The state of the name; a mention further inside moves it there. */
            int stateIndex(const std::string &id, const antlr4::Token *token) {
                const int index = createState(id, id, StateKind::Simple, token);
                if (index < 0) return index;
                State &state = diagram.States[static_cast<std::size_t>(index)];
                const int inner = scope();
                if (inner != state.Parent && inner >= 0 && isWithin(inner, state.Parent) && !isWithin(inner, index)) {
                    state.Parent = inner;
                    state.Region = region();
                }
                return index;
            }

            /** @param asSource a `[*]` is the start state, else the end state. */
            int stateOf(P::StateRefContext *ref, bool asSource) {
                int index = -1;
                if (ref->EDGE_STATE() != nullptr) {
                    const std::string key = std::string(asSource ? "[*]s:" : "[*]e:") + std::to_string(scope()) + ":"
                                            + std::to_string(region());
                    index = createState(key, "[*]", asSource ? StateKind::Start : StateKind::End,
                                        ref->EDGE_STATE()->getSymbol());
                } else {
                    index = stateIndex(ref->ID(0)->getText(), ref->ID(0)->getSymbol());
                }
                if (index >= 0 && ref->style != nullptr) useStyle(index, ref->style->getText(), ref->style);
                return index;
            }

            void useStyle(int index, const std::string &name, const antlr4::Token *token) {
                usedStyles.emplace(name, placeOf(token));
                auto &classes = diagram.States[static_cast<std::size_t>(index)].StyleClasses;
                if (std::find(classes.begin(), classes.end(), name) == classes.end()) classes.push_back(name);
            }

            void describe(int index, const std::string &text, const antlr4::Token *token) {
                State &state = diagram.States[static_cast<std::size_t>(index)];
                if (text.empty()) return;
                if (state.Descriptions.size() >= static_cast<std::size_t>(MaximumMembers)) {
                    tooLarge(token);
                    return;
                }
                state.Descriptions.push_back(text);
            }

            void transition(P::TransitionItemContext *context) {
                const int from = stateOf(context->source, true);
                const int to = stateOf(context->target, false);
                if (from < 0 || to < 0) return;
                if (diagram.Transitions.size() >= static_cast<std::size_t>(MaximumEdges)) {
                    tooLarge(context->getStart());
                    return;
                }
                Transition transition;
                transition.From = from;
                transition.To = to;
                if (context->DESCR() != nullptr) transition.Label = descriptionOf(context->DESCR());
                diagram.Transitions.push_back(std::move(transition));
                transitions.emplace_back(static_cast<int>(diagram.Transitions.size()) - 1, placeOf(context->getStart()));
            }

            void declaration(P::DeclarationItemContext *context) {
                const std::string id = context->ID(0)->getText();
                const int index = stateIndex(id, context->ID(0)->getSymbol());
                if (context->STRING() != nullptr && index >= 0) {
                    describe(index, Text::decode(unquoted(context->STRING()->getText())), context->getStart());
                }
                if (index >= 0 && context->style != nullptr) useStyle(index, context->style->getText(), context->style);
                if (index >= 0 && context->DESCR() != nullptr) {
                    describe(index, descriptionOf(context->DESCR()), context->getStart());
                }
                if (index >= 0 && context->STEREOTYPE() != nullptr) {
                    const std::string text = context->STEREOTYPE()->getText();
                    const std::string kind = Text::lower(Text::trimmed(
                            std::string_view(text).substr(2, text.size() >= 4 ? text.size() - 4 : 0)));
                    State &state = diagram.States[static_cast<std::size_t>(index)];
                    if (kind == "fork") {
                        state.Kind = StateKind::Fork;
                    } else if (kind == "join") {
                        state.Kind = StateKind::Join;
                    } else if (kind == "choice") {
                        state.Kind = StateKind::Choice;
                    } else {
                        sink.report(Severity::Warning, context->STEREOTYPE()->getSymbol(),
                                    "Unknown kind of state '" + text + "'");
                    }
                }
                if (context->STRUCT_START() == nullptr) return;
                const Place start = placeOf(context->STRUCT_START()->getSymbol());
                const int depth = open.empty() ? 0 : open.back().Depth;
                if (depth >= MaximumBlockDepth || index < 0) {
                    if (index >= 0) sink.report(Severity::Error, start, "States are nested too deeply");
                    push(-1, start);
                    return;
                }
                if (isWithin(scope(), index)) {
                    sink.report(Severity::Error, start, "A state cannot be inside itself");
                    push(-1, start);
                    return;
                }
                State &state = diagram.States[static_cast<std::size_t>(index)];
                if (state.Kind == StateKind::Simple) {
                    state.Kind = StateKind::Composite;
                } else if (state.Kind != StateKind::Composite) {
                    sink.report(Severity::Error, start, "A fork, join or choice has no states inside");
                    push(-1, start);
                    return;
                }
                push(index, start);
            }

            void note(P::NoteItemContext *context) {
                const int index = stateOf(context->target, true);
                std::string text;
                if (context->DESCR() != nullptr) {
                    text = descriptionOf(context->DESCR());
                } else {
                    std::string lines;
                    bool first = true;
                    for (antlr4::tree::ParseTree *child : context->children) {
                        auto *terminal = dynamic_cast<antlr4::tree::TerminalNode *>(child);
                        if (terminal == nullptr) continue;
                        const std::size_t type = terminal->getSymbol()->getType();
                        if (type == MermaidStateLexer::NOTE_LINE) {
                            if (!first) lines += '\n';
                            lines += std::string(Text::trimmed(terminal->getText()));
                            first = false;
                        }
                    }
                    text = Text::decode(lines);
                    if (context->end == nullptr) {
                        sink.report(Severity::Error, context->getStart(), "The note is not closed with 'end note'");
                    }
                }
                if (index < 0) return;
                if (diagram.Notes.size() >= static_cast<std::size_t>(MaximumNodes)) {
                    tooLarge(context->getStart());
                    return;
                }
                diagram.Notes.push_back({index, context->side->getType() == MermaidStateLexer::LEFT_OF ? NoteSide::Left
                                                                                                    : NoteSide::Right,
                                         std::move(text)});
            }

            void click(const antlr4::Token *token, const std::string &statement) {
                // click <state> "url" "tooltip"  or  click <state> href "url"
                std::string_view rest = Text::trimmed(std::string_view(statement).substr(5));
                const std::size_t space = rest.find_first_of(" \t");
                const std::string_view id = rest.substr(0, space);
                rest = space == std::string_view::npos ? std::string_view() : Text::trimmed(rest.substr(space));
                if (rest.substr(0, 5) == "href " || rest.substr(0, 5) == "HREF ") rest = Text::trimmed(rest.substr(5));
                std::vector<std::string> strings;
                while (!rest.empty() && rest.front() == '"') {
                    const std::size_t end = rest.find('"', 1);
                    if (end == std::string_view::npos) break;
                    strings.emplace_back(rest.substr(1, end - 1));
                    rest = Text::trimmed(rest.substr(end + 1));
                }
                if (id.empty() || strings.empty() || !rest.empty()) {
                    sink.report(Severity::Error, token, "Expected 'click <state> \"url\" \"tooltip\"'");
                    return;
                }
                const std::string name(id.substr(0, id.find(":::")));
                const int index = stateIndex(name, token);
                if (index < 0) return;
                State &state = diagram.States[static_cast<std::size_t>(index)];
                state.Link = strings[0];
                if (strings.size() > 1) state.Tooltip = strings[1];
            }

            StateDiagram &diagram;
            ProblemSink sink;
            std::unordered_map<std::string, int> ids;
            std::vector<Level> open;
            std::map<std::string, Place> usedStyles;
            std::vector<std::pair<int, Place>> transitions;
            bool reportedTooLarge = false;
        };
    }

    bool StateParseResult::hasErrors() const {
        return std::any_of(Problems.begin(), Problems.end(),
                           [](const Problem &problem) { return problem.Level == Severity::Error; });
    }

    StateParseResult parseStateDiagram(std::string_view utf8) {
        StateParseResult result;
        readSafely(result.Problems, [&]() {
            Builder builder(result);
            if (!readStatements<MermaidStateLexer, MermaidStateParser>(utf8, MermaidStateLexer::STATE_DIAGRAM,
                                                                       MissingHeader, result.Problems, builder)) {
                result.Diagram = StateDiagram();
                result.OtherType = true;
            }
        });
        return result;
    }
}
