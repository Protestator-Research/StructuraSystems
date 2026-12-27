#include "MermaidLexerBase.h"

#include "MermaidSequenceLexer.h"

namespace StructuraSystems::Mermaid {
    namespace {
        bool isDigit(char32_t c) { return c >= U'0' && c <= U'9'; }

        bool isWordCharacter(char32_t c) {
            return isDigit(c) || (c >= U'a' && c <= U'z') || (c >= U'A' && c <= U'Z') || c == U'_';
        }

        bool isBlank(char32_t c) {
            return c == U' ' || c == U'\t' || c == U'\r' || c == U'\f' || c == U'\v' || c == 0xA0;
        }
    }

    char32_t MermaidLexerBase::peek(std::size_t offset) {
        const std::ptrdiff_t position = origin + static_cast<std::ptrdiff_t>(offset);
        // LA(1) is the next character, LA(-1) the one just read.
        const std::size_t value = _input->LA(position >= 0 ? position + 1 : position);
        if (value == antlr4::IntStream::EOF) {
            return 0;
        }
        const auto c = static_cast<char32_t>(value);
        return (c >= U'A' && c <= U'Z') ? c + (U'a' - U'A') : c;
    }

    void MermaidLexerBase::lookFromTokenStart() {
        origin = static_cast<std::ptrdiff_t>(tokenStartCharIndex) - static_cast<std::ptrdiff_t>(_input->index());
    }

    bool MermaidLexerBase::startsWith(std::size_t offset, std::string_view word) {
        for (std::size_t i = 0; i < word.size(); ++i) {
            if (peek(offset + i) != static_cast<char32_t>(word[i])) {
                return false;
            }
        }
        return true;
    }

    bool MermaidLexerBase::keywordAt(std::size_t offset, std::string_view word) {
        return startsWith(offset, word) && !isWordCharacter(peek(offset + word.size()));
    }

    std::size_t MermaidLexerBase::skipBlanks(std::size_t offset) {
        while (isBlank(peek(offset))) {
            ++offset;
        }
        return offset;
    }

    bool MermaidLexerBase::entityAt(std::size_t offset, std::size_t &length) {
        if (peek(offset) != U'#') {
            return false;
        }
        std::size_t i = offset + 1;
        while (isWordCharacter(peek(i))) {
            ++i;
        }
        if (i == offset + 1 || peek(i) != U';') {
            return false;
        }
        length = i + 1 - offset;
        return true;
    }

    bool MermaidLexerBase::asAt(std::size_t offset) {
        const std::size_t word = skipBlanks(offset);
        if (word == offset || !startsWith(word, "as")) {
            return false;
        }
        const char32_t after = peek(word + 2);
        return isBlank(after) || after == U'\n' || after == 0;
    }

    bool MermaidLexerBase::configAt(std::size_t offset) {
        return startsWith(skipBlanks(offset), "@{");
    }

    bool MermaidLexerBase::menuTargetAt(std::size_t offset) {
        const std::size_t target = skipBlanks(offset);
        if (target == offset) {
            return false;
        }
        const char32_t c = peek(target);
        static constexpr std::u32string_view excluded = U"/\\+()<>:\n,;-";
        return c != 0 && excluded.find(c) == std::u32string_view::npos;
    }

    bool MermaidLexerBase::numberAt(std::size_t offset) {
        std::size_t i = offset;
        while (isDigit(peek(i))) {
            ++i;
        }
        const bool integral = i > offset;
        if (peek(i) == U'.' && isDigit(peek(i + 1))) {
            i += isDigit(peek(i + 2)) ? 3 : 2;
        } else if (!integral) {
            return false;
        }
        const char32_t after = peek(i);
        return after == U' ' || after == U'\n';
    }

    bool MermaidLexerBase::boundary() {
        return !isWordCharacter(peek(0));
    }

    bool MermaidLexerBase::keywordAtTokenStart() {
        lookFromTokenStart();
        const bool result = keywordHere();
        origin = 0;
        return result;
    }

    bool MermaidLexerBase::keywordHere() {
        const char32_t first = peek(0);
        std::size_t length = 0;
        if (first == U'#') {
            return !entityAt(0, length);
        }
        if (first == U'%') {
            return peek(1) != U'{';
        }
        if (isBlank(first)) {
            return true;
        }
        if (isDigit(first) || first == U'.') {
            return numberAt(0);
        }
        static constexpr std::string_view words[] = {
            "box", "participant", "actor", "create", "destroy", "loop", "rect", "opt", "alt", "else", "par",
            "par_over", "and", "critical", "option", "break", "end", "left of", "right of", "over", "note", "activate",
            "deactivate", "sequencediagram", "autonumber", "off"
        };
        for (const std::string_view word : words) {
            if (keywordAt(0, word)) {
                return true;
            }
        }
        static constexpr std::string_view menuWords[] = {"links", "link", "properties", "details"};
        for (const std::string_view word : menuWords) {
            if (startsWith(0, word) && menuTargetAt(word.size())) {
                return true;
            }
        }
        if (startsWith(0, "title")) {
            // `title x` or `title: x` with at least one character of text.
            const std::size_t blank = peek(5) == U':' ? 6 : 5;
            const char32_t c = peek(blank + 1);
            return (peek(blank) == U' ' || peek(blank) == U'\t') && c != 0 && c != U'\n' && c != U';'
                   && (c != U'#' || entityAt(blank + 1, length));
        }
        if (startsWith(0, "acctitle")) {
            return peek(skipBlanks(8)) == U':';
        }
        if (startsWith(0, "accdescr")) {
            const std::size_t next = skipBlanks(8);
            // `accDescr {` may have the brace on a following line.
            std::size_t brace = next;
            while (peek(brace) == U'\n' || isBlank(peek(brace))) {
                ++brace;
            }
            return peek(next) == U':' || peek(brace) == U'{';
        }
        return false;
    }

    bool MermaidLexerBase::arrowAtLast() {
        origin = -1;
        const char32_t first = peek(0);
        if (first != U'-' && first != U'/' && first != U'\\' && first != U'(') {
            origin = 0;
            return false;
        }
        // The list of the reference grammar: note that `--`, `-\` and `-/` end a name as well.
        static constexpr std::string_view arrows[] = {
            "-x", "-)", "-|\\", "-\\", "-/", "-|/", "/|-", "\\|-", "//-", "\\\\-", "--", "()"
        };
        for (const std::string_view arrow : arrows) {
            if (startsWith(0, arrow)) {
                origin = 0;
                return true;
            }
        }
        origin = 0;
        return false;
    }

    bool MermaidLexerBase::hashCommentFollows() {
        // The '#' is consumed already: an entity has word characters and a ';' next.
        std::size_t i = 0;
        while (isWordCharacter(peek(i))) {
            ++i;
        }
        return i == 0 || peek(i) != U';';
    }

    bool MermaidLexerBase::percentCommentFollows() {
        return peek(0) != U'{';
    }

    bool MermaidLexerBase::blankFollows() {
        const char32_t c = peek(0);
        return c == U' ' || c == U'\n';
    }

    bool MermaidLexerBase::menuTargetFollows() {
        return menuTargetAt(0);
    }

    bool MermaidLexerBase::asFollows() {
        return asAt(0);
    }

    bool MermaidLexerBase::configFollows() {
        return configAt(0);
    }

    bool MermaidLexerBase::shortNameAtTokenStart() {
        lookFromTokenStart();
        static constexpr std::u32string_view stop = U"<>:\n,;@";
        std::size_t i = 0;
        while (true) {
            std::size_t length = 0;
            if (entityAt(i, length)) {
                i += length;
                continue;
            }
            const char32_t c = peek(i);
            if (c == 0 || isBlank(c) || stop.find(c) != std::u32string_view::npos) {
                break;
            }
            ++i;
        }
        const bool result = i > 0 && (asAt(i) || configAt(i));
        origin = 0;
        return result;
    }

    bool MermaidLexerBase::hexColorFollows() {
        std::size_t i = 0;
        while (isDigit(peek(i)) || (peek(i) >= U'a' && peek(i) <= U'f')) {
            ++i;
        }
        const char32_t after = peek(i);
        return (i == 3 || i == 4 || i == 6 || i == 8) && (after == 0 || after == U'\n' || isBlank(after));
    }

    bool MermaidLexerBase::hashInName() {
        static constexpr std::u32string_view stop = U"<>:,@";
        for (std::size_t i = 0;; ++i) {
            const char32_t c = peek(i);
            if (c == 0 || c == U'\n' || c == U';' || c == U'#') {
                return true;
            }
            if (stop.find(c) != std::u32string_view::npos) {
                return false;
            }
        }
    }

    void MermaidLexerBase::afterArrow() {
        std::size_t i = 0;
        while (isBlank(peek(i))) {
            ++i;
        }
        if (peek(i) == U'-' || peek(i) == U'+') {
            pushMode(MermaidSequenceLexer::ARROW_END);
        }
    }
}
