
// Generated from MermaidStateLexer.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidStateLexer : public antlr4::Lexer {
public:
  enum {
    NEWLINE = 1, ID = 2, STRING = 3, DESCR = 4, STYLE_SEPARATOR = 5, STRUCT_START = 6, 
    STRUCT_STOP = 7, WS = 8, PERCENT_COMMENT = 9, HASH_COMMENT = 10, STATE_DIAGRAM = 11, 
    ACC_TITLE = 12, ACC_DESCR = 13, ACC_DESCR_OPEN = 14, DIRECTION = 15, 
    HIDE_EMPTY = 16, SCALE = 17, STATE_KEYWORD = 18, NOTE_KEYWORD = 19, 
    CLASSDEF = 20, CLASS_KEYWORD = 21, STYLE = 22, CLICK = 23, EDGE_STATE = 24, 
    ARROW = 25, CONCURRENT = 26, INVALID = 27, STATE_WS = 28, STATE_COMMENT = 29, 
    AS = 30, STEREOTYPE = 31, NOTE_WS = 32, LEFT_OF = 33, RIGHT_OF = 34, 
    TARGET_WS = 35, END_NOTE = 36, NOTE_LINE = 37, NOTE_BREAK = 38, NAMES_WS = 39, 
    NAMES = 40, REST_WS = 41, REST = 42, ACC_TITLE_VALUE = 43, ACC_DESCR_VALUE = 44, 
    ACC_DESCR_CLOSE = 45, ACC_DESCR_MULTILINE_VALUE = 46, SEPARATOR = 47, 
    EMPTY_DESCR = 48, OPEN_BRACE = 49, CLOSE_BRACE = 50
  };

  enum {
    STATE_MODE = 1, NOTE_MODE = 2, NOTE_TARGET_MODE = 3, NOTE_BODY_MODE = 4, 
    NAMES_MODE = 5, REST_MODE = 6, ACC_TITLE_MODE = 7, ACC_DESCR_MODE = 8, 
    ACC_DESCR_MULTILINE_MODE = 9
  };

  explicit MermaidStateLexer(antlr4::CharStream *input);

  ~MermaidStateLexer() override;


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.

  // Individual semantic predicate functions triggered by sempred() above.

};

}  // namespace StructuraSystems::Mermaid
