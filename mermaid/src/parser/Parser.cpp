#include "mermaid/Parser.h"

#include "DiagramBuilder.h"
#include "Preprocessor.h"

#include "MermaidSequenceLexer.h"
#include "MermaidSequenceParser.h"

#include <algorithm>
#include <memory>

namespace StructuraSystems::Mermaid {
    namespace {
        /** Remembers the token of the first syntax error instead of printing it. */
        class FirstError : public antlr4::BaseErrorListener {
        public:
            antlr4::Token *Offending = nullptr;

            void syntaxError(antlr4::Recognizer *, antlr4::Token *offendingSymbol, size_t, size_t, const std::string &,
                             std::exception_ptr) override {
                if (Offending == nullptr) {
                    Offending = offendingSymbol;
                }
            }
        };

        using Tokens = std::vector<std::unique_ptr<antlr4::Token>>;

        /** First words of the other diagram types of Mermaid. */
        bool isOtherDiagramType(const std::string &word) {
            static constexpr std::string_view types[] = {
                "flowchart", "flowchart-elk", "graph", "classDiagram", "classDiagram-v2", "stateDiagram",
                "stateDiagram-v2", "erDiagram", "gantt", "pie", "journey", "gitGraph", "mindmap", "timeline",
                "quadrantChart", "requirementDiagram", "requirement", "C4Context", "C4Container", "C4Component",
                "C4Dynamic", "C4Deployment", "sankey", "sankey-beta", "xychart", "xychart-beta", "block",
                "block-beta", "packet", "packet-beta", "kanban", "architecture", "architecture-beta", "radar-beta",
                "treemap", "treemap-beta", "zenuml", "info"
            };
            return std::find(std::begin(types), std::end(types), word) != std::end(types);
        }

        /** Code points of the text up to the first blank. */
        int firstWordLength(const std::string &text) {
            int length = 0;
            for (const char c : text) {
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') break;
                length += (static_cast<unsigned char>(c) & 0xC0) != 0x80;
            }
            return length;
        }

        /** Problem for a statement the parser does not accept. */
        Problem syntaxProblem(const antlr4::Token &offending, const antlr4::Token &last, bool hasArrow, bool hasText) {
            Problem problem;
            const bool atEnd = offending.getType() == antlr4::Token::EOF;
            const antlr4::Token &token = atEnd ? last : offending;
            const int length = static_cast<int>(token.getStopIndex() + 1 - token.getStartIndex());
            problem.Line = static_cast<int>(token.getLine());
            problem.Column = static_cast<int>(token.getCharPositionInLine());
            problem.Length = length;
            const std::string text = const_cast<antlr4::Token &>(token).getText();
            if (atEnd && hasArrow && !hasText) {
                problem.Message = "A message needs ': text' after the receiver";
                problem.Column += length;
                problem.Length = 1;
            } else if (atEnd) {
                problem.Message = "The statement is not complete";
                problem.Column += length;
                problem.Length = 1;
            } else if (text.size() > 40) {
                problem.Message = "This is not understood here";
            } else {
                problem.Message = "Unexpected '" + text + "'";
            }
            return problem;
        }

        void parseInto(std::string_view utf8, ParseResult &result) {
            PreprocessedText prepared = preprocess(utf8);
            result.Problems = std::move(prepared.Problems);
            result.Diagram.Title = prepared.Title;

            antlr4::ANTLRInputStream input(toUtf8(prepared.Text));
            MermaidSequenceLexer lexer(&input);
            lexer.removeErrorListeners();
            Tokens tokens = lexer.getAllTokens();

            DiagramBuilder builder(result);
            builder.setDefaultWrap(prepared.Wrap);
            bool any = false;
            bool otherType = false;  // the text is another kind of diagram: nothing else is reported
            Tokens statement;
            const auto finishStatement = [&]() {
                if (statement.empty() || otherType) return;
                const bool first = !any;
                any = true;
                antlr4::ListTokenSource source(std::move(statement));
                statement = Tokens();
                antlr4::CommonTokenStream stream(&source);
                stream.fill();
                MermaidSequenceParser parser(&stream);
                parser.removeErrorListeners();
                FirstError listener;
                parser.addErrorListener(&listener);
                parser.setErrorHandler(std::make_shared<antlr4::BailErrorStrategy>());
                const bool headerMissing = first && stream.LA(1) != MermaidSequenceLexer::SEQUENCE_DIAGRAM;
                antlr4::Token *start = stream.LT(1);
                const int startLength = headerMissing ? firstWordLength(start->getText()) : 0;
                while (stream.LA(1) != antlr4::Token::EOF) {
                    const std::size_t before = stream.index();
                    try {
                        MermaidSequenceParser::ItemContext *item = parser.item();
                        if (headerMissing) builder.reportMissingHeader(start, startLength);
                        builder.add(item);
                    } catch (const antlr4::ParseCancellationException &) {
                        antlr4::Token *offending = listener.Offending != nullptr ? listener.Offending
                                                                                : parser.getCurrentToken();
                        const std::vector<antlr4::Token *> all = stream.getTokens();
                        bool hasArrow = false;
                        bool hasText = false;
                        for (const antlr4::Token *token : all) {
                            const std::size_t type = token->getType();
                            hasArrow |= type >= MermaidSequenceLexer::SOLID_ARROW
                                        && type <= MermaidSequenceLexer::STICK_ARROW_BOTTOM_REVERSE;
                            hasText |= type == MermaidSequenceLexer::TXT;
                        }
                        if (headerMissing) {
                            builder.reportMissingHeader(start, startLength);
                            // With an arrow it is a broken message of a participant that is called like a type.
                            if (!hasArrow && isOtherDiagramType(detectDiagramType(utf8))) {
                                otherType = true;
                                return;
                            }
                        }
                        const Problem problem = syntaxProblem(*offending, *all[all.size() - 2], hasArrow, hasText);
                        if (result.Problems.size() < 1000) {
                            result.Problems.push_back(problem);
                        }
                        return;
                    }
                    if (stream.index() == before) {
                        return;  // no progress: never loop
                    }
                }
            };
            for (auto &token : tokens) {
                if (token->getType() == MermaidSequenceLexer::NEWLINE || token->getType() == MermaidSequenceLexer::SEMI) {
                    finishStatement();
                } else {
                    statement.push_back(std::move(token));
                }
            }
            finishStatement();
            if (otherType) {
                // Only the missing header: everything else would be a consequence of the other type.
                const auto header = std::find_if(result.Problems.begin(), result.Problems.end(), [](const Problem &p) {
                    return p.Message == MissingHeaderMessage;
                });
                if (header != result.Problems.end()) {
                    const Problem only = *header;
                    result.Problems.assign(1, only);
                    result.Diagram = Diagram();
                    result.OtherType = true;
                    return;
                }
            }
            builder.finish();
            if (!any) {
                result.Problems.push_back({Severity::Error, 1, 0, 0, MissingHeaderMessage});
            }
        }

        bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v'; }
    }

    bool ParseResult::hasErrors() const {
        return std::any_of(Problems.begin(), Problems.end(),
                           [](const Problem &problem) { return problem.Level == Severity::Error; });
    }

    ParseResult parseSequenceDiagram(std::string_view utf8) {
        ParseResult result;
        try {
            parseInto(utf8, result);
        } catch (const std::exception &exception) {
            result.Problems.push_back({Severity::Error, 1, 0, 0,
                                       std::string("The diagram cannot be read: ") + exception.what()});
        } catch (...) {
            result.Problems.push_back({Severity::Error, 1, 0, 0, "The diagram cannot be read"});
        }
        std::stable_sort(result.Problems.begin(), result.Problems.end(), [](const Problem &a, const Problem &b) {
            return a.Line != b.Line ? a.Line < b.Line : a.Column < b.Column;
        });
        return result;
    }

    std::string detectDiagramType(std::string_view utf8) {
        if (utf8.substr(0, 3) == "\xEF\xBB\xBF") {
            utf8.remove_prefix(3);
        }
        std::size_t i = 0;
        const auto skipSpaces = [&]() {
            while (i < utf8.size() && isSpace(utf8[i])) ++i;
        };
        const auto nextLine = [&]() {
            while (i < utf8.size() && utf8[i] != '\n' && utf8[i] != '\r') ++i;
        };
        skipSpaces();
        if (utf8.substr(i, 3) == "---") {
            // Front matter: skip up to the line that closes it.
            for (nextLine(); i < utf8.size(); nextLine()) {
                skipSpaces();
                if (utf8.substr(i, 3) == "---") {
                    nextLine();
                    break;
                }
            }
        }
        while (true) {
            skipSpaces();
            if (utf8.substr(i, 3) == "%%{") {
                const std::size_t close = utf8.find("}%%", i + 3);
                if (close == std::string_view::npos) return {};
                i = close + 3;
            } else if (utf8.substr(i, 2) == "%%") {
                nextLine();
            } else {
                break;
            }
        }
        const std::size_t start = i;
        while (i < utf8.size() && ((utf8[i] >= 'a' && utf8[i] <= 'z') || (utf8[i] >= 'A' && utf8[i] <= 'Z')
                                   || (utf8[i] >= '0' && utf8[i] <= '9') || utf8[i] == '-' || utf8[i] == '_')) {
            ++i;
        }
        std::string word(utf8.substr(start, i - start));
        std::string lower = word;
        for (char &c : lower) {
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        }
        return lower == "sequencediagram" ? std::string("sequenceDiagram") : word;
    }
}
