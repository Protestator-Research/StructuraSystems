/*
 * Lexer of Mermaid class diagrams.
 *
 * Derived from the class diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * ANTLR takes the longest match and, among equal ones, the first rule. So a keyword wins over a name of the same
 * spelling, while a longer name (`classA`, `notes`) wins over the keyword. The parser accepts keywords as names where
 * a name is expected. Preprocessing (front matter, directives, comment lines) happens before the lexer.
 */
lexer grammar MermaidClassLexer;

tokens { NEWLINE, RELATION, NAME, BACKTICK, GENERIC, STRING, STYLE_SEPARATOR, LABEL, STRUCT_START, STRUCT_STOP }

@lexer::members {
static bool isWordCharacter(size_t c) {
    return c == '_' || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 0x80 && c != static_cast<size_t>(-1));
}
}

fragment BLANK     : [ \t\r\f\u000B\u00A0\u2028\u2029\uFEFF] ;
fragment WORD      : [\p{L}\p{M}\p{N}_]+ ;
// Words joined by single '-' or '.': '--' and '..' are relation lines.
fragment QUALIFIED : WORD (('-' | '.') WORD)* ;
fragment HEAD      : '<|' | '*' | 'o' | '<' | '()' ;
fragment TAIL      : '|>' | '*' | '>' | '()' ;
fragment LINE      : '--' | '..' ;

NEWLINE_DEFAULT : '\n'+ -> type(NEWLINE) ;
WS              : (BLANK | ';')+ -> skip ;
PERCENT_COMMENT : '%%' ~'\n'* -> skip ;

ACC_TITLE      : 'accTitle' [ \t]* ':' [ \t]* -> pushMode(ACC_TITLE_MODE) ;
ACC_DESCR      : 'accDescr' [ \t]* ':' [ \t]* -> pushMode(ACC_DESCR_MODE) ;
ACC_DESCR_OPEN : 'accDescr' [ \t\n]* '{' [ \t\n]* -> pushMode(ACC_DESCR_MULTILINE_MODE) ;
DIRECTION      : 'direction' [ \t]+ ('TB' | 'TD' | 'BT' | 'RL' | 'LR') ;

CLASS_DIAGRAM  : 'classDiagram' ('-v2')? ;
CLASS          : 'class' ;
NAMESPACE      : 'namespace' -> pushMode(NAMESPACE_MODE) ;
NOTE_FOR       : 'note' [ \t]+ 'for' ;
NOTE           : 'note' ;
CLASSDEF       : 'classDef' -> pushMode(STYLE_NAMES_MODE) ;
STYLE          : 'style' -> pushMode(STYLE_NAMES_MODE) ;
CSSCLASS       : 'cssClass' ;
CLICK          : 'click' ;
LINK           : 'link' ;
CALLBACK       : 'callback' ;
CALL           : 'call' [ \t]+ ~[(\n" \t]+ ([ \t]* '(' ~[)\n]* ')')? ;
HREF           : 'href' ;
LINK_TARGET    : '_self' | '_blank' | '_parent' | '_top' ;

// A whole relation: the two ends and the line in one token.
// `o` is an end only if it does not start a word (`--obj` is a line followed by a name).
RELATION_TOKEN : HEAD? LINE (TAIL | 'o' {!isWordCharacter(_input->LA(1))}?)? -> type(RELATION) ;

ANNOTATION     : '<<' ~[<>\n]* '>>' ;
STRING_TOKEN   : '"' ~'"'* '"' -> type(STRING) ;
BACKTICK_TOKEN : '`' ~[`\n]+ '`' -> type(BACKTICK) ;
GENERIC_TOKEN  : '~' ~[\n \t:{}()"]* '~' -> type(GENERIC) ;
SEPARATOR      : ':::' -> type(STYLE_SEPARATOR) ;
LABEL_TOKEN    : ':' (~[:\n] ~'\n'*)? -> type(LABEL) ;
OPEN_BRACE     : '{' -> type(STRUCT_START), pushMode(BODY_MODE) ;
CLOSE_BRACE    : '}' -> type(STRUCT_STOP) ;
NAME_TOKEN     : QUALIFIED -> type(NAME) ;
LBRACKET       : '[' ;
RBRACKET       : ']' ;
COMMA          : ',' ;
INVALID        : . ;

// The members of a class, one per line.
mode BODY_MODE;
BODY_NEWLINE : '\n'+ -> type(NEWLINE) ;
BODY_WS      : BLANK+ -> skip ;
BODY_COMMENT : '%%' ~'\n'* -> skip ;
BODY_CLOSE   : '}' -> type(STRUCT_STOP), popMode ;
// A member may hold braces in pairs, as in `+f() {abstract}`.
MEMBER       : (~[{}\n] | '{' ~[{}\n]* '}')+ ;
BODY_INVALID : . -> type(INVALID) ;

// After `namespace`: its name, an optional label and the '{'.
mode NAMESPACE_MODE;
NAMESPACE_WS       : BLANK+ -> skip ;
NAMESPACE_NEWLINE  : '\n'+ -> type(NEWLINE), popMode ;
NAMESPACE_OPEN     : '{' -> type(STRUCT_START), popMode ;
NAMESPACE_NAME     : QUALIFIED -> type(NAME) ;
NAMESPACE_BACKTICK : '`' ~[`\n]+ '`' -> type(BACKTICK) ;
NAMESPACE_STRING   : '"' ~["\n]* '"' -> type(STRING) ;
NAMESPACE_LBRACKET : '[' -> type(LBRACKET) ;
NAMESPACE_RBRACKET : ']' -> type(RBRACKET) ;
NAMESPACE_INVALID  : . -> type(INVALID) ;

// After `classDef` and `style`: the names, then the styles up to the end of the line.
mode STYLE_NAMES_MODE;
STYLE_NAMES_WS      : BLANK+ -> skip ;
STYLE_NAMES_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
STYLE_NAMES         : [\p{L}\p{M}\p{N}_\-]+ (BLANK* ',' BLANK* [\p{L}\p{M}\p{N}_\-]+)* -> mode(STYLE_REST_MODE) ;
STYLE_NAMES_INVALID : . -> type(INVALID) ;

mode STYLE_REST_MODE;
STYLE_REST_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
STYLE_REST_WS      : BLANK+ -> skip ;
STYLES             : ~[ \t\r\n] ~'\n'* -> popMode ;

mode ACC_TITLE_MODE;
ACC_TITLE_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_TITLE_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MODE;
ACC_DESCR_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_DESCR_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MULTILINE_MODE;
ACC_DESCR_CLOSE           : '}' -> popMode ;
ACC_DESCR_MULTILINE_VALUE : ~'}'+ ;
