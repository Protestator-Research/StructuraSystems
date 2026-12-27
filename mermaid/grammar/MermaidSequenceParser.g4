/*
 * Parser of Mermaid sequence diagrams.
 *
 * Derived from the sequence diagram syntax of Mermaid (MIT License), see ../THIRD_PARTY.md.
 *
 * The parser reads ONE item. The caller cuts the token stream at NEWLINE and SEMI and builds the nesting of blocks
 * with its own stack. So there is no recursion (hostile input cannot overflow the call stack), parse time stays linear
 * and an error never spreads to other lines.
 */
parser grammar MermaidSequenceParser;

options { tokenVocab = MermaidSequenceLexer; }

item
    : SEQUENCE_DIAGRAM                                                      # headerItem
    | participantLine EOF                                                   # participantItem
    | CREATE participantLine EOF                                            # createItem
    | message EOF                                                           # messageItem
    | note EOF                                                              # noteItem
    | activation EOF                                                        # activationItem
    | autonumber EOF                                                        # autonumberItem
    | menu EOF                                                              # menuItem
    | (TITLE | LEGACY_TITLE)                                                # titleItem
    | ACC_TITLE ACC_TITLE_VALUE?                                            # accTitleItem
    | ACC_DESCR ACC_DESCR_VALUE?                                            # accDescrItem
    | ACC_DESCR_OPEN ACC_DESCR_MULTILINE_VALUE? close = ACC_DESCR_CLOSE?    # accDescrBlockItem
    | BOX REST_OF_LINE?                                                     # boxItem
    | blockKeyword REST_OF_LINE?                                            # blockItem
    | sectionKeyword REST_OF_LINE?                                          # sectionItem
    | END                                                                   # endItem
    ;

blockKeyword : LOOP | OPT | BREAK | ALT | PAR | PAR_OVER | CRITICAL | RECT ;

sectionKeyword : ELSE | AND | OPTION ;

participantLine
    : PARTICIPANT ACTOR config? alias?     # participantDecl
    | ACTOR_KEYWORD ACTOR config? alias?   # actorDecl
    | DESTROY actor                        # destroyDecl
    ;

config : CONFIG_START CONFIG_CONTENT? CONFIG_END_TOKEN ;

alias : AS REST_OF_LINE? ;

actor : ACTOR | LINK ;

message
    : from = actor
      ( arrow (PLUS | MINUS | targetParens = PARENS)?
      | sourceParens = PARENS arrow bothParens = PARENS?
      )
      to = actor TXT
    ;

arrow
    : SOLID_ARROW | BIDIRECTIONAL_SOLID_ARROW | DOTTED_ARROW | BIDIRECTIONAL_DOTTED_ARROW
    | SOLID_OPEN_ARROW | DOTTED_OPEN_ARROW | SOLID_CROSS | DOTTED_CROSS | SOLID_POINT | DOTTED_POINT
    | SOLID_ARROW_TOP_DOTTED | SOLID_ARROW_BOTTOM_DOTTED | STICK_ARROW_TOP_DOTTED | STICK_ARROW_BOTTOM_DOTTED
    | SOLID_ARROW_TOP_REVERSE_DOTTED | SOLID_ARROW_BOTTOM_REVERSE_DOTTED | STICK_ARROW_TOP_REVERSE_DOTTED
    | STICK_ARROW_BOTTOM_REVERSE_DOTTED | SOLID_ARROW_TOP | SOLID_ARROW_BOTTOM | STICK_ARROW_TOP
    | STICK_ARROW_BOTTOM | SOLID_ARROW_TOP_REVERSE | SOLID_ARROW_BOTTOM_REVERSE | STICK_ARROW_TOP_REVERSE
    | STICK_ARROW_BOTTOM_REVERSE
    ;

note : NOTE ((LEFT_OF | RIGHT_OF) actor | OVER actor (COMMA actor)?) TXT ;

activation : (ACTIVATE | DEACTIVATE) actor ;

autonumber : AUTONUMBER (NUM NUM? | OFF)? ;

menu : (LINKS | LINK | PROPERTIES | DETAILS) actor TXT ;
