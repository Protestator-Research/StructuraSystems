/**
 * What the readers of all diagram types share.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_PARSERSUPPORT_H
#define STRUCTURASYSTEMS_MERMAID_PARSERSUPPORT_H

#include "mermaid/Parser.h"

#include <antlr4-runtime.h>

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace StructuraSystems::Mermaid {
    inline constexpr std::size_t MaximumProblems = 1000;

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

    /** @return true if the word is the header of a Mermaid diagram type that is known, whether it is drawn or not. */
    bool isKnownDiagramType(std::string_view word);

    /** Code points of the text up to the first blank. */
    int firstWordLength(const std::string &text);

    /** Problem for a statement the parser does not accept. */
    Problem syntaxProblem(const antlr4::Token &offending, const antlr4::Token &last);

    /** Place of a token, kept for problems that are only known later. */
    struct Place {
        int Line = 1;
        int Column = 0;
        int Length = 0;
    };

    Place placeOf(const antlr4::Token *token);

    /** Collects problems, at most MaximumProblems. */
    class ProblemSink {
    public:
        explicit ProblemSink(std::vector<Problem> &problems) : problems(problems) {}

        void report(Severity level, const Place &place, const std::string &message);
        void report(Severity level, const antlr4::Token *token, const std::string &message) {
            report(level, placeOf(token), message);
        }

    private:
        std::vector<Problem> &problems;
    };

    void sortProblems(std::vector<Problem> &problems);

    /** `List~List~int~~` as `List<List<int>>`. */
    std::string expandGenerics(std::string_view text);

    /** The text without the quotes of a STRING token. */
    std::string unquoted(const std::string &text);

    /**
     * Parses the statement (a list of tokens) with a fresh parser.
     * @return the tree, or nullptr after reporting the syntax error.
     */
    template<class Parser>
    class Statement {
    public:
        explicit Statement(Tokens tokens) : source(std::move(tokens)), stream(&source), parser(&stream) {
            stream.fill();
            parser.removeErrorListeners();
            parser.addErrorListener(&listener);
            parser.setErrorHandler(std::make_shared<antlr4::BailErrorStrategy>());
        }

        typename Parser::ItemContext *item(ProblemSink &sink) {
            try {
                return parser.item();
            } catch (const antlr4::ParseCancellationException &) {
                antlr4::Token *offending = listener.Offending != nullptr ? listener.Offending : parser.getCurrentToken();
                const std::vector<antlr4::Token *> all = stream.getTokens();
                const Problem problem = syntaxProblem(*offending, *all[all.size() >= 2 ? all.size() - 2 : 0]);
                sink.report(Severity::Error, Place{problem.Line, problem.Column, problem.Length}, problem.Message);
                return nullptr;
            }
        }

    private:
        antlr4::ListTokenSource source;
        antlr4::CommonTokenStream stream;
        FirstError listener;
        Parser parser;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_PARSERSUPPORT_H
