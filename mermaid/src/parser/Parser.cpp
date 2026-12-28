#include "mermaid/Parser.h"

#include "DiagramBuilder.h"
#include "ParserSupport.h"
#include "Preprocessor.h"
#include "Text.h"

#include "MermaidSequenceLexer.h"
#include "MermaidSequenceParser.h"

#include <algorithm>
#include <memory>
#include <type_traits>

namespace StructuraSystems::Mermaid {
    namespace {
        /** As syntaxProblem(), with a hint for a message without text. */
        Problem messageProblem(const antlr4::Token &offending, const antlr4::Token &last, bool hasArrow, bool hasText) {
            Problem problem = syntaxProblem(offending, last);
            if (offending.getType() == antlr4::Token::EOF && hasArrow && !hasText) {
                problem.Message = "A message needs ': text' after the receiver";
            }
            return problem;
        }

        bool isOtherThanSequence(const std::string &word) {
            return word != "sequenceDiagram" && isKnownDiagramType(word);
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
                            if (!hasArrow && isOtherThanSequence(detectDiagramType(utf8))) {
                                otherType = true;
                                return;
                            }
                        }
                        const Problem problem = messageProblem(*offending, *all[all.size() - 2], hasArrow, hasText);
                        if (result.Problems.size() < MaximumProblems) {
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
        sortProblems(result.Problems);
        return result;
    }

    bool AnyDiagram::hasErrors() const {
        return std::any_of(Problems.begin(), Problems.end(),
                           [](const Problem &problem) { return problem.Level == Severity::Error; });
    }

    namespace {
        template<class Result>
        void takeOver(AnyDiagram &any, DiagramType type, Result result) {
            if (result.OtherType) {
                any.Type = DiagramType::Other;
                return;
            }
            any.Type = type;
            any.Problems = std::move(result.Problems);
            any.Title = result.Diagram.AccTitle.empty() ? result.Diagram.Title : result.Diagram.AccTitle;
            any.Description = result.Diagram.AccDescription;
            if constexpr (std::is_same_v<Result, FlowParseResult>) {
                any.HasContent = !result.Diagram.Nodes.empty() || !result.Diagram.Subgraphs.empty();
            } else if constexpr (std::is_same_v<Result, ParseResult>) {
                any.HasContent = !result.Diagram.Participants.empty();
            } else if constexpr (std::is_same_v<Result, ClassParseResult>) {
                any.HasContent = !result.Diagram.Classes.empty() || !result.Diagram.Notes.empty()
                                 || !result.Diagram.Namespaces.empty();
            } else if constexpr (std::is_same_v<Result, ErParseResult>) {
                any.HasContent = !result.Diagram.Entities.empty() || !result.Diagram.Subgraphs.empty();
            } else {
                any.HasContent = !result.Diagram.States.empty();
            }
            any.Model = std::move(result.Diagram);
        }
    }

    AnyDiagram parseDiagram(std::string_view utf8) {
        AnyDiagram any;
        try {
            const std::string word = Text::lower(detectDiagramType(utf8));
            // A misspelled header like `classDiagramm` is still read as what it is meant to be.
            if (word.rfind("classdiagram", 0) == 0) {
                takeOver(any, DiagramType::Class, parseClassDiagram(utf8));
            } else if (word.rfind("statediagram", 0) == 0) {
                takeOver(any, DiagramType::State, parseStateDiagram(utf8));
            } else if (word == "flowchart" || word == "graph" || word == "flowchart-elk") {
                takeOver(any, DiagramType::Flowchart, parseFlowchart(utf8));
            } else if (word.rfind("erdiagram", 0) == 0) {
                takeOver(any, DiagramType::Er, parseErDiagram(utf8));
            } else {
                takeOver(any, DiagramType::Sequence, parseSequenceDiagram(utf8));
            }
        } catch (const std::exception &exception) {
            any.Problems.push_back({Severity::Error, 1, 0, 0,
                                    std::string("The diagram cannot be read: ") + exception.what()});
        }
        return any;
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
