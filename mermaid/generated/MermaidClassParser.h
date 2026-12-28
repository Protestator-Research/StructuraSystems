
// Generated from MermaidClassParser.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidClassParser : public antlr4::Parser {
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
    RuleItem = 0, RuleClassDeclaration = 1, RuleRelation = 2, RuleEndName = 3, 
    RuleAnnotation = 4, RuleGeneric = 5, RuleName = 6
  };

  explicit MermaidClassParser(antlr4::TokenStream *input);

  MermaidClassParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~MermaidClassParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ItemContext;
  class ClassDeclarationContext;
  class RelationContext;
  class EndNameContext;
  class AnnotationContext;
  class GenericContext;
  class NameContext; 

  class  ItemContext : public antlr4::ParserRuleContext {
  public:
    ItemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    ItemContext() = default;
    void copyFrom(ItemContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  ClickItemContext : public ItemContext {
  public:
    ClickItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLICK();
    NameContext *name();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *CALL();
    antlr4::tree::TerminalNode *HREF();
    std::vector<antlr4::tree::TerminalNode *> STRING();
    antlr4::tree::TerminalNode* STRING(size_t i);
    antlr4::tree::TerminalNode *LINK_TARGET();
  };

  class  BodyItemContext : public ItemContext {
  public:
    BodyItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *MEMBER();
    antlr4::tree::TerminalNode *EOF();
  };

  class  AccDescrItemContext : public ItemContext {
  public:
    AccDescrItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *ACC_DESCR();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ACC_DESCR_VALUE();
  };

  class  CallbackItemContext : public ItemContext {
  public:
    CallbackItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CALLBACK();
    NameContext *name();
    std::vector<antlr4::tree::TerminalNode *> STRING();
    antlr4::tree::TerminalNode* STRING(size_t i);
    antlr4::tree::TerminalNode *EOF();
  };

  class  LinkItemContext : public ItemContext {
  public:
    LinkItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *LINK();
    NameContext *name();
    std::vector<antlr4::tree::TerminalNode *> STRING();
    antlr4::tree::TerminalNode* STRING(size_t i);
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *LINK_TARGET();
  };

  class  MemberItemContext : public ItemContext {
  public:
    MemberItemContext(ItemContext *ctx);

    NameContext *name();
    antlr4::tree::TerminalNode *LABEL();
    antlr4::tree::TerminalNode *EOF();
    GenericContext *generic();
  };

  class  ClassDefItemContext : public ItemContext {
  public:
    ClassDefItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLASSDEF();
    antlr4::tree::TerminalNode *STYLE_NAMES();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *STYLES();
  };

  class  ClassItemContext : public ItemContext {
  public:
    ClassItemContext(ItemContext *ctx);

    ClassDeclarationContext *classDeclaration();
    antlr4::tree::TerminalNode *EOF();
  };

  class  AccTitleItemContext : public ItemContext {
  public:
    AccTitleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *ACC_TITLE();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ACC_TITLE_VALUE();
  };

  class  CssClassItemContext : public ItemContext {
  public:
    CssClassItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CSSCLASS();
    antlr4::tree::TerminalNode *STRING();
    NameContext *name();
    antlr4::tree::TerminalNode *EOF();
  };

  class  BareItemContext : public ItemContext {
  public:
    BareItemContext(ItemContext *ctx);

    MermaidClassParser::NameContext *style = nullptr;
    std::vector<NameContext *> name();
    NameContext* name(size_t i);
    antlr4::tree::TerminalNode *EOF();
    GenericContext *generic();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();
  };

  class  StyleItemContext : public ItemContext {
  public:
    StyleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *STYLE();
    antlr4::tree::TerminalNode *STYLE_NAMES();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *STYLES();
  };

  class  CloseItemContext : public ItemContext {
  public:
    CloseItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *STRUCT_STOP();
  };

  class  NoteForItemContext : public ItemContext {
  public:
    NoteForItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *NOTE_FOR();
    NameContext *name();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *EOF();
    GenericContext *generic();
  };

  class  DirectionItemContext : public ItemContext {
  public:
    DirectionItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *DIRECTION();
    antlr4::tree::TerminalNode *EOF();
  };

  class  NamespaceItemContext : public ItemContext {
  public:
    NamespaceItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *NAMESPACE();
    NameContext *name();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *LBRACKET();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *RBRACKET();
    antlr4::tree::TerminalNode *STRUCT_START();
  };

  class  HeaderItemContext : public ItemContext {
  public:
    HeaderItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CLASS_DIAGRAM();
    antlr4::tree::TerminalNode *EOF();
  };

  class  AnnotationItemContext : public ItemContext {
  public:
    AnnotationItemContext(ItemContext *ctx);

    AnnotationContext *annotation();
    NameContext *name();
    antlr4::tree::TerminalNode *EOF();
    GenericContext *generic();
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

    antlr4::tree::TerminalNode *NOTE();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *EOF();
  };

  class  RelationItemContext : public ItemContext {
  public:
    RelationItemContext(ItemContext *ctx);

    RelationContext *relation();
    antlr4::tree::TerminalNode *EOF();
  };

  ItemContext* item();

  class  ClassDeclarationContext : public antlr4::ParserRuleContext {
  public:
    MermaidClassParser::NameContext *style = nullptr;
    antlr4::Token *open = nullptr;
    ClassDeclarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CLASS();
    std::vector<NameContext *> name();
    NameContext* name(size_t i);
    GenericContext *generic();
    antlr4::tree::TerminalNode *LBRACKET();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *RBRACKET();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();
    AnnotationContext *annotation();
    antlr4::tree::TerminalNode *STRUCT_START();

   
  };

  ClassDeclarationContext* classDeclaration();

  class  RelationContext : public antlr4::ParserRuleContext {
  public:
    MermaidClassParser::EndNameContext *from = nullptr;
    antlr4::Token *fromMultiplicity = nullptr;
    antlr4::Token *toMultiplicity = nullptr;
    MermaidClassParser::EndNameContext *to = nullptr;
    RelationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *RELATION();
    std::vector<EndNameContext *> endName();
    EndNameContext* endName(size_t i);
    antlr4::tree::TerminalNode *LABEL();
    std::vector<antlr4::tree::TerminalNode *> STRING();
    antlr4::tree::TerminalNode* STRING(size_t i);

   
  };

  RelationContext* relation();

  class  EndNameContext : public antlr4::ParserRuleContext {
  public:
    MermaidClassParser::NameContext *style = nullptr;
    EndNameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<NameContext *> name();
    NameContext* name(size_t i);
    GenericContext *generic();
    antlr4::tree::TerminalNode *STYLE_SEPARATOR();

   
  };

  EndNameContext* endName();

  class  AnnotationContext : public antlr4::ParserRuleContext {
  public:
    AnnotationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ANNOTATION();

   
  };

  AnnotationContext* annotation();

  class  GenericContext : public antlr4::ParserRuleContext {
  public:
    GenericContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GENERIC();

   
  };

  GenericContext* generic();

  class  NameContext : public antlr4::ParserRuleContext {
  public:
    NameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NAME();
    antlr4::tree::TerminalNode *BACKTICK();
    antlr4::tree::TerminalNode *CLASS();
    antlr4::tree::TerminalNode *NAMESPACE();
    antlr4::tree::TerminalNode *NOTE();
    antlr4::tree::TerminalNode *CLASSDEF();
    antlr4::tree::TerminalNode *STYLE();
    antlr4::tree::TerminalNode *CSSCLASS();
    antlr4::tree::TerminalNode *CLICK();
    antlr4::tree::TerminalNode *LINK();
    antlr4::tree::TerminalNode *CALLBACK();
    antlr4::tree::TerminalNode *HREF();
    antlr4::tree::TerminalNode *LINK_TARGET();
    antlr4::tree::TerminalNode *CLASS_DIAGRAM();

   
  };

  NameContext* name();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

}  // namespace StructuraSystems::Mermaid
