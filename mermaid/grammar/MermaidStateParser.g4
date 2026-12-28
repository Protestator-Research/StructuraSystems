/*
 * Parser of Mermaid state diagrams.
 *
 * Derived from the state diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * The parser reads ONE statement; the caller cuts the token stream at NEWLINE, after '{' and before '}' and keeps the
 * open composite states on its own stack. So there is no recursion and an error never spreads to other lines.
 */
parser grammar MermaidStateParser;

options { tokenVocab = MermaidStateLexer; }

item
    : STATE_DIAGRAM EOF?                                                    # headerItem
    | source = stateRef ARROW target = stateRef DESCR? EOF                  # transitionItem
    | stateRef DESCR? EOF                                                   # plainItem
    | STATE_KEYWORD (STRING AS)? ID (STYLE_SEPARATOR style = ID)? STEREOTYPE? DESCR? STRUCT_START? EOF # declarationItem
    | STRUCT_STOP                                                           # closeItem
    | CONCURRENT EOF                                                        # dividerItem
    | NOTE_KEYWORD (side = LEFT_OF | side = RIGHT_OF) target = stateRef
        (DESCR | NOTE_BREAK (NOTE_LINE | NOTE_BREAK)* end = END_NOTE?) EOF  # noteItem
    | NOTE_KEYWORD STRING AS ID EOF                                         # floatingNoteItem
    | DIRECTION EOF                                                         # directionItem
    | CLASSDEF NAMES REST? EOF                                              # classDefItem
    | CLASS_KEYWORD NAMES REST? EOF                                         # classApplyItem
    | STYLE NAMES REST? EOF                                                 # styleItem
    | CLICK EOF                                                             # clickItem
    | (HIDE_EMPTY | SCALE) EOF                                              # ignoredItem
    | ACC_TITLE ACC_TITLE_VALUE? EOF                                        # accTitleItem
    | ACC_DESCR ACC_DESCR_VALUE? EOF                                        # accDescrItem
    | ACC_DESCR_OPEN ACC_DESCR_MULTILINE_VALUE? close = ACC_DESCR_CLOSE? EOF # accDescrBlockItem
    ;

stateRef : (ID | EDGE_STATE) (STYLE_SEPARATOR style = ID)? ;
