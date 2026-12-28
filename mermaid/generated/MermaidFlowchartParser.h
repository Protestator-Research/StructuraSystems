
// Generated from MermaidFlowchartParser.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidFlowchartParser : public antlr4::Parser {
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
    RuleItem = 0, RuleSubgraphHead = 1, RuleSubgraphWord = 2, RuleChain = 3, 
    RuleGroup = 4, RuleNode = 5, RuleShapeData = 6, RuleShape = 7, RuleLink = 8, 
    RuleLabelText = 9
  };

  explicit MermaidFlowchartParser(antlr4::TokenStream *input);

  MermaidFlowchartParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~MermaidFlowchartParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ItemContext;
  class SubgraphHeadContext;
  class SubgraphWordContext;
  class ChainContext;
  class GroupContext;
  class NodeContext;
  class ShapeDataContext;
  class ShapeContext;
  class LinkContext;
  class LabelTextContext; 

  class  ItemContext : public antlr4::ParserRuleContext {
  public:
    ItemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    ItemContext() = default;
    void copyFrom(ItemContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  EndItemContext : public ItemContext {
  public:
    EndItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *END();
    antlr4::tree::TerminalNode *EOF();
  };

  class  ClickItemContext : public ItemContext {
  public:
    ClickItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLICK();
    antlr4::tree::TerminalNode *EOF();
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

  class  ClassDefItemContext : public ItemContext {
  public:
    ClassDefItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLASSDEF();
    antlr4::tree::TerminalNode *NAMES();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *REST();
  };

  class  LinkStyleItemContext : public ItemContext {
  public:
    LinkStyleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *LINKSTYLE();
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

  class  SubgraphItemContext : public ItemContext {
  public:
    SubgraphItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *SUBGRAPH();
    antlr4::tree::TerminalNode *EOF();
    SubgraphHeadContext *subgraphHead();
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

    antlr4::tree::TerminalNode *GRAPH();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *DIR();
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

  class  ChainItemContext : public ItemContext {
  public:
    ChainItemContext(ItemContext *ctx);

    ChainContext *chain();
    antlr4::tree::TerminalNode *EOF();
  };

  ItemContext* item();

  class  SubgraphHeadContext : public antlr4::ParserRuleContext {
  public:
    SubgraphHeadContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<SubgraphWordContext *> subgraphWord();
    SubgraphWordContext* subgraphWord(size_t i);
    antlr4::tree::TerminalNode *OPEN_SQUARE();
    LabelTextContext *labelText();
    antlr4::tree::TerminalNode *CLOSE_SQUARE();
    antlr4::tree::TerminalNode *STRING();

   
  };

  SubgraphHeadContext* subgraphHead();

  class  SubgraphWordContext : public antlr4::ParserRuleContext {
  public:
    SubgraphWordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NAME();

   
  };

  SubgraphWordContext* subgraphWord();

  class  ChainContext : public antlr4::ParserRuleContext {
  public:
    ChainContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<GroupContext *> group();
    GroupContext* group(size_t i);
    std::vector<LinkContext *> link();
    LinkContext* link(size_t i);

   
  };

  ChainContext* chain();

  class  GroupContext : public antlr4::ParserRuleContext {
  public:
    GroupContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<NodeContext *> node();
    NodeContext* node(size_t i);
    std::vector<antlr4::tree::TerminalNode *> AMP();
    antlr4::tree::TerminalNode* AMP(size_t i);

   
  };

  GroupContext* group();

  class  NodeContext : public antlr4::ParserRuleContext {
  public:
    antlr4::Token *style = nullptr;
    NodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> NAME();
    antlr4::tree::TerminalNode* NAME(size_t i);
    ShapeContext *shape();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();
    ShapeDataContext *shapeData();

   
  };

  NodeContext* node();

  class  ShapeDataContext : public antlr4::ParserRuleContext {
  public:
    ShapeDataContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SHAPE_DATA();
    antlr4::tree::TerminalNode *DATA_CLOSE();
    std::vector<antlr4::tree::TerminalNode *> DATA_TEXT();
    antlr4::tree::TerminalNode* DATA_TEXT(size_t i);
    std::vector<antlr4::tree::TerminalNode *> DATA_STRING();
    antlr4::tree::TerminalNode* DATA_STRING(size_t i);

   
  };

  ShapeDataContext* shapeData();

  class  ShapeContext : public antlr4::ParserRuleContext {
  public:
    ShapeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_DOUBLE_CIRCLE();
    LabelTextContext *labelText();
    antlr4::tree::TerminalNode *CLOSE_DOUBLE_CIRCLE();
    antlr4::tree::TerminalNode *OPEN_CIRCLE();
    antlr4::tree::TerminalNode *CLOSE_CIRCLE();
    std::vector<antlr4::tree::TerminalNode *> OPEN_ROUND();
    antlr4::tree::TerminalNode* OPEN_ROUND(size_t i);
    std::vector<antlr4::tree::TerminalNode *> CLOSE_ROUND();
    antlr4::tree::TerminalNode* CLOSE_ROUND(size_t i);
    antlr4::tree::TerminalNode *OPEN_STADIUM();
    antlr4::tree::TerminalNode *CLOSE_STADIUM();
    antlr4::tree::TerminalNode *OPEN_CYLINDER();
    antlr4::tree::TerminalNode *CLOSE_CYLINDER();
    antlr4::tree::TerminalNode *OPEN_SUBROUTINE();
    antlr4::tree::TerminalNode *CLOSE_SUBROUTINE();
    antlr4::tree::TerminalNode *OPEN_ELLIPSE();
    antlr4::tree::TerminalNode *ELLIPSE_CLOSE();
    antlr4::tree::TerminalNode *OPEN_TRAPEZOID();
    antlr4::tree::TerminalNode *TRAPEZOID_CLOSE();
    antlr4::tree::TerminalNode *INV_TRAPEZOID_CLOSE();
    antlr4::tree::TerminalNode *OPEN_INV_TRAPEZOID();
    antlr4::tree::TerminalNode *OPEN_SQUARE();
    antlr4::tree::TerminalNode *CLOSE_SQUARE();
    antlr4::tree::TerminalNode *OPEN_HEXAGON();
    antlr4::tree::TerminalNode *CLOSE_HEXAGON();
    antlr4::tree::TerminalNode *OPEN_DIAMOND();
    antlr4::tree::TerminalNode *CLOSE_DIAMOND();
    antlr4::tree::TerminalNode *OPEN_ODD();

   
  };

  ShapeContext* shape();

  class  LinkContext : public antlr4::ParserRuleContext {
  public:
    antlr4::Token *id = nullptr;
    antlr4::Token *open = nullptr;
    antlr4::Token *close = nullptr;
    LinkContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *LINK();
    antlr4::tree::TerminalNode *PIPE();
    LabelTextContext *labelText();
    antlr4::tree::TerminalNode *CLOSE_PIPE();
    antlr4::tree::TerminalNode *LINK_ID();
    antlr4::tree::TerminalNode *START_LINK();

   
  };

  LinkContext* link();

  class  LabelTextContext : public antlr4::ParserRuleContext {
  public:
    LabelTextContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> TEXT();
    antlr4::tree::TerminalNode* TEXT(size_t i);
    std::vector<antlr4::tree::TerminalNode *> STRING();
    antlr4::tree::TerminalNode* STRING(size_t i);

   
  };

  LabelTextContext* labelText();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

}  // namespace StructuraSystems::Mermaid
