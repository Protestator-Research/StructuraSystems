/*
 * Lexer of Mermaid entity relationship diagrams.
 *
 * Derived from the entity relationship diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * Keywords ignore the case. Lines end statements, but several statements may stand on one line. The attributes between
 * braces have their own mode. Preprocessing (front matter, directives, comment lines) happens before the lexer.
 */
lexer grammar MermaidErLexer;

options { caseInsensitive = true; }

// STRUCT_START and STRUCT_STOP are not produced: the common statement reader knows them.
// MD_PARENT is told apart from a name in emit().
tokens { NEWLINE, STRUCT_START, STRUCT_STOP, INVALID, ATTRIBUTE_WORD, MD_PARENT }

// No rule of the default and block modes has a semantic predicate: predicates that can be reached at the start of a
// token keep ANTLR from caching the automaton, which makes the lexer many times slower. Instead, names and attribute
// words are matched greedily, and emit() shortens them and changes their type where the context says so.
@lexer::members {
    /** A line of the attributes ended: go on with them, or end the statement if the block is not closed. */
    void blockLine() {
        if (blockContinues()) {
            skip();
        } else {
            type = NEWLINE;
            popMode();
        }
    }

    /**
     * Do the attributes go on behind this line break? A line with a '{' or a ':' outside of quotes and generics is a
     * new entity or a relationship: then the block is not closed and ends here, so that the rest is still read.
     */
    bool blockContinues() {
        size_t quote = 0;
        for (ssize_t offset = 1;; ++offset) {
            const size_t c = _input->LA(offset);
            if (c == antlr4::IntStream::EOF || c == '\n') return true;
            if (quote != 0) {
                if (c == quote) quote = 0;
            } else if (c == '"' || c == '`' || c == '~') {
                quote = c;
            } else if (c == '{' || c == ':') {
                return false;
            }
        }
    }

    antlr4::Token *emit() override {
        if (type == NAME) {
            adjustName();
        } else if (type == ATTRIBUTE_WORD) {
            adjustAttributeWord();
        }
        return antlr4::Lexer::emit();
    }

    /** The character of the token at the offset, in lower case if it is a letter; 0 behind the token. */
    size_t tokenChar(size_t offset) {
        const size_t index = _input->index();
        if (tokenStartCharIndex + offset >= index) return 0;
        _input->seek(tokenStartCharIndex + offset);
        const size_t c = _input->LA(1);
        _input->seek(index);
        return c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c;
    }

    /** Ends the token behind its first characters; none of them is a line break. */
    void shorten(size_t length) {
        _input->seek(tokenStartCharIndex + length);
        setCharPositionInLine(tokenStartCharPositionInLine + length);
        hitEOF = false;  // set before emit() if the longer token ended the text
    }

    /** Does a relationship line (`--`, `..`, `.-`, `-.`) start at the offset of the token? */
    bool lineAt(size_t offset) {
        const size_t index = _input->index();
        _input->seek(tokenStartCharIndex + offset);
        const bool line = lineAhead();
        _input->seek(index);
        return line;
    }

    bool lineAhead() {
        const size_t a = _input->LA(1);
        const size_t b = _input->LA(2);
        return (a == '-' || a == '.') && (b == '-' || b == '.');
    }

    /** `u`, `1`, `one` and `many` are not names in front of a relationship line, `u` and `1` also elsewhere. */
    void adjustName() {
        const size_t first = tokenChar(0);
        if (first == '1' || first == 'u') {
            const bool alone = _input->index() == tokenStartCharIndex + 1;
            if (!alone && !lineAt(1)) return;
            if (!alone) shorten(1);
            if (first == '1') {
                if (oneIsCardinality()) type = ONLY_ONE;
            } else {
                const size_t next = _input->LA(1);
                if (next == '.' || next == '-' || next == '|') type = MD_PARENT;
            }
        } else if (first == 'o' && tokenChar(1) == 'n' && tokenChar(2) == 'e' && lineAt(3)) {
            shorten(3);
            type = ONLY_ONE;
        } else if (first == 'm' && tokenChar(1) == 'a' && tokenChar(2) == 'n' && tokenChar(3) == 'y' && lineAt(4)) {
            shorten(4);
            type = ZERO_OR_MORE;
        }
    }

    /** Is the `1` just read a cardinality: in front of a name, a number or a line? */
    bool oneIsCardinality() {
        if (lineAhead()) return true;
        ssize_t offset = 1;
        while (_input->LA(offset) == ' ' || _input->LA(offset) == '\t') ++offset;
        const size_t c = _input->LA(offset);
        return offset > 1 && ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'
                              || c == '"' || c == '\'');
    }

    /** `PK,` is a key and a comma, not a word. A word with generics keeps its commas. */
    void adjustAttributeWord() {
        const size_t first = tokenChar(0);
        if ((first != 'p' && first != 'f' && first != 'u') || tokenChar(1) != 'k' || tokenChar(2) != ',') return;
        for (size_t i = 3; tokenChar(i) != 0; ++i) {
            if (tokenChar(i) == '~') return;
        }
        shorten(2);
        type = ATTRIBUTE_KEY;
    }
}

fragment BLANK : [ \t\r\f\u000B\u00A0\u2028\u2029\uFEFF] ;
// Letters, digits, '_', '-', '*', '.' and everything outside ASCII.
fragment NAME_CHAR : [a-z0-9_*.\u0080-\u{10FFFF}] | '-' ;
// A name does not begin like a relationship line.
fragment NAME_START : [a-z0-9_*\u0080-\u{10FFFF}] | [-.] [a-z0-9_*\u0080-\u{10FFFF}] ;

NEWLINE_DEFAULT : '\n'+ -> type(NEWLINE) ;
WS              : BLANK+ -> skip ;
SEMI            : ';' ;
PERCENT_COMMENT : '%%' ~'\n'* -> skip ;

ACC_TITLE      : 'acctitle' [ \t]* ':' [ \t]* -> pushMode(ACC_TITLE_MODE) ;
ACC_DESCR      : 'accdescr' [ \t]* ':' [ \t]* -> pushMode(ACC_DESCR_MODE) ;
ACC_DESCR_OPEN : 'accdescr' [ \t\n]* '{' [ \t\n]* -> pushMode(ACC_DESCR_MULTILINE_MODE) ;
DIRECTION      : 'direction' [ \t]+ ('tb' | 'bt' | 'rl' | 'lr') ;

ER_DIAGRAM : 'erdiagram' ;
SUBGRAPH   : 'subgraph' ;
END        : 'end' ;
STYLE      : 'style' [ \t]+ -> pushMode(NAMES_MODE) ;
CLASSDEF   : 'classdef' [ \t]+ -> pushMode(NAMES_MODE) ;
CLASS      : 'class' ;

// Cardinalities, as words and as symbols.
ZERO_OR_ONE  : 'one or zero' | 'zero or one' | '|o' | 'o|' ;
ONE_OR_MORE  : 'one or more' | 'one or many' | 'many(1)' | '1+' | '}|' | '|{' ;
ZERO_OR_MORE : 'zero or more' | 'zero or many' | 'many(0)' | '0+' | 'many' | '}o' | 'o{' ;
ONLY_ONE     : 'only one' | 'one' | '||' ;

IDENTIFYING     : '--' | 'to' ;
NON_IDENTIFYING : '..' | '.-' | '-.' | 'optionally to' ;

ENTITY_NAME : '"' ~["%\r\n\u000B\u0008\\]+ '"' ;
// Any other quoted text: a relationship label only.
WORD        : '"' ~'"'* '"' ;

BLOCK_START     : '{' -> pushMode(BLOCK_MODE) ;
SQUARE_OPEN     : '[' ;
SQUARE_CLOSE    : ']' ;
STYLE_SEPARATOR : ':::' ;
COLON           : ':' ;
COMMA           : ',' ;

NAME : NAME_START NAME_CHAR* ;

OTHER : . -> type(INVALID) ;

mode BLOCK_MODE;
BLOCK_WS         : BLANK+ -> skip ;
BLOCK_NEWLINE    : '\n' { blockLine(); } ;
BLOCK_STOP       : '}' -> popMode ;
ATTRIBUTE_KEY    : 'pk' | 'fk' | 'uk' ;
// Types with `~generic~` parts may hold blanks between the tildes.
GENERIC_WORD     : ~[ \t\r\n~"`{}]* '~' ~[\n"`{}]* '~' ~[ \t\r\n~"`{}]* -> type(ATTRIBUTE_WORD) ;
PLAIN_WORD       : [*a-z_\u00C0-\u{10FFFF}] [a-z0-9\-_[\]().,*\u00C0-\u{10FFFF}]* -> type(ATTRIBUTE_WORD) ;
QUOTED_WORD      : '`' ~[`\n]+ '`' -> type(ATTRIBUTE_WORD) ;
ATTRIBUTE_COMMENT : '"' ~'"'* '"' ;
QMARK            : '?' ;
BLOCK_COMMA      : ',' ;
BLOCK_OTHER      : . -> type(INVALID) ;

// After `style` and `classDef`: the names, then the rest of the line.
mode NAMES_MODE;
NAMES_WS      : BLANK+ -> skip ;
NAMES_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
NAMES         : ONE_NAME ([ \t]* ',' [ \t]* ONE_NAME)* -> mode(REST_MODE) ;
fragment ONE_NAME : [a-z0-9_\-*.\u0080-\u{10FFFF}]+ | '"' ~["\n]+ '"' ;
NAMES_OTHER   : . -> type(INVALID) ;

mode REST_MODE;
REST_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
REST_WS      : BLANK+ -> skip ;
REST         : ~[ \t\r\n] ~'\n'* -> popMode ;

mode ACC_TITLE_MODE;
ACC_TITLE_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_TITLE_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MODE;
ACC_DESCR_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_DESCR_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MULTILINE_MODE;
ACC_DESCR_CLOSE           : '}' -> popMode ;
ACC_DESCR_MULTILINE_VALUE : ~'}'+ ;
