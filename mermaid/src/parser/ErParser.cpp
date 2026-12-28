/**
 * Builds the model of an entity relationship diagram from its statements. The work is linear in the size of the text.
 */

#include "StatementReader.h"
#include "Text.h"

#include "MermaidErLexer.h"
#include "MermaidErParser.h"

#include <unordered_map>

namespace StructuraSystems::Mermaid {
    namespace {
        using P = MermaidErParser;
        using L = MermaidErLexer;

        constexpr const char *MissingHeader = "An entity relationship diagram starts with 'erDiagram'";

        /** Without the pairs of `**`, `__`, `*` and `_` that markdown puts around words. */
        std::string withoutEmphasis(std::string text) {
            const auto boundary = [](char c) {
                return !((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
                         || static_cast<unsigned char>(c) >= 0x80 || c == '_' || c == '*');
            };
            const auto space = [](char c) { return c == ' ' || c == '\n' || c == '\t'; };
            for (const std::string_view mark : {"**", "__", "*", "_"}) {
                std::string result;
                std::size_t copied = 0;
                std::size_t from = 0;
                while (true) {
                    std::size_t open = text.find(mark, from);
                    while (open != std::string::npos
                           && !((open == 0 || boundary(text[open - 1])) && open + mark.size() < text.size()
                                && !space(text[open + mark.size()]))) {
                        open = text.find(mark, open + 1);
                    }
                    if (open == std::string::npos) break;
                    std::size_t close = text.find(mark, open + mark.size() + 1);
                    while (close != std::string::npos
                           && !(!space(text[close - 1])
                                && (close + mark.size() == text.size() || boundary(text[close + mark.size()])))) {
                        close = text.find(mark, close + 1);
                    }
                    if (close == std::string::npos) break;
                    result.append(text, copied, open - copied);
                    result.append(text, open + mark.size(), close - open - mark.size());
                    copied = from = close + mark.size();
                }
                if (copied > 0) {
                    result.append(text, copied, std::string::npos);
                    text = std::move(result);
                }
            }
            return text;
        }

        std::string nameOf(P::EntityNameContext *context) {
            if (context->ENTITY_NAME() != nullptr) return unquoted(context->ENTITY_NAME()->getText());
            return context->getText();
        }

        std::string shownName(const std::string &name) { return withoutEmphasis(Text::decode(name)); }

        std::string withoutSemicolon(std::string_view text) {
            text = Text::trimmed(text);
            while (!text.empty() && (text.back() == ';' || text.back() == ',')) text.remove_suffix(1);
            return std::string(text);
        }

        /** The names of `a, "b c"`. */
        std::vector<std::string> splitList(std::string_view list) {
            std::vector<std::string> names;
            while (true) {
                const std::size_t comma = list.find(',');
                std::string_view name = Text::trimmed(list.substr(0, comma));
                if (name.size() >= 2 && name.front() == '"' && name.back() == '"') name = name.substr(1, name.size() - 2);
                if (!name.empty()) names.emplace_back(name);
                if (comma == std::string_view::npos) break;
                list.remove_prefix(comma + 1);
            }
            return names;
        }

        ErCardinality cardinalityOf(P::CardinalityContext *context) {
            switch (context->getStart()->getType()) {
                case L::ZERO_OR_ONE: return ErCardinality::ZeroOrOne;
                case L::ZERO_OR_MORE: return ErCardinality::ZeroOrMore;
                case L::ONE_OR_MORE: return ErCardinality::OneOrMore;
                case L::MD_PARENT: return ErCardinality::Parent;
                default: return ErCardinality::ExactlyOne;
            }
        }

        class Builder {
        public:
            static constexpr std::size_t BlockKeyword = L::SUBGRAPH;

            explicit Builder(ErParseResult &result) : diagram(result.Diagram), sink(result.Problems) {}

            void title(const std::string &text) { diagram.Title = text; }

            void skipped(bool opensBlock) {
                if (opensBlock) push(-1, Place());
            }

            void add(P::ItemContext *item) {
                for (P::StatementContext *statement : item->statement()) add(statement);
            }

            void finish() {
                for (const Level &level : open) {
                    if (level.Subgraph >= 0) {
                        sink.report(Severity::Error, level.Start, "This subgraph is not closed with 'end'");
                    }
                }
                while (!open.empty()) close();
                resolveSubgraphLinks();
                applyStyles();
            }

        private:
            struct Level {
                int Subgraph = -1;  ///< -1 for a block that could not be read.
                Place Start;
                int Nearest = -1;   ///< Index in `open` of the innermost level with a subgraph, up to this one.
                int Depth = 0;      ///< Number of levels with a subgraph, up to this one.
                std::vector<int> Mentioned;  ///< Entities named directly inside.
            };

            static std::size_t at(int index) { return static_cast<std::size_t>(index); }

            void add(P::StatementContext *statement) {
                if (auto *c = dynamic_cast<P::RelationshipStatementContext *>(statement)) {
                    relationship(c);
                } else if (auto *c = dynamic_cast<P::EntityStatementContext *>(statement)) {
                    entity(c);
                } else if (auto *c = dynamic_cast<P::SubgraphStatementContext *>(statement)) {
                    subgraph(c);
                } else if (dynamic_cast<P::EndStatementContext *>(statement) != nullptr) {
                    if (open.empty()) {
                        sink.report(Severity::Error, statement->getStart(), "'end' without a 'subgraph'");
                    } else {
                        close();
                    }
                } else if (auto *c = dynamic_cast<P::DirectionStatementContext *>(statement)) {
                    std::string text = c->DIRECTION()->getText();
                    text = Text::lower(text.substr(text.size() - 2));
                    const Direction flow = text == "bt" ? Direction::BottomToTop
                                           : text == "lr" ? Direction::LeftToRight
                                           : text == "rl" ? Direction::RightToLeft : Direction::TopToBottom;
                    const int index = current();
                    if (index < 0) {
                        diagram.Flow = flow;
                    } else {
                        diagram.Subgraphs[at(index)].Flow = flow;
                    }
                } else if (auto *c = dynamic_cast<P::StyleStatementContext *>(statement)) {
                    if (c->REST() == nullptr) return;
                    for (const std::string &id : splitList(c->NAMES()->getText())) {
                        styles.emplace_back(id, withoutSemicolon(c->REST()->getText()));
                    }
                } else if (auto *c = dynamic_cast<P::ClassDefStatementContext *>(statement)) {
                    for (const std::string &name : splitList(c->NAMES()->getText())) {
                        std::string &definition = diagram.StyleDefinitions[name];
                        if (c->REST() != nullptr) {
                            definition += (definition.empty() ? "" : ",") + withoutSemicolon(c->REST()->getText());
                        }
                    }
                } else if (auto *c = dynamic_cast<P::ClassStatementContext *>(statement)) {
                    for (antlr4::tree::TerminalNode *id : c->idList(0)->NAME()) {
                        for (antlr4::tree::TerminalNode *name : c->idList(1)->NAME()) {
                            if (classes.size() >= static_cast<std::size_t>(MaximumEdges)) return;
                            classes.emplace_back(id->getText(), name->getText());
                        }
                    }
                } else if (auto *c = dynamic_cast<P::AccTitleStatementContext *>(statement)) {
                    if (c->ACC_TITLE_VALUE() != nullptr) diagram.AccTitle = Text::decode(c->ACC_TITLE_VALUE()->getText());
                } else if (auto *c = dynamic_cast<P::AccDescrStatementContext *>(statement)) {
                    if (c->ACC_DESCR_VALUE() != nullptr) {
                        diagram.AccDescription = Text::decode(c->ACC_DESCR_VALUE()->getText());
                    }
                } else if (auto *c = dynamic_cast<P::AccDescrBlockStatementContext *>(statement)) {
                    if (c->ACC_DESCR_MULTILINE_VALUE() != nullptr) {
                        diagram.AccDescription = Text::decode(c->ACC_DESCR_MULTILINE_VALUE()->getText());
                    }
                    if (c->close == nullptr) {
                        sink.report(Severity::Error, c->getStart(), "'accDescr {' is not closed with '}'");
                    }
                }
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

            /** An entity belongs to the first subgraph that is closed with a mention of it: inner ones come first. */
            void close() {
                for (const int entity : open.back().Mentioned) {
                    int &owner = diagram.Entities[at(entity)].Subgraph;
                    if (owner < 0) owner = open.back().Subgraph;
                }
                open.pop_back();
            }

            void tooLarge(const antlr4::Token *token) {
                if (reportedTooLarge) return;
                reportedTooLarge = true;
                sink.report(Severity::Warning, token, "The diagram is too large, not everything is drawn");
            }

            /** The entity of the name, made if there is none; -1 beyond the limit. */
            int entityOf(P::EntityNameContext *context) {
                const std::string id = nameOf(context);
                int index;
                const auto found = ids.find(id);
                if (found != ids.end()) {
                    index = found->second;
                } else {
                    if (diagram.Entities.size() >= static_cast<std::size_t>(MaximumNodes)) {
                        tooLarge(context->getStart());
                        return -1;
                    }
                    ErEntity entity;
                    entity.Id = id;
                    entity.Label = shownName(id);
                    entity.Line = static_cast<int>(context->getStart()->getLine());
                    diagram.Entities.push_back(std::move(entity));
                    index = static_cast<int>(diagram.Entities.size()) - 1;
                    ids.emplace(id, index);
                    aliased.push_back(false);
                }
                if (!open.empty() && open.back().Subgraph >= 0) open.back().Mentioned.push_back(index);
                return index;
            }

            void useStyles(int index, P::IdListContext *list) {
                if (list == nullptr) return;
                for (antlr4::tree::TerminalNode *name : list->NAME()) classes.emplace_back(diagram.Entities[at(index)].Id,
                                                                                           name->getText());
            }

            int endpoint(P::EndpointContext *context) {
                const int index = entityOf(context->entityName());
                if (index >= 0) useStyles(index, context->idList());
                return index;
            }

            void entity(P::EntityStatementContext *context) {
                const int index = entityOf(context->entityName(0));
                if (index < 0) return;
                useStyles(index, context->idList());
                // The first alias counts, as in Mermaid.
                if (context->alias != nullptr && !aliased[at(index)]) {
                    aliased[at(index)] = true;
                    diagram.Entities[at(index)].Label = shownName(nameOf(context->alias));
                }
                if (context->block() == nullptr) return;
                for (P::AttributeContext *attribute : context->block()->attribute()) {
                    if (diagram.Entities[at(index)].Attributes.size() >= static_cast<std::size_t>(MaximumMembers)) {
                        tooLarge(attribute->getStart());
                        return;
                    }
                    ErAttribute result;
                    result.Type = expandGenerics(unticked(attribute->type->getText()));
                    if (attribute->QMARK() != nullptr) result.Type += '?';
                    result.Name = unticked(attribute->name->getText());
                    for (antlr4::tree::TerminalNode *key : attribute->ATTRIBUTE_KEY()) {
                        std::string text = key->getText();
                        for (char &c : text) c = static_cast<char>(c & ~0x20);
                        result.Keys += (result.Keys.empty() ? "" : ",") + text;
                    }
                    if (attribute->ATTRIBUTE_COMMENT() != nullptr) {
                        result.Comment = Text::decode(unquoted(attribute->ATTRIBUTE_COMMENT()->getText()));
                    }
                    diagram.Entities[at(index)].Attributes.push_back(std::move(result));
                }
            }

            static std::string unticked(const std::string &word) {
                return word.size() >= 2 && word.front() == '`' && word.back() == '`' ? unquoted(word) : word;
            }

            void relationship(P::RelationshipStatementContext *context) {
                const int from = endpoint(context->endpoint(0));
                const int to = endpoint(context->endpoint(1));
                if (from < 0 || to < 0) return;
                if (diagram.Relationships.size() >= static_cast<std::size_t>(MaximumEdges)) {
                    tooLarge(context->getStart());
                    return;
                }
                ErRelationship result;
                result.From = {from, false};
                result.To = {to, false};
                result.FromCardinality = cardinalityOf(context->cardinality(0));
                result.ToCardinality = cardinalityOf(context->cardinality(1));
                result.Identifying = context->line()->IDENTIFYING() != nullptr;
                std::string label = context->role()->getText();
                if (context->role()->NAME() == nullptr) label = unquoted(label);
                result.Label = shownName(label);
                result.Line = static_cast<int>(context->getStart()->getLine());
                diagram.Relationships.push_back(std::move(result));
            }

            void subgraph(P::SubgraphStatementContext *context) {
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
                const auto names = context->entityName();
                result.Id = nameOf(names.front());
                result.Title = shownName(result.Id);
                if (names.size() > 1) {
                    antlr4::Token *first = names[1]->getStart();
                    std::string title = first->getInputStream()->getText(antlr4::misc::Interval(
                            first->getStartIndex(), names.back()->getStop()->getStopIndex()));
                    if (names.size() == 2 && names[1]->ENTITY_NAME() != nullptr) title = unquoted(title);
                    result.Title = shownName(title);
                }
                const int index = static_cast<int>(diagram.Subgraphs.size());
                subgraphIds.emplace(result.Id, index);
                diagram.Subgraphs.push_back(std::move(result));
                push(index, start);
            }

            /** A relationship with the name of a subgraph ends at the subgraph, and there is no entity of that name. */
            void resolveSubgraphLinks() {
                if (subgraphIds.empty()) return;
                std::vector<FlowEnd> moved(diagram.Entities.size());
                std::vector<ErEntity> entities;
                ids.clear();
                for (std::size_t i = 0; i < diagram.Entities.size(); ++i) {
                    ErEntity &entity = diagram.Entities[i];
                    const auto group = subgraphIds.find(entity.Id);
                    if (group != subgraphIds.end() && entity.Attributes.empty() && !aliased[i]) {
                        moved[i] = {group->second, true};
                    } else {
                        moved[i] = {static_cast<int>(entities.size()), false};
                        ids.emplace(entity.Id, moved[i].Index);
                        entities.push_back(std::move(entity));
                    }
                }
                diagram.Entities = std::move(entities);
                for (ErRelationship &relationship : diagram.Relationships) {
                    relationship.From = moved[at(relationship.From.Index)];
                    relationship.To = moved[at(relationship.To.Index)];
                }
            }

            /** `class`, `:::` and `style` name entities or subgraphs; other names are ignored, as in Mermaid. */
            void applyStyles() {
                const auto use = [](std::vector<std::string> &names, const std::string &name) {
                    if (names.size() < 32 && std::find(names.begin(), names.end(), name) == names.end()) {
                        names.push_back(name);
                    }
                };
                for (const auto &[id, name] : classes) {
                    if (const auto found = ids.find(id); found != ids.end()) {
                        use(diagram.Entities[at(found->second)].StyleClasses, name);
                    } else if (const auto group = subgraphIds.find(id); group != subgraphIds.end()) {
                        use(diagram.Subgraphs[at(group->second)].StyleClasses, name);
                    }
                }
                for (const auto &[id, declarations] : styles) {
                    if (const auto found = ids.find(id); found != ids.end()) {
                        diagram.Entities[at(found->second)].Styles.push_back(declarations);
                    } else if (const auto group = subgraphIds.find(id); group != subgraphIds.end()) {
                        diagram.Subgraphs[at(group->second)].Styles.push_back(declarations);
                    }
                }
            }

            ErDiagram &diagram;
            ProblemSink sink;
            std::vector<Level> open;
            std::unordered_map<std::string, int> ids;
            std::unordered_map<std::string, int> subgraphIds;
            std::vector<bool> aliased;
            std::vector<std::pair<std::string, std::string>> classes;
            std::vector<std::pair<std::string, std::string>> styles;
            bool reportedTooLarge = false;
        };
    }

    bool ErParseResult::hasErrors() const {
        return std::any_of(Problems.begin(), Problems.end(),
                           [](const Problem &problem) { return problem.Level == Severity::Error; });
    }

    ErParseResult parseErDiagram(std::string_view utf8) {
        ErParseResult result;
        readSafely(result.Problems, [&]() {
            Builder builder(result);
            if (!readStatements<L, P>(utf8, L::ER_DIAGRAM, MissingHeader, result.Problems, builder)) {
                result.OtherType = true;
            }
        });
        return result;
    }
}
