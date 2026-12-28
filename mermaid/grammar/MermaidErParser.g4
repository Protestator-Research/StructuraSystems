/*
 * Parser of one line of a Mermaid entity relationship diagram, with all its statements (the attributes of an entity
 * may go over several lines).
 *
 * Derived from the entity relationship diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 */
parser grammar MermaidErParser;

options { tokenVocab = MermaidErLexer; }

item : statement+ EOF ;

statement
    : ER_DIAGRAM                                                  # headerStatement
    | endpoint cardinality line cardinality endpoint COLON role  # relationshipStatement
    | entityName (SQUARE_OPEN alias=entityName SQUARE_CLOSE)? (STYLE_SEPARATOR idList)? block? # entityStatement
    | SUBGRAPH entityName (SQUARE_OPEN entityName+ SQUARE_CLOSE)? # subgraphStatement
    | END                                                         # endStatement
    | DIRECTION                                                   # directionStatement
    | STYLE NAMES REST?                                           # styleStatement
    | CLASSDEF NAMES REST?                                        # classDefStatement
    | CLASS idList idList                                         # classStatement
    | ACC_TITLE ACC_TITLE_VALUE?                                  # accTitleStatement
    | ACC_DESCR ACC_DESCR_VALUE?                                  # accDescrStatement
    | ACC_DESCR_OPEN ACC_DESCR_MULTILINE_VALUE? close=ACC_DESCR_CLOSE? # accDescrBlockStatement
    | SEMI                                                        # emptyStatement
    ;

endpoint : entityName (STYLE_SEPARATOR idList)? ;

entityName : NAME | ENTITY_NAME ;

cardinality : ZERO_OR_ONE | ZERO_OR_MORE | ONE_OR_MORE | ONLY_ONE | MD_PARENT ;

line : IDENTIFYING | NON_IDENTIFYING ;

role : WORD | ENTITY_NAME | NAME ;

idList : NAME (COMMA NAME)* ;

block : BLOCK_START attribute* BLOCK_STOP ;

attribute
    : type=ATTRIBUTE_WORD QMARK? name=ATTRIBUTE_WORD
      (ATTRIBUTE_KEY (BLOCK_COMMA ATTRIBUTE_KEY)*)? ATTRIBUTE_COMMENT?
    ;
