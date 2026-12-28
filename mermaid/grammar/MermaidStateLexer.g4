/*
 * Lexer of Mermaid state diagrams.
 *
 * Derived from the state diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * Keywords match in any case and need a blank behind them, so that a state may be called like one. Preprocessing
 * (front matter, directives, comment lines) happens before the lexer.
 */
lexer grammar MermaidStateLexer;

options { caseInsensitive = true; }

tokens { NEWLINE, ID, STRING, DESCR, STYLE_SEPARATOR, STRUCT_START, STRUCT_STOP }

fragment BLANK   : [ \t\r\f\u000B\u00A0\u2028\u2029\uFEFF] ;
// An entity such as `#colon;`: its ';' does not end a text.
fragment ENTITY  : '#' [a-z0-9_]+ ';' ;
fragment ID_CHAR : ~[:\n \t\r\f\u000B\u00A0\-{}%;#[\]"<] ;
// Words that may hold single '-' and '%': '-->', '--' and '%%' end an id.
fragment ID_TEXT : ID_CHAR+ (('-' | '%') ID_CHAR+)* ;
fragment LABEL   : ':' (ENTITY | ~[:\n;]) (ENTITY | ~[\n;])* ;

NEWLINE_DEFAULT : [\n;]+ -> type(NEWLINE) ;
WS              : BLANK+ -> skip ;
PERCENT_COMMENT : '%%' ~'\n'* -> skip ;
HASH_COMMENT    : '#' ~'\n'* -> skip ;

STATE_DIAGRAM  : 'stateDiagram' ('-v2')? ;
ACC_TITLE      : 'accTitle' [ \t]* ':' [ \t]* -> pushMode(ACC_TITLE_MODE) ;
ACC_DESCR      : 'accDescr' [ \t]* ':' [ \t]* -> pushMode(ACC_DESCR_MODE) ;
ACC_DESCR_OPEN : 'accDescr' [ \t\n]* '{' [ \t\n]* -> pushMode(ACC_DESCR_MULTILINE_MODE) ;
DIRECTION      : 'direction' [ \t]+ ('TB' | 'TD' | 'BT' | 'RL' | 'LR') ;
HIDE_EMPTY     : 'hide' [ \t]+ 'empty' [ \t]+ 'description' ;
SCALE          : 'scale' [ \t]+ ~[\n]* ;
STATE_KEYWORD  : 'state' [ \t]+ -> pushMode(STATE_MODE) ;
NOTE_KEYWORD   : 'note' [ \t]+ -> pushMode(NOTE_MODE) ;
CLASSDEF       : 'classDef' [ \t]+ -> pushMode(NAMES_MODE) ;
CLASS_KEYWORD  : 'class' [ \t]+ -> pushMode(NAMES_MODE) ;
STYLE          : 'style' [ \t]+ -> pushMode(NAMES_MODE) ;
CLICK          : 'click' [ \t]+ ~[\n]* ;

EDGE_STATE     : '[*]' ;
ARROW          : '-->' ;
CONCURRENT     : '--' ;
SEPARATOR      : ':::' -> type(STYLE_SEPARATOR) ;
DESCR_DEFAULT  : LABEL -> type(DESCR) ;
EMPTY_DESCR    : ':' -> type(DESCR) ;
OPEN_BRACE     : '{' -> type(STRUCT_START) ;
CLOSE_BRACE    : '}' -> type(STRUCT_STOP) ;
NAME           : ID_TEXT -> type(ID) ;
INVALID        : . ;

// After `state`: a name or a description with `as`, a `<<kind>>` and the '{'.
mode STATE_MODE;
STATE_WS        : BLANK+ -> skip ;
STATE_NEWLINE   : [\n;]+ -> type(NEWLINE), popMode ;
STATE_COMMENT   : '%%' ~'\n'* -> skip ;
STATE_STRING    : '"' ~["\n]* '"' -> type(STRING) ;
AS              : 'as' [ \t]+ ;
STEREOTYPE      : '<<' ~[<>\n]* '>>' | '[[' ~[\]\n]* ']]' ;
STATE_OPEN      : '{' -> type(STRUCT_START), popMode ;
STATE_CLOSE     : '}' -> type(STRUCT_STOP), popMode ;
STATE_SEPARATOR : ':::' -> type(STYLE_SEPARATOR) ;
STATE_DESCR     : LABEL -> type(DESCR) ;
STATE_NAME      : (~[ \t\r\n{}"<[:;%] | '%')+ -> type(ID) ;
STATE_INVALID   : . -> type(INVALID) ;

// After `note`: its side and state, or a floating `"text" as name`.
mode NOTE_MODE;
NOTE_WS       : BLANK+ -> skip ;
NOTE_NEWLINE  : [\n;]+ -> type(NEWLINE), popMode ;
LEFT_OF       : 'left' [ \t]+ 'of' [ \t]+ -> mode(NOTE_TARGET_MODE) ;
RIGHT_OF      : 'right' [ \t]+ 'of' [ \t]+ -> mode(NOTE_TARGET_MODE) ;
NOTE_STRING   : '"' ~'"'* '"' -> type(STRING) ;
NOTE_AS       : 'as' [ \t]+ -> type(AS) ;
NOTE_NAME     : ID_TEXT -> type(ID) ;
NOTE_INVALID  : . -> type(INVALID) ;

// The state of a note, then ': text' or the text on the following lines.
mode NOTE_TARGET_MODE;
TARGET_WS      : BLANK+ -> skip ;
TARGET_EDGE    : '[*]' -> type(EDGE_STATE) ;
TARGET_ID      : ID_TEXT -> type(ID) ;
TARGET_SEP     : ':::' -> type(STYLE_SEPARATOR) ;
TARGET_DESCR   : ':' ~[\n]* -> type(DESCR), popMode ;
TARGET_NEWLINE : '\n' -> type(NOTE_BREAK), mode(NOTE_BODY_MODE) ;
TARGET_INVALID : . -> type(INVALID) ;

// The text of a note up to `end note`.
mode NOTE_BODY_MODE;
END_NOTE   : [ \t]* 'end' [ \t]+ 'note' [ \t\r]* -> popMode ;
NOTE_LINE  : ~'\n'+ ;
NOTE_BREAK : '\n' ;

// After `classDef`, `class` and `style`: the names, then the rest of the line.
mode NAMES_MODE;
NAMES_WS      : BLANK+ -> skip ;
NAMES_NEWLINE : [\n]+ -> type(NEWLINE), popMode ;
NAMES         : [\p{L}\p{M}\p{N}_\-]+ ([ \t]* ',' [ \t]* [\p{L}\p{M}\p{N}_\-]+)* -> mode(REST_MODE) ;
NAMES_INVALID : . -> type(INVALID) ;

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
