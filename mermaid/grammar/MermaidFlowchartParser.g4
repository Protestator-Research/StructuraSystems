/*
 * Parser of one statement of a Mermaid flowchart.
 *
 * Derived from the flowchart syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * The statements are cut apart before parsing; subgraphs are put together by the builder.
 */
parser grammar MermaidFlowchartParser;

options { tokenVocab = MermaidFlowchartLexer; }

item
    : GRAPH DIR? EOF                                  # headerItem
    | chain EOF                                       # chainItem
    | SUBGRAPH subgraphHead? EOF                      # subgraphItem
    | END EOF                                         # endItem
    | DIRECTION EOF                                   # directionItem
    | STYLE NAMES REST? EOF                           # styleItem
    | CLASSDEF NAMES REST? EOF                        # classDefItem
    | CLASS_KEYWORD NAMES REST? EOF                   # classApplyItem
    | LINKSTYLE NAMES REST? EOF                       # linkStyleItem
    | CLICK EOF                                       # clickItem
    | ACC_TITLE ACC_TITLE_VALUE? EOF                  # accTitleItem
    | ACC_DESCR ACC_DESCR_VALUE? EOF                  # accDescrItem
    | ACC_DESCR_OPEN ACC_DESCR_MULTILINE_VALUE? close=ACC_DESCR_CLOSE? EOF # accDescrBlockItem
    ;

// The id and the title; the title may be several words.
subgraphHead
    : subgraphWord+ (OPEN_SQUARE labelText CLOSE_SQUARE)?
    | STRING (OPEN_SQUARE labelText CLOSE_SQUARE)?
    ;

subgraphWord : NAME ;

chain : group (link group)* ;

group : node (AMP node)* ;

node : NAME shape? (STYLE_SEPARATOR style=NAME)? shapeData? ;

shapeData : SHAPE_DATA (DATA_TEXT | DATA_STRING)* DATA_CLOSE ;

shape
    : OPEN_DOUBLE_CIRCLE labelText CLOSE_DOUBLE_CIRCLE
    | OPEN_CIRCLE labelText CLOSE_CIRCLE
    | OPEN_ROUND OPEN_ROUND labelText CLOSE_ROUND CLOSE_ROUND
    | OPEN_STADIUM labelText CLOSE_STADIUM
    | OPEN_CYLINDER labelText CLOSE_CYLINDER
    | OPEN_SUBROUTINE labelText CLOSE_SUBROUTINE
    | OPEN_ELLIPSE labelText ELLIPSE_CLOSE
    | OPEN_TRAPEZOID labelText (TRAPEZOID_CLOSE | INV_TRAPEZOID_CLOSE)
    | OPEN_INV_TRAPEZOID labelText (TRAPEZOID_CLOSE | INV_TRAPEZOID_CLOSE)
    | OPEN_SQUARE labelText CLOSE_SQUARE
    | OPEN_ROUND labelText CLOSE_ROUND
    | OPEN_HEXAGON labelText CLOSE_HEXAGON
    | OPEN_DIAMOND labelText CLOSE_DIAMOND
    | OPEN_ODD labelText CLOSE_SQUARE
    ;

link
    : id=LINK_ID? open=LINK (PIPE labelText CLOSE_PIPE)?
    | id=LINK_ID? START_LINK labelText close=LINK
    ;

labelText : (TEXT | STRING)+ ;
