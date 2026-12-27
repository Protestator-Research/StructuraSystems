
// Generated from MermaidSequenceParser.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidSequenceParser : public antlr4::Parser {
public:
  enum {
    ACTOR = 1, NEWLINE = 2, SEMI = 3, PLUS = 4, MINUS = 5, CONFIG_END_TOKEN = 6, 
    REST_OF_LINE = 7, WS = 8, HASH_COMMENT = 9, PERCENT_COMMENT = 10, NUM = 11, 
    BOX = 12, PARTICIPANT = 13, ACTOR_KEYWORD = 14, CREATE = 15, DESTROY = 16, 
    LOOP = 17, RECT = 18, OPT = 19, ALT = 20, ELSE = 21, PAR = 22, PAR_OVER = 23, 
    AND = 24, CRITICAL = 25, OPTION = 26, BREAK = 27, END = 28, LEFT_OF = 29, 
    RIGHT_OF = 30, LINKS = 31, LINK = 32, PROPERTIES = 33, DETAILS = 34, 
    OVER = 35, NOTE = 36, ACTIVATE = 37, DEACTIVATE = 38, TITLE = 39, LEGACY_TITLE = 40, 
    ACC_TITLE = 41, ACC_DESCR = 42, ACC_DESCR_OPEN = 43, SEQUENCE_DIAGRAM = 44, 
    AUTONUMBER = 45, OFF = 46, COMMA = 47, SOLID_ARROW = 48, BIDIRECTIONAL_SOLID_ARROW = 49, 
    DOTTED_ARROW = 50, BIDIRECTIONAL_DOTTED_ARROW = 51, SOLID_OPEN_ARROW = 52, 
    DOTTED_OPEN_ARROW = 53, SOLID_CROSS = 54, DOTTED_CROSS = 55, SOLID_POINT = 56, 
    DOTTED_POINT = 57, SOLID_ARROW_TOP_DOTTED = 58, SOLID_ARROW_BOTTOM_DOTTED = 59, 
    STICK_ARROW_TOP_DOTTED = 60, STICK_ARROW_BOTTOM_DOTTED = 61, SOLID_ARROW_TOP_REVERSE_DOTTED = 62, 
    SOLID_ARROW_BOTTOM_REVERSE_DOTTED = 63, STICK_ARROW_TOP_REVERSE_DOTTED = 64, 
    STICK_ARROW_BOTTOM_REVERSE_DOTTED = 65, SOLID_ARROW_TOP = 66, SOLID_ARROW_BOTTOM = 67, 
    STICK_ARROW_TOP = 68, STICK_ARROW_BOTTOM = 69, SOLID_ARROW_TOP_REVERSE = 70, 
    SOLID_ARROW_BOTTOM_REVERSE = 71, STICK_ARROW_TOP_REVERSE = 72, STICK_ARROW_BOTTOM_REVERSE = 73, 
    TXT = 74, PARENS = 75, INVALID = 76, ID_WS = 77, ID_HASH_COMMENT = 78, 
    CONFIG_START = 79, CONFIG_CONTENT = 80, AS = 81, ALIAS_WS = 82, LINE_WS = 83, 
    LINE_HASH_COMMENT = 84, COLOR_WS = 85, COLOR_HASH_COMMENT = 86, ACC_TITLE_VALUE = 87, 
    ACC_DESCR_VALUE = 88, ACC_DESCR_CLOSE = 89, ACC_DESCR_MULTILINE_VALUE = 90, 
    ARROW_END_WS = 91, SEMI_DEFAULT = 92, PLUS_DEFAULT = 93, MINUS_DEFAULT = 94, 
    CONFIG_END = 95
  };

  enum {
    RuleItem = 0, RuleBlockKeyword = 1, RuleSectionKeyword = 2, RuleParticipantLine = 3, 
    RuleConfig = 4, RuleAlias = 5, RuleActor = 6, RuleMessage = 7, RuleArrow = 8, 
    RuleNote = 9, RuleActivation = 10, RuleAutonumber = 11, RuleMenu = 12
  };

  explicit MermaidSequenceParser(antlr4::TokenStream *input);

  MermaidSequenceParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~MermaidSequenceParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ItemContext;
  class BlockKeywordContext;
  class SectionKeywordContext;
  class ParticipantLineContext;
  class ConfigContext;
  class AliasContext;
  class ActorContext;
  class MessageContext;
  class ArrowContext;
  class NoteContext;
  class ActivationContext;
  class AutonumberContext;
  class MenuContext; 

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
  };

  class  AccDescrItemContext : public ItemContext {
  public:
    AccDescrItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *ACC_DESCR();
    antlr4::tree::TerminalNode *ACC_DESCR_VALUE();
  };

  class  AutonumberItemContext : public ItemContext {
  public:
    AutonumberItemContext(ItemContext *ctx);

    AutonumberContext *autonumber();
    antlr4::tree::TerminalNode *EOF();
  };

  class  TitleItemContext : public ItemContext {
  public:
    TitleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *TITLE();
    antlr4::tree::TerminalNode *LEGACY_TITLE();
  };

  class  ParticipantItemContext : public ItemContext {
  public:
    ParticipantItemContext(ItemContext *ctx);

    ParticipantLineContext *participantLine();
    antlr4::tree::TerminalNode *EOF();
  };

  class  SectionItemContext : public ItemContext {
  public:
    SectionItemContext(ItemContext *ctx);

    SectionKeywordContext *sectionKeyword();
    antlr4::tree::TerminalNode *REST_OF_LINE();
  };

  class  MessageItemContext : public ItemContext {
  public:
    MessageItemContext(ItemContext *ctx);

    MessageContext *message();
    antlr4::tree::TerminalNode *EOF();
  };

  class  MenuItemContext : public ItemContext {
  public:
    MenuItemContext(ItemContext *ctx);

    MenuContext *menu();
    antlr4::tree::TerminalNode *EOF();
  };

  class  AccTitleItemContext : public ItemContext {
  public:
    AccTitleItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *ACC_TITLE();
    antlr4::tree::TerminalNode *ACC_TITLE_VALUE();
  };

  class  ActivationItemContext : public ItemContext {
  public:
    ActivationItemContext(ItemContext *ctx);

    ActivationContext *activation();
    antlr4::tree::TerminalNode *EOF();
  };

  class  BoxItemContext : public ItemContext {
  public:
    BoxItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *BOX();
    antlr4::tree::TerminalNode *REST_OF_LINE();
  };

  class  CreateItemContext : public ItemContext {
  public:
    CreateItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *CREATE();
    ParticipantLineContext *participantLine();
    antlr4::tree::TerminalNode *EOF();
  };

  class  HeaderItemContext : public ItemContext {
  public:
    HeaderItemContext(ItemContext *ctx);

    antlr4::tree::TerminalNode *SEQUENCE_DIAGRAM();
  };

  class  AccDescrBlockItemContext : public ItemContext {
  public:
    AccDescrBlockItemContext(ItemContext *ctx);

    antlr4::Token *close = nullptr;
    antlr4::tree::TerminalNode *ACC_DESCR_OPEN();
    antlr4::tree::TerminalNode *ACC_DESCR_MULTILINE_VALUE();
    antlr4::tree::TerminalNode *ACC_DESCR_CLOSE();
  };

  class  BlockItemContext : public ItemContext {
  public:
    BlockItemContext(ItemContext *ctx);

    BlockKeywordContext *blockKeyword();
    antlr4::tree::TerminalNode *REST_OF_LINE();
  };

  class  NoteItemContext : public ItemContext {
  public:
    NoteItemContext(ItemContext *ctx);

    NoteContext *note();
    antlr4::tree::TerminalNode *EOF();
  };

  ItemContext* item();

  class  BlockKeywordContext : public antlr4::ParserRuleContext {
  public:
    BlockKeywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *LOOP();
    antlr4::tree::TerminalNode *OPT();
    antlr4::tree::TerminalNode *BREAK();
    antlr4::tree::TerminalNode *ALT();
    antlr4::tree::TerminalNode *PAR();
    antlr4::tree::TerminalNode *PAR_OVER();
    antlr4::tree::TerminalNode *CRITICAL();
    antlr4::tree::TerminalNode *RECT();

   
  };

  BlockKeywordContext* blockKeyword();

  class  SectionKeywordContext : public antlr4::ParserRuleContext {
  public:
    SectionKeywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ELSE();
    antlr4::tree::TerminalNode *AND();
    antlr4::tree::TerminalNode *OPTION();

   
  };

  SectionKeywordContext* sectionKeyword();

  class  ParticipantLineContext : public antlr4::ParserRuleContext {
  public:
    ParticipantLineContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    ParticipantLineContext() = default;
    void copyFrom(ParticipantLineContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  ParticipantDeclContext : public ParticipantLineContext {
  public:
    ParticipantDeclContext(ParticipantLineContext *ctx);

    antlr4::tree::TerminalNode *PARTICIPANT();
    antlr4::tree::TerminalNode *ACTOR();
    ConfigContext *config();
    AliasContext *alias();
  };

  class  ActorDeclContext : public ParticipantLineContext {
  public:
    ActorDeclContext(ParticipantLineContext *ctx);

    antlr4::tree::TerminalNode *ACTOR_KEYWORD();
    antlr4::tree::TerminalNode *ACTOR();
    ConfigContext *config();
    AliasContext *alias();
  };

  class  DestroyDeclContext : public ParticipantLineContext {
  public:
    DestroyDeclContext(ParticipantLineContext *ctx);

    antlr4::tree::TerminalNode *DESTROY();
    ActorContext *actor();
  };

  ParticipantLineContext* participantLine();

  class  ConfigContext : public antlr4::ParserRuleContext {
  public:
    ConfigContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CONFIG_START();
    antlr4::tree::TerminalNode *CONFIG_END_TOKEN();
    antlr4::tree::TerminalNode *CONFIG_CONTENT();

   
  };

  ConfigContext* config();

  class  AliasContext : public antlr4::ParserRuleContext {
  public:
    AliasContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *AS();
    antlr4::tree::TerminalNode *REST_OF_LINE();

   
  };

  AliasContext* alias();

  class  ActorContext : public antlr4::ParserRuleContext {
  public:
    ActorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ACTOR();
    antlr4::tree::TerminalNode *LINK();

   
  };

  ActorContext* actor();

  class  MessageContext : public antlr4::ParserRuleContext {
  public:
    MermaidSequenceParser::ActorContext *from = nullptr;
    antlr4::Token *targetParens = nullptr;
    antlr4::Token *sourceParens = nullptr;
    antlr4::Token *bothParens = nullptr;
    MermaidSequenceParser::ActorContext *to = nullptr;
    MessageContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *TXT();
    std::vector<ActorContext *> actor();
    ActorContext* actor(size_t i);
    ArrowContext *arrow();
    std::vector<antlr4::tree::TerminalNode *> PARENS();
    antlr4::tree::TerminalNode* PARENS(size_t i);
    antlr4::tree::TerminalNode *PLUS();
    antlr4::tree::TerminalNode *MINUS();

   
  };

  MessageContext* message();

  class  ArrowContext : public antlr4::ParserRuleContext {
  public:
    ArrowContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SOLID_ARROW();
    antlr4::tree::TerminalNode *BIDIRECTIONAL_SOLID_ARROW();
    antlr4::tree::TerminalNode *DOTTED_ARROW();
    antlr4::tree::TerminalNode *BIDIRECTIONAL_DOTTED_ARROW();
    antlr4::tree::TerminalNode *SOLID_OPEN_ARROW();
    antlr4::tree::TerminalNode *DOTTED_OPEN_ARROW();
    antlr4::tree::TerminalNode *SOLID_CROSS();
    antlr4::tree::TerminalNode *DOTTED_CROSS();
    antlr4::tree::TerminalNode *SOLID_POINT();
    antlr4::tree::TerminalNode *DOTTED_POINT();
    antlr4::tree::TerminalNode *SOLID_ARROW_TOP_DOTTED();
    antlr4::tree::TerminalNode *SOLID_ARROW_BOTTOM_DOTTED();
    antlr4::tree::TerminalNode *STICK_ARROW_TOP_DOTTED();
    antlr4::tree::TerminalNode *STICK_ARROW_BOTTOM_DOTTED();
    antlr4::tree::TerminalNode *SOLID_ARROW_TOP_REVERSE_DOTTED();
    antlr4::tree::TerminalNode *SOLID_ARROW_BOTTOM_REVERSE_DOTTED();
    antlr4::tree::TerminalNode *STICK_ARROW_TOP_REVERSE_DOTTED();
    antlr4::tree::TerminalNode *STICK_ARROW_BOTTOM_REVERSE_DOTTED();
    antlr4::tree::TerminalNode *SOLID_ARROW_TOP();
    antlr4::tree::TerminalNode *SOLID_ARROW_BOTTOM();
    antlr4::tree::TerminalNode *STICK_ARROW_TOP();
    antlr4::tree::TerminalNode *STICK_ARROW_BOTTOM();
    antlr4::tree::TerminalNode *SOLID_ARROW_TOP_REVERSE();
    antlr4::tree::TerminalNode *SOLID_ARROW_BOTTOM_REVERSE();
    antlr4::tree::TerminalNode *STICK_ARROW_TOP_REVERSE();
    antlr4::tree::TerminalNode *STICK_ARROW_BOTTOM_REVERSE();

   
  };

  ArrowContext* arrow();

  class  NoteContext : public antlr4::ParserRuleContext {
  public:
    NoteContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NOTE();
    antlr4::tree::TerminalNode *TXT();
    std::vector<ActorContext *> actor();
    ActorContext* actor(size_t i);
    antlr4::tree::TerminalNode *OVER();
    antlr4::tree::TerminalNode *LEFT_OF();
    antlr4::tree::TerminalNode *RIGHT_OF();
    antlr4::tree::TerminalNode *COMMA();

   
  };

  NoteContext* note();

  class  ActivationContext : public antlr4::ParserRuleContext {
  public:
    ActivationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ActorContext *actor();
    antlr4::tree::TerminalNode *ACTIVATE();
    antlr4::tree::TerminalNode *DEACTIVATE();

   
  };

  ActivationContext* activation();

  class  AutonumberContext : public antlr4::ParserRuleContext {
  public:
    AutonumberContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *AUTONUMBER();
    std::vector<antlr4::tree::TerminalNode *> NUM();
    antlr4::tree::TerminalNode* NUM(size_t i);
    antlr4::tree::TerminalNode *OFF();

   
  };

  AutonumberContext* autonumber();

  class  MenuContext : public antlr4::ParserRuleContext {
  public:
    MenuContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ActorContext *actor();
    antlr4::tree::TerminalNode *TXT();
    antlr4::tree::TerminalNode *LINKS();
    antlr4::tree::TerminalNode *LINK();
    antlr4::tree::TerminalNode *PROPERTIES();
    antlr4::tree::TerminalNode *DETAILS();

   
  };

  MenuContext* menu();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

}  // namespace StructuraSystems::Mermaid
