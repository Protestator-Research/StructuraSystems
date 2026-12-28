
// Generated from MermaidErLexer.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidErLexer : public antlr4::Lexer {
public:
  enum {
    NEWLINE = 1, STRUCT_START = 2, STRUCT_STOP = 3, INVALID = 4, ATTRIBUTE_WORD = 5, 
    MD_PARENT = 6, WS = 7, SEMI = 8, PERCENT_COMMENT = 9, ACC_TITLE = 10, 
    ACC_DESCR = 11, ACC_DESCR_OPEN = 12, DIRECTION = 13, ER_DIAGRAM = 14, 
    SUBGRAPH = 15, END = 16, STYLE = 17, CLASSDEF = 18, CLASS = 19, ZERO_OR_ONE = 20, 
    ONE_OR_MORE = 21, ZERO_OR_MORE = 22, ONLY_ONE = 23, IDENTIFYING = 24, 
    NON_IDENTIFYING = 25, ENTITY_NAME = 26, WORD = 27, BLOCK_START = 28, 
    SQUARE_OPEN = 29, SQUARE_CLOSE = 30, STYLE_SEPARATOR = 31, COLON = 32, 
    COMMA = 33, NAME = 34, BLOCK_WS = 35, BLOCK_NEWLINE = 36, BLOCK_STOP = 37, 
    ATTRIBUTE_KEY = 38, ATTRIBUTE_COMMENT = 39, QMARK = 40, BLOCK_COMMA = 41, 
    NAMES_WS = 42, NAMES = 43, REST_WS = 44, REST = 45, ACC_TITLE_VALUE = 46, 
    ACC_DESCR_VALUE = 47, ACC_DESCR_CLOSE = 48, ACC_DESCR_MULTILINE_VALUE = 49
  };

  enum {
    BLOCK_MODE = 1, NAMES_MODE = 2, REST_MODE = 3, ACC_TITLE_MODE = 4, ACC_DESCR_MODE = 5, 
    ACC_DESCR_MULTILINE_MODE = 6
  };

  explicit MermaidErLexer(antlr4::CharStream *input);

  ~MermaidErLexer() override;


      /** A line of the attributes ended: go on with them, or end the statement if the block is not closed. */
      void blockLine() {
          if (blockContinues()) {
              skip();
          } else {
              type = NEWLINE;
              popMode();
          }
      }

      /**
       * Do the attributes go on behind this line break? A line with a '{' or a ':' outside of quotes and generics is a
       * new entity or a relationship: then the block is not closed and ends here, so that the rest is still read.
       */
      bool blockContinues() {
          size_t quote = 0;
          for (ssize_t offset = 1;; ++offset) {
              const size_t c = _input->LA(offset);
              if (c == antlr4::IntStream::EOF || c == '\n') return true;
              if (quote != 0) {
                  if (c == quote) quote = 0;
              } else if (c == '"' || c == '`' || c == '~') {
                  quote = c;
              } else if (c == '{' || c == ':') {
                  return false;
              }
          }
      }

      antlr4::Token *emit() override {
          if (type == NAME) {
              adjustName();
          } else if (type == ATTRIBUTE_WORD) {
              adjustAttributeWord();
          }
          return antlr4::Lexer::emit();
      }

      /** The character of the token at the offset, in lower case if it is a letter; 0 behind the token. */
      size_t tokenChar(size_t offset) {
          const size_t index = _input->index();
          if (tokenStartCharIndex + offset >= index) return 0;
          _input->seek(tokenStartCharIndex + offset);
          const size_t c = _input->LA(1);
          _input->seek(index);
          return c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c;
      }

      /** Ends the token behind its first characters; none of them is a line break. */
      void shorten(size_t length) {
          _input->seek(tokenStartCharIndex + length);
          setCharPositionInLine(tokenStartCharPositionInLine + length);
          hitEOF = false;  // set before emit() if the longer token ended the text
      }

      /** Does a relationship line (`--`, `..`, `.-`, `-.`) start at the offset of the token? */
      bool lineAt(size_t offset) {
          const size_t index = _input->index();
          _input->seek(tokenStartCharIndex + offset);
          const bool line = lineAhead();
          _input->seek(index);
          return line;
      }

      bool lineAhead() {
          const size_t a = _input->LA(1);
          const size_t b = _input->LA(2);
          return (a == '-' || a == '.') && (b == '-' || b == '.');
      }

      /** `u`, `1`, `one` and `many` are not names in front of a relationship line, `u` and `1` also elsewhere. */
      void adjustName() {
          const size_t first = tokenChar(0);
          if (first == '1' || first == 'u') {
              const bool alone = _input->index() == tokenStartCharIndex + 1;
              if (!alone && !lineAt(1)) return;
              if (!alone) shorten(1);
              if (first == '1') {
                  if (oneIsCardinality()) type = ONLY_ONE;
              } else {
                  const size_t next = _input->LA(1);
                  if (next == '.' || next == '-' || next == '|') type = MD_PARENT;
              }
          } else if (first == 'o' && tokenChar(1) == 'n' && tokenChar(2) == 'e' && lineAt(3)) {
              shorten(3);
              type = ONLY_ONE;
          } else if (first == 'm' && tokenChar(1) == 'a' && tokenChar(2) == 'n' && tokenChar(3) == 'y' && lineAt(4)) {
              shorten(4);
              type = ZERO_OR_MORE;
          }
      }

      /** Is the `1` just read a cardinality: in front of a name, a number or a line? */
      bool oneIsCardinality() {
          if (lineAhead()) return true;
          ssize_t offset = 1;
          while (_input->LA(offset) == ' ' || _input->LA(offset) == '\t') ++offset;
          const size_t c = _input->LA(offset);
          return offset > 1 && ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'
                                || c == '"' || c == '\'');
      }

      /** `PK,` is a key and a comma, not a word. A word with generics keeps its commas. */
      void adjustAttributeWord() {
          const size_t first = tokenChar(0);
          if ((first != 'p' && first != 'f' && first != 'u') || tokenChar(1) != 'k' || tokenChar(2) != ',') return;
          for (size_t i = 3; tokenChar(i) != 0; ++i) {
              if (tokenChar(i) == '~') return;
          }
          shorten(2);
          type = ATTRIBUTE_KEY;
      }


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  void action(antlr4::RuleContext *context, size_t ruleIndex, size_t actionIndex) override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.
  void BLOCK_NEWLINEAction(antlr4::RuleContext *context, size_t actionIndex);

  // Individual semantic predicate functions triggered by sempred() above.

};

}  // namespace StructuraSystems::Mermaid
