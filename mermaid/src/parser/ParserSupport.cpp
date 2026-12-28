#include "ParserSupport.h"

#include "Text.h"

#include <cctype>

namespace StructuraSystems::Mermaid {
    namespace {
        bool isWordByte(char c) {
            const auto u = static_cast<unsigned char>(c);
            return u >= 0x80 || std::isalnum(u) != 0 || c == '_';
        }
    }

    bool isKnownDiagramType(std::string_view word) {
        static constexpr std::string_view types[] = {
            "abnf", "agentflow", "architecture", "block", "c4", "c4component", "c4container", "c4context",
            "c4deployment", "c4dynamic", "classdiagram", "cynefin", "ebnf", "er", "erdiagram", "eventmodeling",
            "flowchart", "flowchart-elk", "gantt", "gitgraph", "graph", "info", "ishikawa", "journey", "json", "kanban",
            "mindmap", "packet", "peg", "pie", "quadrant", "quadrantchart", "radar", "railroad", "railroad-abnf",
            "railroad-ebnf", "railroad-peg", "requirement", "requirementdiagram", "sankey", "sequencediagram",
            "statediagram", "swimlane", "timeline", "treemap", "treeview", "usecase", "usecasediagram", "venn",
            "wardley", "xychart", "yaml", "zenuml"
        };
        std::string lower = Text::lower(word);
        const auto endsWith = [&](std::string_view suffix) {
            return lower.size() > suffix.size() && lower.compare(lower.size() - suffix.size(), suffix.size(), suffix) == 0;
        };
        if (endsWith("-beta")) {
            lower.resize(lower.size() - 5);
        } else if (endsWith("-v2")) {
            lower.resize(lower.size() - 3);
        }
        for (const std::string_view type : types) {
            if (lower == type) return true;
        }
        return false;
    }

    int firstWordLength(const std::string &text) {
        int length = 0;
        for (const char c : text) {
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') break;
            length += (static_cast<unsigned char>(c) & 0xC0) != 0x80;
        }
        return length;
    }

    Place placeOf(const antlr4::Token *token) {
        Place place;
        place.Line = static_cast<int>(token->getLine());
        place.Column = static_cast<int>(token->getCharPositionInLine());
        const std::size_t start = token->getStartIndex();
        const std::size_t stop = token->getStopIndex();
        place.Length = stop != static_cast<std::size_t>(-1) && stop >= start ? static_cast<int>(stop - start + 1) : 1;
        return place;
    }

    Problem syntaxProblem(const antlr4::Token &offending, const antlr4::Token &last) {
        Problem problem;
        const bool atEnd = offending.getType() == antlr4::Token::EOF;
        const antlr4::Token &token = atEnd ? last : offending;
        const Place place = placeOf(&token);
        problem.Line = place.Line;
        problem.Column = place.Column;
        problem.Length = place.Length;
        const std::string text = const_cast<antlr4::Token &>(token).getText();
        if (atEnd) {
            problem.Message = "The statement is not complete";
            problem.Column += place.Length;
            problem.Length = 1;
        } else if (text == "\"" || text == "`" || text == "~") {
            problem.Message = "A '" + text + "' is not closed";
        } else if (text.size() > 40 || text.find('\n') != std::string::npos) {
            problem.Message = "This is not understood here";
        } else {
            problem.Message = "Unexpected '" + text + "'";
        }
        return problem;
    }

    void ProblemSink::report(Severity level, const Place &place, const std::string &message) {
        if (problems.size() < MaximumProblems) {
            problems.push_back({level, place.Line, place.Column, place.Length, message});
        } else if (problems.size() == MaximumProblems) {
            problems.push_back({Severity::Error, place.Line, place.Column, 0, "Too many problems"});
        }
    }

    void sortProblems(std::vector<Problem> &problems) {
        std::stable_sort(problems.begin(), problems.end(), [](const Problem &a, const Problem &b) {
            return a.Line != b.Line ? a.Line < b.Line : a.Column < b.Column;
        });
    }

    std::string expandGenerics(std::string_view text) {
        std::string result;
        result.reserve(text.size());
        int depth = 0;
        for (std::size_t i = 0; i < text.size(); ++i) {
            if (text[i] != '~') {
                result += text[i];
                continue;
            }
            const bool wordBefore = i > 0 && isWordByte(text[i - 1]);
            const bool wordAfter = i + 1 < text.size() && isWordByte(text[i + 1]);
            if (wordBefore && wordAfter) {
                result += '<';
                ++depth;
            } else if (depth > 0) {
                result += '>';
                --depth;
            } else {
                result += '~';
            }
        }
        return result;
    }

    std::string unquoted(const std::string &text) {
        return text.size() >= 2 ? text.substr(1, text.size() - 2) : std::string();
    }
}
