
// Generated from MermaidFlowchartLexer.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidFlowchartLexer : public antlr4::Lexer {
public:
  enum {
    NEWLINE = 1, TEXT = 2, STRING = 3, INVALID = 4, STRUCT_START = 5, STRUCT_STOP = 6, 
    WS = 7, PERCENT_COMMENT = 8, GRAPH = 9, SUBGRAPH = 10, END = 11, DIRECTION = 12, 
    ACC_TITLE = 13, ACC_DESCR = 14, ACC_DESCR_OPEN = 15, STYLE = 16, CLASSDEF = 17, 
    CLASS_KEYWORD = 18, LINKSTYLE = 19, CLICK = 20, LINK_ID = 21, SHAPE_DATA = 22, 
    STYLE_SEPARATOR = 23, AMP = 24, NAME = 25, LINK = 26, START_LINK = 27, 
    PIPE = 28, OPEN_DOUBLE_CIRCLE = 29, OPEN_CIRCLE = 30, OPEN_STADIUM = 31, 
    OPEN_CYLINDER = 32, OPEN_SUBROUTINE = 33, OPEN_ELLIPSE = 34, OPEN_TRAPEZOID = 35, 
    OPEN_INV_TRAPEZOID = 36, OPEN_SQUARE = 37, OPEN_ROUND = 38, OPEN_HEXAGON = 39, 
    OPEN_DIAMOND = 40, OPEN_ODD = 41, HEADER_WS = 42, HEADER_COMMENT = 43, 
    DIR = 44, CLOSE_DOUBLE_CIRCLE = 45, CLOSE_CIRCLE = 46, CLOSE_STADIUM = 47, 
    CLOSE_CYLINDER = 48, CLOSE_SUBROUTINE = 49, CLOSE_SQUARE = 50, CLOSE_ROUND = 51, 
    CLOSE_HEXAGON = 52, CLOSE_DIAMOND = 53, CLOSE_PIPE = 54, TRAPEZOID_CLOSE = 55, 
    INV_TRAPEZOID_CLOSE = 56, ELLIPSE_CLOSE = 57, SUBGRAPH_WS = 58, SUBGRAPH_COMMENT = 59, 
    DATA_CLOSE = 60, DATA_STRING = 61, DATA_TEXT = 62, NAMES_WS = 63, NAMES = 64, 
    REST_WS = 65, REST = 66, ACC_TITLE_VALUE = 67, ACC_DESCR_VALUE = 68, 
    ACC_DESCR_CLOSE = 69, ACC_DESCR_MULTILINE_VALUE = 70, LABEL_UNCLOSED = 71
  };

  enum {
    HEADER_MODE = 1, LABEL_MODE = 2, TRAPEZOID_MODE = 3, ELLIPSE_MODE = 4, 
    SUBGRAPH_MODE = 5, EDGE_MODE = 6, THICK_EDGE_MODE = 7, DOT_EDGE_MODE = 8, 
    DATA_MODE = 9, NAMES_MODE = 10, REST_MODE = 11, ACC_TITLE_MODE = 12, 
    ACC_DESCR_MODE = 13, ACC_DESCR_MULTILINE_MODE = 14
  };

  explicit MermaidFlowchartLexer(antlr4::CharStream *input);

  ~MermaidFlowchartLexer() override;


      /** Position up to which the next bracket or pipe has been looked for, and whether it was a closing one. */
      size_t scannedUpTo = 0;
      bool scannedClosing = false;

      /**
       * Is the `x` or `o` just read the head of a link? Not at the begin of a statement or behind a link or '&', where
       * it is the id of a node, as in `x-->y`.
       */
      bool headFollowsNode() {
          ssize_t back = -2;
          size_t c = _input->LA(back);
          while (c == ' ' || c == '\t' || c == '\r') c = _input->LA(--back);
          return c != antlr4::IntStream::EOF && c != '\n' && c != ';' && c != '&' && c != '>' && c != '|';
      }

      /**
       * Does a label go on behind this line break? Only if the next bracket or pipe closes it; otherwise the label is
       * not closed and the line ends the statement, so that the rest of the diagram is still read.
       */
      bool labelContinues() {
          const size_t index = _input->index();
          if (index >= scannedUpTo) {
              scannedClosing = false;
              ssize_t offset = 1;
              for (;; ++offset) {
                  const size_t c = _input->LA(offset);
                  if (c == antlr4::IntStream::EOF) break;
                  if (c == ']' || c == ')' || c == '}' || c == '|') {
                      scannedClosing = true;
                      break;
                  }
                  if (c == '[' || c == '(' || c == '{') break;
                  if (c == '"') {
                      // A quoted part may hold anything.
                      do {
                          ++offset;
                      } while (_input->LA(offset) != '"' && _input->LA(offset) != antlr4::IntStream::EOF);
                      if (_input->LA(offset) == antlr4::IntStream::EOF) break;
                  }
              }
              scannedUpTo = index + static_cast<size_t>(offset);
          }
          return scannedClosing;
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
  bool LINK_IDSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool HEADSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool LABEL_NEWLINESempred(antlr4::RuleContext *_localctx, size_t predicateIndex);

};

}  // namespace StructuraSystems::Mermaid
