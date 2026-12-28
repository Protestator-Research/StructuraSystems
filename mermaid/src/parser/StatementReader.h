/**
 * The common frame of the class and state diagram readers: preprocessing, lexing, cutting the tokens into statements
 * and the handling of a missing header.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_STATEMENTREADER_H
#define STRUCTURASYSTEMS_MERMAID_STATEMENTREADER_H

#include "ParserSupport.h"
#include "Preprocessor.h"

#include <exception>
#include <string>

namespace StructuraSystems::Mermaid {
    /**
     * Reads the statements of a diagram into the builder, which offers
     * `add(ItemContext *, ProblemSink &)`, `skipped(bool opensBlock)` for statements that could not be read,
     * `finish()` and `title(std::string)`.
     *
     * A statement ends at a line break, behind '{' and before '}'.
     *
     * @param header token type of the diagram header.
     * @return false if the text is another kind of diagram: the only problem is then the missing header.
     */
    template<class Lexer, class Parser, class Builder>
    bool readStatements(std::string_view utf8, std::size_t header, const char *missingHeader,
                        std::vector<Problem> &problems, Builder &builder) {
        PreprocessedText prepared = preprocess(utf8);
        problems = std::move(prepared.Problems);
        builder.title(prepared.Title);

        antlr4::ANTLRInputStream input(toUtf8(prepared.Text));
        Lexer lexer(&input);
        lexer.removeErrorListeners();
        Tokens tokens = lexer.getAllTokens();

        ProblemSink sink(problems);
        Tokens statement;
        bool first = true;
        bool headerSeen = false;
        bool otherType = false;
        const auto finishStatement = [&]() {
            if (statement.empty() || otherType) return;
            antlr4::Token *start = statement.front().get();
            const bool isHeader = start->getType() == header;
            bool opensBlock = statement.back()->getType() == Lexer::STRUCT_START;
            // Languages whose blocks begin with a keyword instead of ending with a brace.
            if constexpr (requires { Builder::BlockKeyword; }) {
                opensBlock = start->getType() == Builder::BlockKeyword;
            }
            if (first && !isHeader) {
                Place place = placeOf(start);
                place.Length = firstWordLength(start->getText());
                const std::string word = detectDiagramType(utf8);
                if (isKnownDiagramType(word) && statement.size() < 3) {
                    otherType = true;
                    problems.assign(1, {Severity::Error, place.Line, place.Column, place.Length, missingHeader});
                    return;
                }
                sink.report(Severity::Error, place, missingHeader);
            }
            if (isHeader) {
                if (headerSeen) sink.report(Severity::Error, start, "The header is only allowed once, at the start");
                headerSeen = true;
            }
            first = false;
            Statement<Parser> parsed(std::move(statement));
            statement = Tokens();
            auto *item = parsed.item(sink);
            if (item != nullptr) {
                builder.add(item);
            } else {
                builder.skipped(opensBlock);
            }
        };
        for (auto &token : tokens) {
            const std::size_t type = token->getType();
            if (type == Lexer::NEWLINE) {
                finishStatement();
            } else if (type == Lexer::STRUCT_STOP) {
                finishStatement();
                statement.clear();
                statement.push_back(std::move(token));
                finishStatement();
            } else {
                statement.push_back(std::move(token));
                if (type == Lexer::STRUCT_START) finishStatement();
            }
            if (otherType) return false;
        }
        finishStatement();
        if (otherType) return false;
        builder.finish();
        if (first) {
            sink.report(Severity::Error, Place{1, 0, 0}, missingHeader);
        }
        return true;
    }

    /** Runs a reader; an exception becomes a problem. */
    template<class Read>
    void readSafely(std::vector<Problem> &problems, Read &&read) {
        try {
            read();
        } catch (const std::exception &exception) {
            problems.push_back({Severity::Error, 1, 0, 0,
                                std::string("The diagram cannot be read: ") + exception.what()});
        } catch (...) {
            problems.push_back({Severity::Error, 1, 0, 0, "The diagram cannot be read"});
        }
        sortProblems(problems);
    }
}

#endif //STRUCTURASYSTEMS_MERMAID_STATEMENTREADER_H
