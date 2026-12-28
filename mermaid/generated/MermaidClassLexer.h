
// Generated from MermaidClassLexer.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidClassLexer : public antlr4::Lexer {
public:
  enum {
    NEWLINE = 1, RELATION = 2, NAME = 3, BACKTICK = 4, GENERIC = 5, STRING = 6, 
    STYLE_SEPARATOR = 7, LABEL = 8, STRUCT_START = 9, STRUCT_STOP = 10, 
    WS = 11, PERCENT_COMMENT = 12, ACC_TITLE = 13, ACC_DESCR = 14, ACC_DESCR_OPEN = 15, 
    DIRECTION = 16, CLASS_DIAGRAM = 17, CLASS = 18, NAMESPACE = 19, NOTE_FOR = 20, 
    NOTE = 21, CLASSDEF = 22, STYLE = 23, CSSCLASS = 24, CLICK = 25, LINK = 26, 
    CALLBACK = 27, CALL = 28, HREF = 29, LINK_TARGET = 30, ANNOTATION = 31, 
    LBRACKET = 32, RBRACKET = 33, COMMA = 34, INVALID = 35, BODY_WS = 36, 
    BODY_COMMENT = 37, MEMBER = 38, NAMESPACE_WS = 39, STYLE_NAMES_WS = 40, 
    STYLE_NAMES = 41, STYLE_REST_WS = 42, STYLES = 43, ACC_TITLE_VALUE = 44, 
    ACC_DESCR_VALUE = 45, ACC_DESCR_CLOSE = 46, ACC_DESCR_MULTILINE_VALUE = 47, 
    SEPARATOR = 48, CLOSE_BRACE = 49, NAMESPACE_OPEN = 50
  };

  enum {
    BODY_MODE = 1, NAMESPACE_MODE = 2, STYLE_NAMES_MODE = 3, STYLE_REST_MODE = 4, 
    ACC_TITLE_MODE = 5, ACC_DESCR_MODE = 6, ACC_DESCR_MULTILINE_MODE = 7
  };

  explicit MermaidClassLexer(antlr4::CharStream *input);

  ~MermaidClassLexer() override;


  static bool isWordCharacter(size_t c) {
      return c == '_' || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 0x80 && c != static_cast<size_t>(-1));
  }


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  bool sempred(antlr4::RuleContext *_localctx, size_t ruleIndex, size_t predicateIndex) override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.

  // Individual semantic predicate functions triggered by sempred() above.
  bool RELATION_TOKENSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);

};

}  // namespace StructuraSystems::Mermaid
