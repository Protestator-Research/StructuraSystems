/*
 * Lexer of Mermaid flowcharts.
 *
 * Derived from the flowchart syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * Statements end at a line break or ';'. Node texts have their own modes, in which everything but the brackets is
 * text. Preprocessing (front matter, directives, comment lines) happens before the lexer.
 */
lexer grammar MermaidFlowchartLexer;

// STRUCT_START and STRUCT_STOP are not produced: the common statement reader knows them.
tokens { NEWLINE, TEXT, STRING, INVALID, STRUCT_START, STRUCT_STOP }

@lexer::members {
    /** Position up to which the next bracket or pipe has been looked for, and whether it was a closing one. */
    size_t scannedUpTo = 0;
    bool scannedClosing = false;

    /**
     * Is the `x` or `o` just read the head of a link? Not at the begin of a statement or behind a link or '&', where
     * it is the id of a node, as in `x-->y`.
     */
    bool headFollowsNode() {
        ssize_t back = -2;
        size_t c = _input->LA(back);
        while (c == ' ' || c == '\t' || c == '\r') c = _input->LA(--back);
        return c != antlr4::IntStream::EOF && c != '\n' && c != ';' && c != '&' && c != '>' && c != '|';
    }

    /**
     * Does a label go on behind this line break? Only if the next bracket or pipe closes it; otherwise the label is
     * not closed and the line ends the statement, so that the rest of the diagram is still read.
     */
    bool labelContinues() {
        const size_t index = _input->index();
        if (index >= scannedUpTo) {
            scannedClosing = false;
            ssize_t offset = 1;
            for (;; ++offset) {
                const size_t c = _input->LA(offset);
                if (c == antlr4::IntStream::EOF) break;
                if (c == ']' || c == ')' || c == '}' || c == '|') {
                    scannedClosing = true;
                    break;
                }
                if (c == '[' || c == '(' || c == '{') break;
                if (c == '"') {
                    // A quoted part may hold anything.
                    do {
                        ++offset;
                    } while (_input->LA(offset) != '"' && _input->LA(offset) != antlr4::IntStream::EOF);
                    if (_input->LA(offset) == antlr4::IntStream::EOF) break;
                }
            }
            scannedUpTo = index + static_cast<size_t>(offset);
        }
        return scannedClosing;
    }
}

fragment BLANK : [ \t\r\f\u000B\u00A0\u2028\u2029\uFEFF] ;
// One character of a node id. '-' joins an id unless an arrow or a dot follows.
fragment ID_CHAR : [\p{L}\p{M}\p{N}_!#$%'*+.`?\\/&] ;
fragment ID_TEXT : ID_CHAR ( ID_CHAR | '-' [\p{L}\p{M}\p{N}_!#$%'*+`?\\/] )* ;

NEWLINE_DEFAULT : [\n;]+ -> type(NEWLINE) ;
WS              : BLANK+ -> skip ;
PERCENT_COMMENT : '%%' ~'\n'* -> skip ;

GRAPH          : ('flowchart-elk' | 'flowchart' | 'graph') -> pushMode(HEADER_MODE) ;
SUBGRAPH       : 'subgraph' -> pushMode(SUBGRAPH_MODE) ;
END            : 'end' ;
DIRECTION      : 'direction' [ \t]+ ('TB' | 'TD' | 'BT' | 'RL' | 'LR') ;
ACC_TITLE      : 'accTitle' [ \t]* ':' [ \t]* -> pushMode(ACC_TITLE_MODE) ;
ACC_DESCR      : 'accDescr' [ \t]* ':' [ \t]* -> pushMode(ACC_DESCR_MODE) ;
ACC_DESCR_OPEN : 'accDescr' [ \t\n]* '{' [ \t\n]* -> pushMode(ACC_DESCR_MULTILINE_MODE) ;
STYLE          : 'style' [ \t]+ -> pushMode(NAMES_MODE) ;
CLASSDEF       : 'classDef' [ \t]+ -> pushMode(NAMES_MODE) ;
CLASS_KEYWORD  : 'class' [ \t]+ -> pushMode(NAMES_MODE) ;
LINKSTYLE      : 'linkStyle' [ \t]+ -> pushMode(NAMES_MODE) ;
CLICK          : 'click' [ \t]+ ~[\n]* ;

// `e1@` names the link behind it; `id@{` is shape data.
LINK_ID    : ID_TEXT '@' { _input->LA(1) != '{' }? ;
SHAPE_DATA : '@{' -> pushMode(DATA_MODE) ;

STYLE_SEPARATOR : ':::' ;
AMP             : '&' ;
NAME            : ID_TEXT (':' ID_TEXT)* ;

// Complete links; the longest match wins over the start of a link with text.
LINK       : HEAD? '--' '-'* [\-xo>] ;
THICK_LINK : HEAD? '==' '='* [=xo>] -> type(LINK) ;
DOT_LINK   : HEAD? '-' '.'+ '-' [xo>]? -> type(LINK) ;
UNSEEN_LINK : '~~~' '~'* -> type(LINK) ;
START_LINK  : HEAD? '--' -> pushMode(EDGE_MODE) ;
START_THICK : HEAD? '==' -> type(START_LINK), pushMode(THICK_EDGE_MODE) ;
START_DOT   : HEAD? '-.' -> type(START_LINK), pushMode(DOT_EDGE_MODE) ;

fragment HEAD : '<' | [xo] { headFollowsNode() }? ;

PIPE : '|' -> pushMode(LABEL_MODE) ;

OPEN_DOUBLE_CIRCLE : '(((' -> pushMode(LABEL_MODE) ;
OPEN_CIRCLE        : '((' -> pushMode(LABEL_MODE) ;
OPEN_STADIUM       : '([' -> pushMode(LABEL_MODE) ;
OPEN_CYLINDER      : '[(' -> pushMode(LABEL_MODE) ;
OPEN_SUBROUTINE    : '[[' -> pushMode(LABEL_MODE) ;
OPEN_ELLIPSE       : '(-' -> pushMode(ELLIPSE_MODE) ;
OPEN_TRAPEZOID     : '[/' -> pushMode(TRAPEZOID_MODE) ;
OPEN_INV_TRAPEZOID : '[\\' -> pushMode(TRAPEZOID_MODE) ;
OPEN_SQUARE        : '[' -> pushMode(LABEL_MODE) ;
OPEN_ROUND         : '(' -> pushMode(LABEL_MODE) ;
OPEN_HEXAGON       : '{{' -> pushMode(LABEL_MODE) ;
OPEN_DIAMOND       : '{' -> pushMode(LABEL_MODE) ;
OPEN_ODD           : '>' -> pushMode(LABEL_MODE) ;

OTHER : . -> type(INVALID) ;

// Behind the header word: the direction.
mode HEADER_MODE;
HEADER_WS      : BLANK+ -> skip ;
HEADER_NEWLINE : [\n;]+ -> type(NEWLINE), popMode ;
HEADER_COMMENT : '%%' ~'\n'* -> skip ;
DIR            : 'LR' | 'RL' | 'TB' | 'BT' | 'TD' | 'BR' | '<' | '>' | '^' | 'v' ;
HEADER_OTHER   : ~[ \t\r\n;]+ -> type(INVALID) ;

// The text of a node or between pipes, up to the closing bracket.
mode LABEL_MODE;
CLOSE_DOUBLE_CIRCLE : ')))' -> popMode ;
CLOSE_CIRCLE        : '))' -> popMode ;
CLOSE_STADIUM       : '])' -> popMode ;
CLOSE_CYLINDER      : ')]' -> popMode ;
CLOSE_SUBROUTINE    : ']]' -> popMode ;
CLOSE_SQUARE        : ']' -> popMode ;
CLOSE_ROUND         : ')' -> popMode ;
CLOSE_HEXAGON       : '}}' -> popMode ;
CLOSE_DIAMOND       : '}' -> popMode ;
CLOSE_PIPE          : '|' -> popMode ;
LABEL_STRING        : '"' ~'"'* '"' -> type(STRING) ;
LABEL_TEXT          : ~[[\](){}|"\n]+ -> type(TEXT) ;
LABEL_NEWLINE       : '\n' { labelContinues() }? -> type(TEXT) ;
LABEL_UNCLOSED      : '\n' -> type(NEWLINE), popMode ;
LABEL_OTHER         : . -> type(INVALID) ;

mode TRAPEZOID_MODE;
TRAPEZOID_CLOSE     : '/]' -> popMode ;
INV_TRAPEZOID_CLOSE : '\\]' -> popMode ;
TRAPEZOID_STRING    : '"' ~'"'* '"' -> type(STRING) ;
TRAPEZOID_TEXT      : (~[[\](){}"\n/\\]+ | '/' | '\\') -> type(TEXT) ;
TRAPEZOID_NEWLINE   : '\n' -> type(NEWLINE), popMode ;
TRAPEZOID_OTHER     : . -> type(INVALID) ;

mode ELLIPSE_MODE;
ELLIPSE_CLOSE   : ('-)' | '/)') -> popMode ;
ELLIPSE_STRING  : '"' ~'"'* '"' -> type(STRING) ;
ELLIPSE_TEXT    : (~[()[\]{}"\n\-/]+ | '-' | '/') -> type(TEXT) ;
ELLIPSE_NEWLINE : '\n' -> type(NEWLINE), popMode ;
ELLIPSE_OTHER   : . -> type(INVALID) ;

// Behind `subgraph`: the words of the title, which may be keywords, and the title in brackets.
mode SUBGRAPH_MODE;
SUBGRAPH_NEWLINE : [\n;]+ -> type(NEWLINE), popMode ;
SUBGRAPH_WS      : BLANK+ -> skip ;
SUBGRAPH_COMMENT : '%%' ~'\n'* -> skip ;
SUBGRAPH_STRING  : '"' ~'"'* '"' -> type(STRING) ;
SUBGRAPH_OPEN    : '[' -> type(OPEN_SQUARE), pushMode(LABEL_MODE) ;
SUBGRAPH_WORD    : ~[ \t\r\n;["]+ -> type(NAME) ;
SUBGRAPH_OTHER   : . -> type(INVALID) ;

// The text inside an arrow: `-- text -->`, `== text ==>`, `-. text .->`.
mode EDGE_MODE;
EDGE_END     : '-' '-'+ [xo>]? -> type(LINK), popMode ;
EDGE_STRING  : '"' ~'"'* '"' -> type(STRING) ;
EDGE_TEXT    : (~[\-"\n]+ | '-') -> type(TEXT) ;
EDGE_NEWLINE : '\n' -> type(NEWLINE), popMode ;

mode THICK_EDGE_MODE;
THICK_END     : '=' '='+ [xo>]? -> type(LINK), popMode ;
THICK_STRING  : '"' ~'"'* '"' -> type(STRING) ;
THICK_TEXT    : (~[="\n]+ | '=') -> type(TEXT) ;
THICK_NEWLINE : '\n' -> type(NEWLINE), popMode ;

mode DOT_EDGE_MODE;
DOT_END     : '-'? '.'+ '-' [xo>]? -> type(LINK), popMode ;
DOT_STRING  : '"' ~'"'* '"' -> type(STRING) ;
DOT_TEXT    : (~[\-."\n]+ | '-' | '.') -> type(TEXT) ;
DOT_NEWLINE : '\n' -> type(NEWLINE), popMode ;

// `@{ key: value, ... }`
mode DATA_MODE;
DATA_CLOSE  : '}' -> popMode ;
DATA_STRING : '"' ~'"'* '"' | '\'' ~'\''* '\'' ;
DATA_TEXT   : ~[}"']+ ;
DATA_OTHER  : . -> type(INVALID) ;

// After `style`, `classDef`, `class` and `linkStyle`: the names, then the rest of the statement.
mode NAMES_MODE;
NAMES_WS      : BLANK+ -> skip ;
NAMES_NEWLINE : [\n;]+ -> type(NEWLINE), popMode ;
NAMES         : [\p{L}\p{M}\p{N}_\-.]+ ([ \t]* ',' [ \t]* [\p{L}\p{M}\p{N}_\-.]+)* -> mode(REST_MODE) ;
NAMES_OTHER   : . -> type(INVALID) ;

mode REST_MODE;
REST_NEWLINE : [\n;]+ -> type(NEWLINE), popMode ;
REST_WS      : BLANK+ -> skip ;
// An entity or colour with '#' may hold the ';' that would end the statement.
REST         : ~[ \t\r\n;] ~[\n;]* -> popMode ;

mode ACC_TITLE_MODE;
ACC_TITLE_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_TITLE_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MODE;
ACC_DESCR_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_DESCR_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MULTILINE_MODE;
ACC_DESCR_CLOSE           : '}' -> popMode ;
ACC_DESCR_MULTILINE_VALUE : ~'}'+ ;
