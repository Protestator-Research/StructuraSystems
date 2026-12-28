/**
 * Builds the model of a class diagram from its statements.
 */

#include "StatementReader.h"
#include "Text.h"

#include "MermaidClassLexer.h"
#include "MermaidClassParser.h"

#include <set>
#include <unordered_map>

namespace StructuraSystems::Mermaid {
    namespace {
        using P = MermaidClassParser;

        constexpr const char *MissingHeader = "A class diagram starts with 'classDiagram'";

        /** Decodes entities and `<br/>`, and `\n` as written in notes and labels. */
        std::string decodeText(std::string_view raw) {
            std::string text = Text::decode(raw);
            for (std::size_t position = text.find("\\n"); position != std::string::npos; position = text.find("\\n", position)) {
                text.replace(position, 2, "\n");
            }
            return text;
        }

        std::string nameOf(P::NameContext *context) {
            const std::string text = context->getText();
            return context->BACKTICK() != nullptr ? unquoted(text) : text;
        }

        /** The names of a comma separated list, trimmed. */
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

        ClassMember readMember(std::string_view raw) {
            ClassMember member;
            std::string_view text = Text::trimmed(raw);
            while (!text.empty() && text.back() == ';') text = Text::trimmed(text.substr(0, text.size() - 1));
            const auto classifier = [&member](char c) {
                member.Abstract |= c == '*';
                member.Static |= c == '$';
                return c == '*' || c == '$';
            };
            if (!text.empty() && classifier(text.back())) text = Text::trimmed(text.substr(0, text.size() - 1));
            std::string rest(text);
            for (std::size_t i = 0; i + 1 < rest.size(); ++i) {
                if (rest[i] == ')' && classifier(rest[i + 1])) {
                    rest.erase(i + 1, 1);
                    break;
                }
            }
            if (!rest.empty() && std::string_view("+-#~").find(rest.front()) != std::string_view::npos) {
                member.Visibility = rest.front();
                rest = std::string(Text::trimmed(std::string_view(rest).substr(1)));
            }
            const std::size_t open = rest.find('(');
            const std::size_t close = rest.rfind(')');
            member.Method = open != std::string::npos && close != std::string::npos && close > open;
            if (member.Method) {
                std::string_view returned = Text::trimmed(std::string_view(rest).substr(close + 1));
                if (!returned.empty() && returned.front() == ':') returned = Text::trimmed(returned.substr(1));
                std::string result = rest.substr(0, close + 1);
                if (!returned.empty()) result += " : " + std::string(returned);
                rest = std::move(result);
            }
            member.Text = (member.Visibility != 0 ? std::string(1, member.Visibility) : std::string())
                          + decodeText(expandGenerics(rest));
            return member;
        }

        RelationEnd endOf(std::string_view text) {
            if (text == "<|" || text == "|>") return RelationEnd::Inheritance;
            if (text == "*") return RelationEnd::Composition;
            if (text == "o") return RelationEnd::Aggregation;
            if (text == "<" || text == ">") return RelationEnd::Arrow;
            if (text == "()") return RelationEnd::Lollipop;
            return RelationEnd::None;
        }

        class Builder {
        public:
            explicit Builder(ClassParseResult &result) : diagram(result.Diagram), sink(result.Problems) {}

            void title(const std::string &text) { diagram.Title = text; }

            void skipped(bool opensBlock) {
                if (opensBlock) push(Level::Ignored, -1, Place());
            }

            void add(P::ItemContext *item) {
                if (auto *c = dynamic_cast<P::ClassItemContext *>(item)) {
                    declaration(c->classDeclaration());
                } else if (auto *c = dynamic_cast<P::RelationItemContext *>(item)) {
                    relation(c->relation());
                } else if (auto *c = dynamic_cast<P::MemberItemContext *>(item)) {
                    const int index = classIndex(c->name(), c->generic());
                    const std::string text = c->LABEL()->getText();
                    addMember(index, std::string_view(text).substr(1), c->LABEL()->getSymbol());
                } else if (auto *c = dynamic_cast<P::BodyItemContext *>(item)) {
                    if (!open.empty() && open.back().Kind == Level::Body) {
                        addMember(open.back().Index, c->MEMBER()->getText(), c->MEMBER()->getSymbol());
                    }
                } else if (auto *c = dynamic_cast<P::AnnotationItemContext *>(item)) {
                    annotate(classIndex(c->name(), c->generic()), c->annotation()->getText());
                } else if (auto *c = dynamic_cast<P::BareItemContext *>(item)) {
                    // A name alone declares nothing, as in Mermaid.
                    if (c->style != nullptr) {
                        const int index = classIndex(c->name(0), c->generic());
                        useStyle(index, nameOf(c->style), c->style->getStart());
                    }
                } else if (auto *c = dynamic_cast<P::NamespaceItemContext *>(item)) {
                    openNamespace(c);
                } else if (dynamic_cast<P::CloseItemContext *>(item) != nullptr) {
                    if (open.empty()) {
                        sink.report(Severity::Error, item->getStart(), "'}' without an opening '{'");
                    } else {
                        open.pop_back();
                    }
                } else if (auto *c = dynamic_cast<P::NoteForItemContext *>(item)) {
                    const std::string id = nameOf(c->name());
                    const auto found = ids.find(id);
                    ClassNote note{decodeText(unquoted(c->STRING()->getText())), -1, currentNamespace()};
                    if (found != ids.end()) {
                        note.Class = found->second;
                    } else {
                        notesFor.push_back({diagram.Notes.size(), id, placeOf(c->name()->getStart())});
                    }
                    addNote(std::move(note), c->getStart());
                } else if (auto *c = dynamic_cast<P::NoteItemContext *>(item)) {
                    addNote({decodeText(unquoted(c->STRING()->getText())), -1, currentNamespace()}, c->getStart());
                } else if (auto *c = dynamic_cast<P::DirectionItemContext *>(item)) {
                    const std::string text = c->DIRECTION()->getText();
                    const std::string_view value = std::string_view(text).substr(text.size() - 2);
                    diagram.Flow = value == "BT" ? Direction::BottomToTop : value == "LR" ? Direction::LeftToRight
                            : value == "RL" ? Direction::RightToLeft : Direction::TopToBottom;
                } else if (auto *c = dynamic_cast<P::ClassDefItemContext *>(item)) {
                    if (c->STYLES() != nullptr) {
                        for (const std::string &name : splitList(c->STYLE_NAMES()->getText())) {
                            std::string &styles = diagram.StyleDefinitions[name];
                            styles += (styles.empty() ? "" : ",") + withoutSemicolon(c->STYLES()->getText());
                        }
                    } else {
                        for (const std::string &name : splitList(c->STYLE_NAMES()->getText())) {
                            diagram.StyleDefinitions[name];
                        }
                    }
                } else if (auto *c = dynamic_cast<P::StyleItemContext *>(item)) {
                    for (const std::string &name : splitList(c->STYLE_NAMES()->getText())) {
                        const int index = existing(name, c->STYLE_NAMES()->getSymbol());
                        if (index >= 0 && c->STYLES() != nullptr) {
                            diagram.Classes[static_cast<std::size_t>(index)].Styles.push_back(
                                    withoutSemicolon(c->STYLES()->getText()));
                        }
                    }
                } else if (auto *c = dynamic_cast<P::CssClassItemContext *>(item)) {
                    for (const std::string &name : splitList(unquoted(c->STRING()->getText()))) {
                        useStyle(existing(name, c->STRING()->getSymbol()), nameOf(c->name()), c->name()->getStart());
                    }
                } else if (auto *c = dynamic_cast<P::ClickItemContext *>(item)) {
                    click(c);
                } else if (auto *c = dynamic_cast<P::LinkItemContext *>(item)) {
                    const int index = existing(nameOf(c->name()), c->name()->getStart());
                    if (index >= 0) {
                        ClassNode &node = diagram.Classes[static_cast<std::size_t>(index)];
                        node.Link = unquoted(c->STRING(0)->getText());
                        if (c->STRING().size() > 1) node.Tooltip = unquoted(c->STRING(1)->getText());
                    }
                } else if (auto *c = dynamic_cast<P::CallbackItemContext *>(item)) {
                    const int index = existing(nameOf(c->name()), c->name()->getStart());
                    if (index >= 0) {
                        ClassNode &node = diagram.Classes[static_cast<std::size_t>(index)];
                        node.Callback = unquoted(c->STRING(0)->getText());
                        if (c->STRING().size() > 1) node.Tooltip = unquoted(c->STRING(1)->getText());
                    }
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
                    if (level.Kind == Level::Ignored) continue;
                    sink.report(Severity::Error, level.Start,
                                level.Kind == Level::Body ? "The '{' of this class is not closed"
                                                          : "This namespace is not closed with '}'");
                }
                for (const NoteFor &note : notesFor) {
                    const auto found = ids.find(note.Id);
                    if (found != ids.end()) {
                        diagram.Notes[note.Index].Class = found->second;
                    } else {
                        sink.report(Severity::Warning, note.Start, "There is no class '" + note.Id + "'");
                    }
                }
                for (const auto &[name, place] : usedStyles) {
                    if (diagram.StyleDefinitions.count(name) == 0 && name != "default") {
                        sink.report(Severity::Warning, place, "There is no classDef '" + name + "'");
                    }
                }
                interfaces();
            }

        private:
            struct Level {
                enum Type { Body, Namespace, Ignored };
                Type Kind = Ignored;
                int Index = -1;
                Place Start;
                int Inside = -1;  ///< Index of the innermost namespace, up to this level.
                int Depth = 0;    ///< Number of namespaces, up to this level.
            };

            /** Keeps the namespace and its depth, so that hostile nesting does not make every statement scan all blocks. */
            void push(Level::Type kind, int index, const Place &start) {
                Level level{kind, index, start};
                if (!open.empty()) {
                    level.Inside = open.back().Inside;
                    level.Depth = open.back().Depth;
                }
                if (kind == Level::Namespace) {
                    level.Inside = index;
                    ++level.Depth;
                }
                open.push_back(level);
            }

            struct NoteFor {
                std::size_t Index;
                std::string Id;
                Place Start;
            };

            int currentNamespace() const {
                return open.empty() ? -1 : open.back().Inside;
            }

            /** Index of the class, created if it is new; -1 if there are too many. */
            int classIndex(P::NameContext *name, P::GenericContext *generic) {
                const std::string id = nameOf(name);
                auto found = ids.find(id);
                if (found == ids.end()) {
                    if (diagram.Classes.size() >= static_cast<std::size_t>(MaximumNodes)) {
                        tooLarge(name->getStart());
                        return -1;
                    }
                    ClassNode node;
                    node.Id = id;
                    node.Label = id;
                    node.Line = static_cast<int>(name->getStart()->getLine());
                    diagram.Classes.push_back(std::move(node));
                    found = ids.emplace(id, static_cast<int>(diagram.Classes.size()) - 1).first;
                }
                if (generic != nullptr) {
                    ClassNode &node = diagram.Classes[static_cast<std::size_t>(found->second)];
                    node.Label = node.Id + expandGenerics(node.Id + generic->getText()).substr(node.Id.size());
                }
                return found->second;
            }

            int existing(const std::string &id, const antlr4::Token *token) {
                const auto found = ids.find(id);
                if (found != ids.end()) return found->second;
                sink.report(Severity::Warning, token, "There is no class '" + id + "'");
                return -1;
            }

            void tooLarge(const antlr4::Token *token) {
                if (reportedTooLarge) return;
                reportedTooLarge = true;
                sink.report(Severity::Warning, token, "The diagram is too large, not everything is drawn");
            }

            void useStyle(int index, const std::string &name, const antlr4::Token *token) {
                usedStyles.emplace(name, placeOf(token));
                if (index < 0) return;
                auto &classes = diagram.Classes[static_cast<std::size_t>(index)].StyleClasses;
                if (std::find(classes.begin(), classes.end(), name) == classes.end()) classes.push_back(name);
            }

            void annotate(int index, const std::string &annotation) {
                if (index < 0) return;
                const std::string text = decodeText(expandGenerics(Text::trimmed(
                        std::string_view(annotation).substr(2, annotation.size() >= 4 ? annotation.size() - 4 : 0))));
                auto &annotations = diagram.Classes[static_cast<std::size_t>(index)].Annotations;
                if (!text.empty() && std::find(annotations.begin(), annotations.end(), text) == annotations.end()) {
                    annotations.push_back(text);
                }
            }

            void addMember(int index, std::string_view raw, const antlr4::Token *token) {
                if (index < 0) return;
                const std::string_view text = Text::trimmed(raw);
                if (text.empty()) return;
                if (text.size() >= 4 && text.substr(0, 2) == "<<" && text.substr(text.size() - 2) == ">>") {
                    annotate(index, std::string(text));
                    return;
                }
                ClassNode &node = diagram.Classes[static_cast<std::size_t>(index)];
                if (node.Attributes.size() + node.Methods.size() >= static_cast<std::size_t>(MaximumMembers)) {
                    tooLarge(token);
                    return;
                }
                ClassMember member = readMember(text);
                (member.Method ? node.Methods : node.Attributes).push_back(std::move(member));
            }

            void addNote(ClassNote note, const antlr4::Token *token) {
                if (diagram.Notes.size() >= static_cast<std::size_t>(MaximumNodes)) {
                    tooLarge(token);
                    return;
                }
                diagram.Notes.push_back(std::move(note));
            }

            void declaration(P::ClassDeclarationContext *context) {
                const int index = classIndex(context->name(0), context->generic());
                if (index >= 0) {
                    ClassNode &node = diagram.Classes[static_cast<std::size_t>(index)];
                    if (currentNamespace() >= 0) node.Namespace = currentNamespace();
                    if (context->STRING() != nullptr) node.Label = decodeText(unquoted(context->STRING()->getText()));
                }
                if (context->style != nullptr) useStyle(index, nameOf(context->style), context->style->getStart());
                if (context->annotation() != nullptr) annotate(index, context->annotation()->getText());
                if (context->open != nullptr) {
                    // Even without a class (too many) the members are consumed.
                    push(Level::Body, index, placeOf(context->open));
                }
            }

            void relation(P::RelationContext *context) {
                const int from = classIndex(context->from->name(0), context->from->generic());
                const int to = classIndex(context->to->name(0), context->to->generic());
                for (auto *end : {context->from, context->to}) {
                    if (end->style != nullptr) {
                        useStyle(end == context->from ? from : to, nameOf(end->style), end->style->getStart());
                    }
                }
                if (currentNamespace() >= 0) {
                    sink.report(Severity::Warning, context->getStart(), "Relations belong outside the namespace");
                }
                if (from < 0 || to < 0) return;
                if (diagram.Relations.size() >= static_cast<std::size_t>(MaximumEdges)) {
                    tooLarge(context->getStart());
                    return;
                }
                const std::string arrow = context->RELATION()->getText();
                std::size_t line = arrow.find("--");
                if (line == std::string::npos) line = arrow.find("..");
                ClassRelation relation;
                relation.From = from;
                relation.To = to;
                relation.Line = arrow.compare(line, 2, "..") == 0 ? RelationLine::Dashed : RelationLine::Solid;
                relation.HeadAtFrom = endOf(std::string_view(arrow).substr(0, line));
                relation.HeadAtTo = endOf(std::string_view(arrow).substr(line + 2));
                if (context->fromMultiplicity != nullptr) {
                    relation.FromMultiplicity = decodeText(unquoted(context->fromMultiplicity->getText()));
                }
                if (context->toMultiplicity != nullptr) {
                    relation.ToMultiplicity = decodeText(unquoted(context->toMultiplicity->getText()));
                }
                if (context->LABEL() != nullptr) {
                    const std::string label = context->LABEL()->getText();
                    relation.Label = decodeText(expandGenerics(withoutSemicolon(std::string_view(label).substr(1))));
                }
                diagram.Relations.push_back(std::move(relation));
            }

            void openNamespace(P::NamespaceItemContext *context) {
                if (context->STRUCT_START() == nullptr) {
                    sink.report(Severity::Error, context->getStart(), "A namespace needs '{' behind its name");
                    return;
                }
                const Place start = placeOf(context->getStart());
                const int depth = open.empty() ? 0 : open.back().Depth;
                if (depth >= MaximumBlockDepth) {
                    sink.report(Severity::Error, start, "Namespaces are nested too deeply");
                    push(Level::Ignored, -1, start);
                    return;
                }
                int parent = currentNamespace();
                const std::string name = nameOf(context->name());
                std::string label = context->STRING() != nullptr ? decodeText(unquoted(context->STRING()->getText())) : "";
                // `A.B.C` is C inside B inside A.
                std::size_t from = 0;
                int segments = 0;
                while (from <= name.size() && segments < MaximumBlockDepth) {
                    const std::size_t dot = std::min(name.find('.', from), name.size());
                    const std::string segment = name.substr(from, dot - from);
                    from = dot + 1;
                    if (segment.empty()) continue;
                    ++segments;
                    const std::string id = parent < 0
                            ? segment : diagram.Namespaces[static_cast<std::size_t>(parent)].Id + "." + segment;
                    auto found = namespaces.find(id);
                    if (found == namespaces.end()) {
                        if (diagram.Namespaces.size() >= static_cast<std::size_t>(MaximumNodes)) {
                            tooLarge(context->getStart());
                            break;
                        }
                        diagram.Namespaces.push_back({id, segment, parent});
                        found = namespaces.emplace(id, static_cast<int>(diagram.Namespaces.size()) - 1).first;
                    }
                    parent = found->second;
                }
                if (!label.empty() && parent >= 0) diagram.Namespaces[static_cast<std::size_t>(parent)].Label = label;
                push(Level::Namespace, parent, start);
            }

            void click(P::ClickItemContext *context) {
                const int index = existing(nameOf(context->name()), context->name()->getStart());
                if (index < 0) return;
                ClassNode &node = diagram.Classes[static_cast<std::size_t>(index)];
                const auto strings = context->STRING();
                if (context->CALL() != nullptr) {
                    const std::string call = context->CALL()->getText();
                    node.Callback = std::string(Text::trimmed(std::string_view(call).substr(4)));
                    if (!strings.empty()) node.Tooltip = unquoted(strings[0]->getText());
                } else if (!strings.empty()) {
                    node.Link = unquoted(strings[0]->getText());
                    if (strings.size() > 1) node.Tooltip = unquoted(strings[1]->getText());
                }
            }

            /** A class that is only used at the circle of lollipops is an interface; each relation has its own circle. */
            void interfaces() {
                const std::size_t count = diagram.Classes.size();
                std::vector<int> lollipops(count, 0);
                std::vector<int> other(count, 0);
                for (const ClassRelation &relation : diagram.Relations) {
                    const bool atFrom = relation.HeadAtFrom == RelationEnd::Lollipop;
                    const bool atTo = relation.HeadAtTo == RelationEnd::Lollipop;
                    atFrom && !atTo ? ++lollipops[static_cast<std::size_t>(relation.From)]
                                    : ++other[static_cast<std::size_t>(relation.From)];
                    atTo && !atFrom ? ++lollipops[static_cast<std::size_t>(relation.To)]
                                    : ++other[static_cast<std::size_t>(relation.To)];
                }
                std::vector<char> used(count, 0);
                for (ClassRelation &relation : diagram.Relations) {
                    const bool atFrom = relation.HeadAtFrom == RelationEnd::Lollipop;
                    if (atFrom == (relation.HeadAtTo == RelationEnd::Lollipop)) continue;
                    int &end = atFrom ? relation.From : relation.To;
                    const auto index = static_cast<std::size_t>(end);
                    const ClassNode &node = diagram.Classes[index];
                    if (other[index] > 0 || !node.Attributes.empty() || !node.Methods.empty() || !node.Annotations.empty()) {
                        continue;
                    }
                    if (used[index]++ != 0) {
                        if (diagram.Classes.size() >= static_cast<std::size_t>(2 * MaximumNodes)) continue;
                        ClassNode copy = node;
                        diagram.Classes.push_back(std::move(copy));
                        end = static_cast<int>(diagram.Classes.size()) - 1;
                    }
                    diagram.Classes[static_cast<std::size_t>(end)].Interface = true;
                }
            }

            ClassDiagram &diagram;
            ProblemSink sink;
            std::unordered_map<std::string, int> ids;
            std::unordered_map<std::string, int> namespaces;
            std::vector<Level> open;
            std::vector<NoteFor> notesFor;
            std::map<std::string, Place> usedStyles;
            bool reportedTooLarge = false;
        };
    }

    bool ClassParseResult::hasErrors() const {
        return std::any_of(Problems.begin(), Problems.end(),
                           [](const Problem &problem) { return problem.Level == Severity::Error; });
    }

    ClassParseResult parseClassDiagram(std::string_view utf8) {
        ClassParseResult result;
        readSafely(result.Problems, [&]() {
            Builder builder(result);
            if (!readStatements<MermaidClassLexer, MermaidClassParser>(utf8, MermaidClassLexer::CLASS_DIAGRAM,
                                                                        MissingHeader, result.Problems, builder)) {
                result.Diagram = ClassDiagram();
                result.OtherType = true;
            }
        });
        return result;
    }
}
