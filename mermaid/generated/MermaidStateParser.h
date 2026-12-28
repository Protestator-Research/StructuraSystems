
// Generated from MermaidStateParser.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidStateParser : public antlr4::Parser {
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
    RuleItem = 0, RuleStateRef = 1
  };

  explicit MermaidStateParser(antlr4::TokenStream *input);

  MermaidStateParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~MermaidStateParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ItemContext;
  class StateRefContext; 

  class  ItemContext : public antlr4::ParserRuleContext {
  public:
    ItemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    ItemContext() = default;
    void copyFrom(ItemContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  DividerItemContext : public ItemContext {
  public:
    DividerItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CONCURRENT();
    antlr4::tree::TerminalNode *EOF();
  };

  class  ClickItemContext : public ItemContext {
  public:
    ClickItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLICK();
    antlr4::tree::TerminalNode *EOF();
  };

  class  DeclarationItemContext : public ItemContext {
  public:
    DeclarationItemContext(ItemContext *ctx);

    antlr4::Token *style = nullptr;
    antlr4::tree::TerminalNode *STATE_KEYWORD();
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *AS();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();
    antlr4::tree::TerminalNode *STEREOTYPE();
    antlr4::tree::TerminalNode *DESCR();
    antlr4::tree::TerminalNode *STRUCT_START();
  };

  class  IgnoredItemContext : public ItemContext {
  public:
    IgnoredItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *HIDE_EMPTY();
    antlr4::tree::TerminalNode *SCALE();
  };

  class  AccDescrItemContext : public ItemContext {
  public:
    AccDescrItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *ACC_DESCR();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ACC_DESCR_VALUE();
  };

  class  ClassApplyItemContext : public ItemContext {
  public:
    ClassApplyItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLASS_KEYWORD();
    antlr4::tree::TerminalNode *NAMES();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *REST();
  };

  class  TransitionItemContext : public ItemContext {
  public:
    TransitionItemContext(ItemContext *ctx);

    MermaidStateParser::StateRefContext *source = nullptr;
    MermaidStateParser::StateRefContext *target = nullptr;
    antlr4::tree::TerminalNode *ARROW();
    antlr4::tree::TerminalNode *EOF();
    std::vector<StateRefContext *> stateRef();
    StateRefContext* stateRef(size_t i);
    antlr4::tree::TerminalNode *DESCR();
  };

  class  ClassDefItemContext : public ItemContext {
  public:
    ClassDefItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLASSDEF();
    antlr4::tree::TerminalNode *NAMES();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *REST();
  };

  class  AccTitleItemContext : public ItemContext {
  public:
    AccTitleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *ACC_TITLE();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ACC_TITLE_VALUE();
  };

  class  StyleItemContext : public ItemContext {
  public:
    StyleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *STYLE();
    antlr4::tree::TerminalNode *NAMES();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *REST();
  };

  class  CloseItemContext : public ItemContext {
  public:
    CloseItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *STRUCT_STOP();
  };

  class  PlainItemContext : public ItemContext {
  public:
    PlainItemContext(ItemContext *ctx);

    StateRefContext *stateRef();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *DESCR();
  };

  class  DirectionItemContext : public ItemContext {
  public:
    DirectionItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *DIRECTION();
    antlr4::tree::TerminalNode *EOF();
  };

  class  HeaderItemContext : public ItemContext {
  public:
    HeaderItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *STATE_DIAGRAM();
    antlr4::tree::TerminalNode *EOF();
  };

  class  AccDescrBlockItemContext : public ItemContext {
  public:
    AccDescrBlockItemContext(ItemContext *ctx);

    antlr4::Token *close = nullptr;
    antlr4::tree::TerminalNode *ACC_DESCR_OPEN();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ACC_DESCR_MULTILINE_VALUE();
    antlr4::tree::TerminalNode *ACC_DESCR_CLOSE();
  };

  class  NoteItemContext : public ItemContext {
  public:
    NoteItemContext(ItemContext *ctx);

    antlr4::Token *side = nullptr;
    MermaidStateParser::StateRefContext *target = nullptr;
    antlr4::Token *end = nullptr;
    antlr4::tree::TerminalNode *NOTE_KEYWORD();
    antlr4::tree::TerminalNode *EOF();
    StateRefContext *stateRef();
    antlr4::tree::TerminalNode *DESCR();
    std::vector<antlr4::tree::TerminalNode *> NOTE_BREAK();
    antlr4::tree::TerminalNode* NOTE_BREAK(size_t i);
    antlr4::tree::TerminalNode *LEFT_OF();
    antlr4::tree::TerminalNode *RIGHT_OF();
    std::vector<antlr4::tree::TerminalNode *> NOTE_LINE();
    antlr4::tree::TerminalNode* NOTE_LINE(size_t i);
    antlr4::tree::TerminalNode *END_NOTE();
  };

  class  FloatingNoteItemContext : public ItemContext {
  public:
    FloatingNoteItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *NOTE_KEYWORD();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *AS();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *EOF();
  };

  ItemContext* item();

  class  StateRefContext : public antlr4::ParserRuleContext {
  public:
    antlr4::Token *style = nullptr;
    StateRefContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    antlr4::tree::TerminalNode *EDGE_STATE();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();

   
  };

  StateRefContext* stateRef();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

}  // namespace StructuraSystems::Mermaid
