
// Generated from MermaidErParser.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidErParser : public antlr4::Parser {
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
    RuleItem = 0, RuleStatement = 1, RuleEndpoint = 2, RuleEntityName = 3, 
    RuleCardinality = 4, RuleLine = 5, RuleRole = 6, RuleIdList = 7, RuleBlock = 8, 
    RuleAttribute = 9
  };

  explicit MermaidErParser(antlr4::TokenStream *input);

  MermaidErParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~MermaidErParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ItemContext;
  class StatementContext;
  class EndpointContext;
  class EntityNameContext;
  class CardinalityContext;
  class LineContext;
  class RoleContext;
  class IdListContext;
  class BlockContext;
  class AttributeContext; 

  class  ItemContext : public antlr4::ParserRuleContext {
  public:
    ItemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    std::vector<StatementContext *> statement();
    StatementContext* statement(size_t i);

   
  };

  ItemContext* item();

  class  StatementContext : public antlr4::ParserRuleContext {
  public:
    StatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    StatementContext() = default;
    void copyFrom(StatementContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  EndStatementContext : public StatementContext {
  public:
    EndStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *END();
  };

  class  DirectionStatementContext : public StatementContext {
  public:
    DirectionStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *DIRECTION();
  };

  class  EmptyStatementContext : public StatementContext {
  public:
    EmptyStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *SEMI();
  };

  class  HeaderStatementContext : public StatementContext {
  public:
    HeaderStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *ER_DIAGRAM();
  };

  class  SubgraphStatementContext : public StatementContext {
  public:
    SubgraphStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *SUBGRAPH();
    std::vector<EntityNameContext *> entityName();
    EntityNameContext* entityName(size_t i);
    antlr4::tree::TerminalNode *SQUARE_OPEN();
    antlr4::tree::TerminalNode *SQUARE_CLOSE();
  };

  class  StyleStatementContext : public StatementContext {
  public:
    StyleStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *STYLE();
    antlr4::tree::TerminalNode *NAMES();
    antlr4::tree::TerminalNode *REST();
  };

  class  ClassStatementContext : public StatementContext {
  public:
    ClassStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *CLASS();
    std::vector<IdListContext *> idList();
    IdListContext* idList(size_t i);
  };

  class  RelationshipStatementContext : public StatementContext {
  public:
    RelationshipStatementContext(StatementContext *ctx);

    std::vector<EndpointContext *> endpoint();
    EndpointContext* endpoint(size_t i);
    std::vector<CardinalityContext *> cardinality();
    CardinalityContext* cardinality(size_t i);
    LineContext *line();
    antlr4::tree::TerminalNode *COLON();
    RoleContext *role();
  };

  class  AccDescrBlockStatementContext : public StatementContext {
  public:
    AccDescrBlockStatementContext(StatementContext *ctx);

    antlr4::Token *close = nullptr;
    antlr4::tree::TerminalNode *ACC_DESCR_OPEN();
    antlr4::tree::TerminalNode *ACC_DESCR_MULTILINE_VALUE();
    antlr4::tree::TerminalNode *ACC_DESCR_CLOSE();
  };

  class  ClassDefStatementContext : public StatementContext {
  public:
    ClassDefStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *CLASSDEF();
    antlr4::tree::TerminalNode *NAMES();
    antlr4::tree::TerminalNode *REST();
  };

  class  EntityStatementContext : public StatementContext {
  public:
    EntityStatementContext(StatementContext *ctx);

    MermaidErParser::EntityNameContext *alias = nullptr;
    std::vector<EntityNameContext *> entityName();
    EntityNameContext* entityName(size_t i);
    antlr4::tree::TerminalNode *SQUARE_OPEN();
    antlr4::tree::TerminalNode *SQUARE_CLOSE();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();
    IdListContext *idList();
    BlockContext *block();
  };

  class  AccDescrStatementContext : public StatementContext {
  public:
    AccDescrStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *ACC_DESCR();
    antlr4::tree::TerminalNode *ACC_DESCR_VALUE();
  };

  class  AccTitleStatementContext : public StatementContext {
  public:
    AccTitleStatementContext(StatementContext *ctx);

    antlr4::tree::TerminalNode *ACC_TITLE();
    antlr4::tree::TerminalNode *ACC_TITLE_VALUE();
  };

  StatementContext* statement();

  class  EndpointContext : public antlr4::ParserRuleContext {
  public:
    EndpointContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    EntityNameContext *entityName();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();
    IdListContext *idList();

   
  };

  EndpointContext* endpoint();

  class  EntityNameContext : public antlr4::ParserRuleContext {
  public:
    EntityNameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NAME();
    antlr4::tree::TerminalNode *ENTITY_NAME();

   
  };

  EntityNameContext* entityName();

  class  CardinalityContext : public antlr4::ParserRuleContext {
  public:
    CardinalityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ZERO_OR_ONE();
    antlr4::tree::TerminalNode *ZERO_OR_MORE();
    antlr4::tree::TerminalNode *ONE_OR_MORE();
    antlr4::tree::TerminalNode *ONLY_ONE();
    antlr4::tree::TerminalNode *MD_PARENT();

   
  };

  CardinalityContext* cardinality();

  class  LineContext : public antlr4::ParserRuleContext {
  public:
    LineContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *IDENTIFYING();
    antlr4::tree::TerminalNode *NON_IDENTIFYING();

   
  };

  LineContext* line();

  class  RoleContext : public antlr4::ParserRuleContext {
  public:
    RoleContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *WORD();
    antlr4::tree::TerminalNode *ENTITY_NAME();
    antlr4::tree::TerminalNode *NAME();

   
  };

  RoleContext* role();

  class  IdListContext : public antlr4::ParserRuleContext {
  public:
    IdListContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> NAME();
    antlr4::tree::TerminalNode* NAME(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);

   
  };

  IdListContext* idList();

  class  BlockContext : public antlr4::ParserRuleContext {
  public:
    BlockContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *BLOCK_START();
    antlr4::tree::TerminalNode *BLOCK_STOP();
    std::vector<AttributeContext *> attribute();
    AttributeContext* attribute(size_t i);

   
  };

  BlockContext* block();

  class  AttributeContext : public antlr4::ParserRuleContext {
  public:
    antlr4::Token *type = nullptr;
    antlr4::Token *name = nullptr;
    AttributeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> ATTRIBUTE_WORD();
    antlr4::tree::TerminalNode* ATTRIBUTE_WORD(size_t i);
    antlr4::tree::TerminalNode *QMARK();
    std::vector<antlr4::tree::TerminalNode *> ATTRIBUTE_KEY();
    antlr4::tree::TerminalNode* ATTRIBUTE_KEY(size_t i);
    antlr4::tree::TerminalNode *ATTRIBUTE_COMMENT();
    std::vector<antlr4::tree::TerminalNode *> BLOCK_COMMA();
    antlr4::tree::TerminalNode* BLOCK_COMMA(size_t i);

   
  };

  AttributeContext* attribute();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

}  // namespace StructuraSystems::Mermaid
