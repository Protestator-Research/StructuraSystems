/*
 * Parser of Mermaid class diagrams.
 *
 * Derived from the class diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * As for sequence diagrams the parser reads ONE statement; the caller cuts the token stream at NEWLINE, after '{' and
 * around '}' and keeps the open namespaces and class bodies on its own stack. So there is no recursion and an error
 * never spreads to other lines.
 */
parser grammar MermaidClassParser;

options { tokenVocab = MermaidClassLexer; }

item
    : CLASS_DIAGRAM EOF?                                                    # headerItem
    | classDeclaration EOF                                                  # classItem
    | relation EOF                                                          # relationItem
    | name generic? LABEL EOF                                               # memberItem
    | annotation name generic? EOF                                          # annotationItem
    | name generic? (STYLE_SEPARATOR style = name)? EOF                     # bareItem
    | MEMBER EOF                                                            # bodyItem
    | NAMESPACE name (LBRACKET STRING RBRACKET)? STRUCT_START? EOF          # namespaceItem
    | STRUCT_STOP                                                           # closeItem
    | NOTE_FOR name generic? STRING EOF                                     # noteForItem
    | NOTE STRING EOF                                                       # noteItem
    | DIRECTION EOF                                                         # directionItem
    | CLASSDEF STYLE_NAMES STYLES? EOF                                      # classDefItem
    | STYLE STYLE_NAMES STYLES? EOF                                         # styleItem
    | CSSCLASS STRING name EOF                                              # cssClassItem
    | CLICK name (CALL STRING? | HREF STRING STRING? LINK_TARGET?) EOF      # clickItem
    | LINK name STRING STRING? LINK_TARGET? EOF                             # linkItem
    | CALLBACK name STRING STRING? EOF                                      # callbackItem
    | ACC_TITLE ACC_TITLE_VALUE? EOF                                        # accTitleItem
    | ACC_DESCR ACC_DESCR_VALUE? EOF                                        # accDescrItem
    | ACC_DESCR_OPEN ACC_DESCR_MULTILINE_VALUE? close = ACC_DESCR_CLOSE? EOF # accDescrBlockItem
    ;

// `class A~T~["label"]:::style <<annotation>> {`
classDeclaration
    : CLASS name generic? (LBRACKET STRING RBRACKET)? (STYLE_SEPARATOR style = name)? annotation? open = STRUCT_START?
    ;

relation
    : from = endName fromMultiplicity = STRING? RELATION toMultiplicity = STRING? to = endName LABEL?
    ;

endName : name generic? (STYLE_SEPARATOR style = name)? ;

annotation : ANNOTATION ;

generic : GENERIC ;

// Keywords are allowed as names wherever a name is expected.
name
    : NAME | BACKTICK | CLASS | NAMESPACE | NOTE | CLASSDEF | STYLE | CSSCLASS | CLICK | LINK | CALLBACK | HREF
    | LINK_TARGET | CLASS_DIAGRAM
    ;
