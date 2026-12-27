/*
 * Lexer of Mermaid sequence diagrams.
 *
 * Derived from the sequence diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * The reference grammar takes the FIRST matching rule, ANTLR takes the LONGEST match. Therefore the free text rules
 * (ACTOR_DEFAULT, ID_PLAIN) ask the base class MermaidLexerBase whether a keyword starts here, and keywords ask for a
 * word boundary. Preprocessing (front matter, directives, comment lines) happens before the lexer.
 */
lexer grammar MermaidSequenceLexer;

options {
    caseInsensitive = true;
    superClass = MermaidLexerBase;
}

@lexer::header {
#include "MermaidLexerBase.h"
}

tokens { ACTOR, NEWLINE, SEMI, PLUS, MINUS, CONFIG_END_TOKEN, REST_OF_LINE }

fragment ENTITY : '#' [A-Z0-9_]+ ';' ;
fragment BLANK  : [ \t\r\f\u000B\u00A0\u2028\u2029\uFEFF] ;
fragment DIGIT  : [0-9] ;

NEWLINE_DEFAULT : '\n'+ -> type(NEWLINE) ;
WS              : BLANK+ -> skip ;
HASH_COMMENT    : '#' {hashCommentFollows()}? ~'\n'* -> skip ;
PERCENT_COMMENT : '%' {percentCommentFollows()}? ~'\n'* -> skip ;

NUM : (DIGIT+ ('.' DIGIT DIGIT?)? | '.' DIGIT DIGIT?) {blankFollows()}? ;

BOX           : 'box' {boundary()}? -> pushMode(COLOR_LINE) ;
PARTICIPANT   : 'participant' {boundary()}? -> pushMode(ID) ;
ACTOR_KEYWORD : 'actor' {boundary()}? -> pushMode(ID) ;
CREATE        : 'create' {boundary()}? ;
DESTROY       : 'destroy' {boundary()}? -> pushMode(ID) ;
LOOP          : 'loop' {boundary()}? -> pushMode(LINE) ;
RECT          : 'rect' {boundary()}? -> pushMode(COLOR_LINE) ;
OPT           : 'opt' {boundary()}? -> pushMode(LINE) ;
ALT           : 'alt' {boundary()}? -> pushMode(LINE) ;
ELSE          : 'else' {boundary()}? -> pushMode(LINE) ;
PAR           : 'par' {boundary()}? -> pushMode(LINE) ;
PAR_OVER      : 'par_over' {boundary()}? -> pushMode(LINE) ;
AND           : 'and' {boundary()}? -> pushMode(LINE) ;
CRITICAL      : 'critical' {boundary()}? -> pushMode(LINE) ;
OPTION        : 'option' {boundary()}? -> pushMode(LINE) ;
BREAK         : 'break' {boundary()}? -> pushMode(LINE) ;
END           : 'end' {boundary()}? ;
LEFT_OF       : 'left of' {boundary()}? ;
RIGHT_OF      : 'right of' {boundary()}? ;
LINKS         : 'links' {menuTargetFollows()}? ;
LINK          : 'link' {menuTargetFollows()}? ;
PROPERTIES    : 'properties' {menuTargetFollows()}? ;
DETAILS       : 'details' {menuTargetFollows()}? ;
OVER          : 'over' {boundary()}? ;
NOTE          : 'note' {boundary()}? ;
ACTIVATE      : 'activate' {boundary()}? -> pushMode(ID) ;
DEACTIVATE    : 'deactivate' {boundary()}? -> pushMode(ID) ;
TITLE         : 'title' [ \t] (~[#\n;] | ENTITY)+ ;
LEGACY_TITLE  : 'title:' [ \t] (~[#\n;] | ENTITY)+ ;

ACC_TITLE      : 'acctitle' [ \t]* ':' [ \t]* -> pushMode(ACC_TITLE_MODE) ;
ACC_DESCR      : 'accdescr' [ \t]* ':' [ \t]* -> pushMode(ACC_DESCR_MODE) ;
ACC_DESCR_OPEN : 'accdescr' [ \t\n]* '{' [ \t\n]* -> pushMode(ACC_DESCR_MULTILINE_MODE) ;

SEQUENCE_DIAGRAM : 'sequencediagram' {boundary()}? ;
AUTONUMBER       : 'autonumber' {boundary()}? ;
OFF              : 'off' {boundary()}? ;
COMMA            : ',' ;
SEMI_DEFAULT     : ';' -> type(SEMI) ;

// A participant in a message or note: anything up to an arrow, '+', '-', ':', ',' or ';'.
// A '-' belongs to the name unless an arrow starts there. The first part has no '/', '\', '(', ')' and '-'; a further
// part must start with one of these, and only there the arrow lookahead is asked (this gives the greedy match of the
// reference grammar although ANTLR tries all paths).
// Speed: ANTLR cannot cache a DFA edge that reaches a predicate, so each predicate stands BEHIND the first character
// it is about: once per name for the keywords, once per '-', '/', ... for the arrows.
fragment NAME_FIRST : ENTITY | ~[/\\+()<\-:\n,;>] ;
fragment NAME_REST  : ENTITY | ~[+<\-:\n,;>] ;

ACTOR_DEFAULT
    : NAME_FIRST {!keywordAtTokenStart()}? NAME_FIRST*
      (('-' {!arrowAtLast()}? '-'* NAME_REST | [/\\()] {!arrowAtLast()}?) NAME_REST*)* -> type(ACTOR)
    ;

SOLID_ARROW                       : '->>'    {afterArrow();} ;
BIDIRECTIONAL_SOLID_ARROW         : '<<->>'  {afterArrow();} ;
DOTTED_ARROW                      : '-->>'   {afterArrow();} ;
BIDIRECTIONAL_DOTTED_ARROW        : '<<-->>' {afterArrow();} ;
SOLID_OPEN_ARROW                  : '->'     {afterArrow();} ;
DOTTED_OPEN_ARROW                 : '-->'    {afterArrow();} ;
SOLID_CROSS                       : '-x'     {afterArrow();} ;
DOTTED_CROSS                      : '--x'    {afterArrow();} ;
SOLID_POINT                       : '-)'     {afterArrow();} ;
DOTTED_POINT                      : '--)'    {afterArrow();} ;
SOLID_ARROW_TOP_DOTTED            : '--|\\'  {afterArrow();} ;
SOLID_ARROW_BOTTOM_DOTTED         : '--|/'   {afterArrow();} ;
STICK_ARROW_TOP_DOTTED            : '--\\\\' {afterArrow();} ;
STICK_ARROW_BOTTOM_DOTTED         : '--//'   {afterArrow();} ;
SOLID_ARROW_TOP_REVERSE_DOTTED    : '/|--'   {afterArrow();} ;
SOLID_ARROW_BOTTOM_REVERSE_DOTTED : '\\|--'  {afterArrow();} ;
STICK_ARROW_TOP_REVERSE_DOTTED    : '//--'   {afterArrow();} ;
STICK_ARROW_BOTTOM_REVERSE_DOTTED : '\\\\--' {afterArrow();} ;
SOLID_ARROW_TOP                   : '-|\\'   {afterArrow();} ;
SOLID_ARROW_BOTTOM                : '-|/'    {afterArrow();} ;
STICK_ARROW_TOP                   : '-\\\\'  {afterArrow();} ;
STICK_ARROW_BOTTOM                : '-//'    {afterArrow();} ;
SOLID_ARROW_TOP_REVERSE           : '/|-'    {afterArrow();} ;
SOLID_ARROW_BOTTOM_REVERSE        : '\\|-'   {afterArrow();} ;
STICK_ARROW_TOP_REVERSE           : '//-'    {afterArrow();} ;
STICK_ARROW_BOTTOM_REVERSE        : '\\\\-'  {afterArrow();} ;

TXT           : ':' (~[#\n;] | ENTITY)* ;
PLUS_DEFAULT  : '+' -> type(PLUS) ;
MINUS_DEFAULT : '-' -> type(MINUS) ;
PARENS        : '()' ;
INVALID       : . ;

// A participant id after participant, actor, destroy, activate and deactivate.
mode ID;
ID_NEWLINE      : '\n'+ -> type(NEWLINE), popMode ;
ID_WS           : BLANK+ -> skip ;
ID_SEMI         : ';' -> type(SEMI), popMode ;
ID_HASH_COMMENT : '#' {hashCommentFollows()}? ~'\n'* -> skip ;
CONFIG_START    : '@{' -> mode(CONFIG_MODE) ;
ID_ALIASED      : (ENTITY | ~[<>:\n,;@ \t\r])+ {asFollows()}? -> type(ACTOR), mode(ALIAS) ;
ID_CONFIGURED   : (ENTITY | ~[<>:\n,;@ \t\r])+ {configFollows()}? -> type(ACTOR) ;
ID_PLAIN        : (ENTITY | ~[<>:\n,;@ \t\r#]) {!shortNameAtTokenStart()}? (ENTITY | ~[<>:\n,;@#] | '#' {hashInName()}?)*
                  -> type(ACTOR), popMode ;
ID_INVALID      : . -> type(INVALID), popMode ;

// Participant data: YAML in braces.
mode CONFIG_MODE;
CONFIG_CONTENT : ~'}'+ ;
CONFIG_END_AS  : '}' {asFollows()}? -> type(CONFIG_END_TOKEN), mode(ALIAS) ;
CONFIG_END     : '}' -> type(CONFIG_END_TOKEN), popMode ;

mode ALIAS;
AS            : 'as' -> mode(LINE) ;
ALIAS_WS      : BLANK+ -> skip ;
ALIAS_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;

// The rest of a line: labels of blocks and aliases.
mode LINE;
LINE_NEWLINE      : '\n'+ -> type(NEWLINE), popMode ;
LINE_WS           : BLANK+ -> skip ;
LINE_SEMI         : ';' -> type(SEMI), popMode ;
LINE_HASH_COMMENT : '#' {hashCommentFollows()}? ~'\n'* -> skip ;
LINE_REST         : (~[#\n;] | ENTITY)+ -> type(REST_OF_LINE), popMode ;

// As LINE, for rect and box: the text may start with a hexadecimal colour (extension).
mode COLOR_LINE;
COLOR_NEWLINE      : '\n'+ -> type(NEWLINE), popMode ;
COLOR_WS           : BLANK+ -> skip ;
COLOR_SEMI         : ';' -> type(SEMI), popMode ;
COLOR_HEX          : '#' {hexColorFollows()}? [0-9A-F]+ (~[#\n;] | ENTITY)* -> type(REST_OF_LINE), popMode ;
COLOR_HASH_COMMENT : '#' {hashCommentFollows()}? ~'\n'* -> skip ;
COLOR_REST         : (~[#\n;] | ENTITY)+ -> type(REST_OF_LINE), popMode ;

mode ACC_TITLE_MODE;
ACC_TITLE_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_TITLE_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MODE;
ACC_DESCR_NEWLINE : '\n'+ -> type(NEWLINE), popMode ;
ACC_DESCR_VALUE   : ~'\n'+ -> popMode ;

mode ACC_DESCR_MULTILINE_MODE;
ACC_DESCR_CLOSE           : '}' -> popMode ;
ACC_DESCR_MULTILINE_VALUE : ~'}'+ ;

mode ARROW_END;
ARROW_END_WS    : BLANK+ -> skip ;
ARROW_END_MINUS : '-' -> type(MINUS), popMode ;
ARROW_END_PLUS  : '+' -> type(PLUS), popMode ;
