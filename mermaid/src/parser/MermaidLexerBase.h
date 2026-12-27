/**
 * Base class of the generated lexer: the lookaheads of the sequence diagram grammar.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_MERMAIDLEXERBASE_H
#define STRUCTURASYSTEMS_MERMAID_MERMAIDLEXERBASE_H

#include <antlr4-runtime.h>

#include <cstddef>

#include <string_view>

namespace StructuraSystems::Mermaid {
    /** Semantic predicates of MermaidSequenceLexer.g4. They only look ahead, they never consume input. */
    class MermaidLexerBase : public antlr4::Lexer {
    public:
        explicit MermaidLexerBase(antlr4::CharStream *input) : antlr4::Lexer(input) {}

    protected:
        /** @return true if the next character does not continue a word (the `\b` of the reference grammar). */
        bool boundary();
        /**
         * @return true if a keyword, comment or number starts where the current token started, so it is no participant
         * name.
         */
        bool keywordAtTokenStart();
        /** @return true if an arrow or `()` starts with the character just read (which ends a participant name). */
        bool arrowAtLast();
        /** @return true if the `#` just read starts a comment (it is no `#name;` entity). */
        bool hashCommentFollows();
        /** @return true if the `%` just read starts a comment. */
        bool percentCommentFollows();
        /** @return true if a space or line break follows. */
        bool blankFollows();
        /** @return true after `links` and similar keywords if a participant name follows. */
        bool menuTargetFollows();
        /** @return true if blanks, `as` and a blank follow. */
        bool asFollows();
        /** @return true if optional blanks and `@{` follow. */
        bool configFollows();
        /** @return true if the word at the token start is followed by `as` or `@{`, so it alone is the participant id. */
        bool shortNameAtTokenStart();
        /** @return true if the `#` just read starts a colour of 3, 4, 6 or 8 hex digits. */
        bool hexColorFollows();
        /**
         * @return true if the `#` just read belongs to a participant id: a comment that contains `:`, `,`, `<`, `>`
         * or `@` ends the id in front of it.
         */
        bool hashInName();
        /** After an arrow: `+` and `-` are read as activation shortcuts, not as the start of an arrow. */
        void afterArrow();

    private:
        /**
         * Character at the offset from `origin` (relative to the next one), lower case for ASCII, 0 outside the text.
         */
        char32_t peek(std::size_t offset);
        /** Moves the origin of peek() to the start of the current token. */
        void lookFromTokenStart();
        bool startsWith(std::size_t offset, std::string_view word);
        bool keywordAt(std::size_t offset, std::string_view word);
        std::size_t skipBlanks(std::size_t offset);
        bool entityAt(std::size_t offset, std::size_t &length);
        bool asAt(std::size_t offset);
        bool configAt(std::size_t offset);
        bool menuTargetAt(std::size_t offset);
        bool numberAt(std::size_t offset);
        bool keywordHere();

        std::ptrdiff_t origin = 0;  ///< Offset of position 0 of peek() from the next character.
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_MERMAIDLEXERBASE_H
