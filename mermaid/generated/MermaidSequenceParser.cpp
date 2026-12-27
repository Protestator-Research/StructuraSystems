
// Generated from MermaidSequenceParser.g4 by ANTLR 4.13.2



#include "MermaidSequenceParser.h"


using namespace antlrcpp;
using namespace StructuraSystems::Mermaid;

using namespace antlr4;

namespace {

struct MermaidSequenceParserStaticData final {
  MermaidSequenceParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  MermaidSequenceParserStaticData(const MermaidSequenceParserStaticData&) = delete;
  MermaidSequenceParserStaticData(MermaidSequenceParserStaticData&&) = delete;
  MermaidSequenceParserStaticData& operator=(const MermaidSequenceParserStaticData&) = delete;
  MermaidSequenceParserStaticData& operator=(MermaidSequenceParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag mermaidsequenceparserParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<MermaidSequenceParserStaticData> mermaidsequenceparserParserStaticData = nullptr;

void mermaidsequenceparserParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (mermaidsequenceparserParserStaticData != nullptr) {
    return;
  }
#else
  assert(mermaidsequenceparserParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<MermaidSequenceParserStaticData>(
    std::vector<std::string>{
      "item", "blockKeyword", "sectionKeyword", "participantLine", "config", 
      "alias", "actor", "message", "arrow", "note", "activation", "autonumber", 
      "menu"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "'create'", 
      "", "", "", "", "", "", "", "", "", "", "", "", "'end'", "'left of'", 
      "'right of'", "'links'", "'link'", "'properties'", "'details'", "'over'", 
      "'note'", "", "", "", "", "", "", "", "'sequencediagram'", "'autonumber'", 
      "'off'", "','", "'->>'", "'<<->>'", "'-->>'", "'<<-->>'", "'->'", 
      "'-->'", "'-x'", "'--x'", "'-)'", "'--)'", "'--|\\'", "'--|/'", "'--\\\\'", 
      "'--//'", "'/|--'", "'\\|--'", "'//--'", "'\\\\--'", "'-|\\'", "'-|/'", 
      "'-\\\\'", "'-//'", "'/|-'", "'\\|-'", "'//-'", "'\\\\-'", "", "'()'", 
      "", "", "", "'@{'", "", "'as'"
    },
    std::vector<std::string>{
      "", "ACTOR", "NEWLINE", "SEMI", "PLUS", "MINUS", "CONFIG_END_TOKEN", 
      "REST_OF_LINE", "WS", "HASH_COMMENT", "PERCENT_COMMENT", "NUM", "BOX", 
      "PARTICIPANT", "ACTOR_KEYWORD", "CREATE", "DESTROY", "LOOP", "RECT", 
      "OPT", "ALT", "ELSE", "PAR", "PAR_OVER", "AND", "CRITICAL", "OPTION", 
      "BREAK", "END", "LEFT_OF", "RIGHT_OF", "LINKS", "LINK", "PROPERTIES", 
      "DETAILS", "OVER", "NOTE", "ACTIVATE", "DEACTIVATE", "TITLE", "LEGACY_TITLE", 
      "ACC_TITLE", "ACC_DESCR", "ACC_DESCR_OPEN", "SEQUENCE_DIAGRAM", "AUTONUMBER", 
      "OFF", "COMMA", "SOLID_ARROW", "BIDIRECTIONAL_SOLID_ARROW", "DOTTED_ARROW", 
      "BIDIRECTIONAL_DOTTED_ARROW", "SOLID_OPEN_ARROW", "DOTTED_OPEN_ARROW", 
      "SOLID_CROSS", "DOTTED_CROSS", "SOLID_POINT", "DOTTED_POINT", "SOLID_ARROW_TOP_DOTTED", 
      "SOLID_ARROW_BOTTOM_DOTTED", "STICK_ARROW_TOP_DOTTED", "STICK_ARROW_BOTTOM_DOTTED", 
      "SOLID_ARROW_TOP_REVERSE_DOTTED", "SOLID_ARROW_BOTTOM_REVERSE_DOTTED", 
      "STICK_ARROW_TOP_REVERSE_DOTTED", "STICK_ARROW_BOTTOM_REVERSE_DOTTED", 
      "SOLID_ARROW_TOP", "SOLID_ARROW_BOTTOM", "STICK_ARROW_TOP", "STICK_ARROW_BOTTOM", 
      "SOLID_ARROW_TOP_REVERSE", "SOLID_ARROW_BOTTOM_REVERSE", "STICK_ARROW_TOP_REVERSE", 
      "STICK_ARROW_BOTTOM_REVERSE", "TXT", "PARENS", "INVALID", "ID_WS", 
      "ID_HASH_COMMENT", "CONFIG_START", "CONFIG_CONTENT", "AS", "ALIAS_WS", 
      "LINE_WS", "LINE_HASH_COMMENT", "COLOR_WS", "COLOR_HASH_COMMENT", 
      "ACC_TITLE_VALUE", "ACC_DESCR_VALUE", "ACC_DESCR_CLOSE", "ACC_DESCR_MULTILINE_VALUE", 
      "ARROW_END_WS", "SEMI_DEFAULT", "PLUS_DEFAULT", "MINUS_DEFAULT", "CONFIG_END"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,95,164,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,1,0,1,0,1,0,1,0,1,
  	0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,
  	1,0,1,0,1,0,1,0,3,0,53,8,0,1,0,1,0,3,0,57,8,0,1,0,1,0,3,0,61,8,0,1,0,
  	3,0,64,8,0,1,0,1,0,3,0,68,8,0,1,0,1,0,3,0,72,8,0,1,0,1,0,3,0,76,8,0,1,
  	0,3,0,79,8,0,1,1,1,1,1,2,1,2,1,3,1,3,1,3,3,3,88,8,3,1,3,3,3,91,8,3,1,
  	3,1,3,1,3,3,3,96,8,3,1,3,3,3,99,8,3,1,3,1,3,3,3,103,8,3,1,4,1,4,3,4,107,
  	8,4,1,4,1,4,1,5,1,5,3,5,113,8,5,1,6,1,6,1,7,1,7,1,7,1,7,1,7,3,7,122,8,
  	7,1,7,1,7,1,7,3,7,127,8,7,3,7,129,8,7,1,7,1,7,1,7,1,8,1,8,1,9,1,9,1,9,
  	1,9,1,9,1,9,1,9,3,9,143,8,9,3,9,145,8,9,1,9,1,9,1,10,1,10,1,10,1,11,1,
  	11,1,11,3,11,155,8,11,1,11,3,11,158,8,11,1,12,1,12,1,12,1,12,1,12,0,0,
  	13,0,2,4,6,8,10,12,14,16,18,20,22,24,0,8,1,0,39,40,4,0,17,20,22,23,25,
  	25,27,27,3,0,21,21,24,24,26,26,2,0,1,1,32,32,1,0,48,73,1,0,29,30,1,0,
  	37,38,1,0,31,34,190,0,78,1,0,0,0,2,80,1,0,0,0,4,82,1,0,0,0,6,102,1,0,
  	0,0,8,104,1,0,0,0,10,110,1,0,0,0,12,114,1,0,0,0,14,116,1,0,0,0,16,133,
  	1,0,0,0,18,135,1,0,0,0,20,148,1,0,0,0,22,151,1,0,0,0,24,159,1,0,0,0,26,
  	79,5,44,0,0,27,28,3,6,3,0,28,29,5,0,0,1,29,79,1,0,0,0,30,31,5,15,0,0,
  	31,32,3,6,3,0,32,33,5,0,0,1,33,79,1,0,0,0,34,35,3,14,7,0,35,36,5,0,0,
  	1,36,79,1,0,0,0,37,38,3,18,9,0,38,39,5,0,0,1,39,79,1,0,0,0,40,41,3,20,
  	10,0,41,42,5,0,0,1,42,79,1,0,0,0,43,44,3,22,11,0,44,45,5,0,0,1,45,79,
  	1,0,0,0,46,47,3,24,12,0,47,48,5,0,0,1,48,79,1,0,0,0,49,79,7,0,0,0,50,
  	52,5,41,0,0,51,53,5,87,0,0,52,51,1,0,0,0,52,53,1,0,0,0,53,79,1,0,0,0,
  	54,56,5,42,0,0,55,57,5,88,0,0,56,55,1,0,0,0,56,57,1,0,0,0,57,79,1,0,0,
  	0,58,60,5,43,0,0,59,61,5,90,0,0,60,59,1,0,0,0,60,61,1,0,0,0,61,63,1,0,
  	0,0,62,64,5,89,0,0,63,62,1,0,0,0,63,64,1,0,0,0,64,79,1,0,0,0,65,67,5,
  	12,0,0,66,68,5,7,0,0,67,66,1,0,0,0,67,68,1,0,0,0,68,79,1,0,0,0,69,71,
  	3,2,1,0,70,72,5,7,0,0,71,70,1,0,0,0,71,72,1,0,0,0,72,79,1,0,0,0,73,75,
  	3,4,2,0,74,76,5,7,0,0,75,74,1,0,0,0,75,76,1,0,0,0,76,79,1,0,0,0,77,79,
  	5,28,0,0,78,26,1,0,0,0,78,27,1,0,0,0,78,30,1,0,0,0,78,34,1,0,0,0,78,37,
  	1,0,0,0,78,40,1,0,0,0,78,43,1,0,0,0,78,46,1,0,0,0,78,49,1,0,0,0,78,50,
  	1,0,0,0,78,54,1,0,0,0,78,58,1,0,0,0,78,65,1,0,0,0,78,69,1,0,0,0,78,73,
  	1,0,0,0,78,77,1,0,0,0,79,1,1,0,0,0,80,81,7,1,0,0,81,3,1,0,0,0,82,83,7,
  	2,0,0,83,5,1,0,0,0,84,85,5,13,0,0,85,87,5,1,0,0,86,88,3,8,4,0,87,86,1,
  	0,0,0,87,88,1,0,0,0,88,90,1,0,0,0,89,91,3,10,5,0,90,89,1,0,0,0,90,91,
  	1,0,0,0,91,103,1,0,0,0,92,93,5,14,0,0,93,95,5,1,0,0,94,96,3,8,4,0,95,
  	94,1,0,0,0,95,96,1,0,0,0,96,98,1,0,0,0,97,99,3,10,5,0,98,97,1,0,0,0,98,
  	99,1,0,0,0,99,103,1,0,0,0,100,101,5,16,0,0,101,103,3,12,6,0,102,84,1,
  	0,0,0,102,92,1,0,0,0,102,100,1,0,0,0,103,7,1,0,0,0,104,106,5,79,0,0,105,
  	107,5,80,0,0,106,105,1,0,0,0,106,107,1,0,0,0,107,108,1,0,0,0,108,109,
  	5,6,0,0,109,9,1,0,0,0,110,112,5,81,0,0,111,113,5,7,0,0,112,111,1,0,0,
  	0,112,113,1,0,0,0,113,11,1,0,0,0,114,115,7,3,0,0,115,13,1,0,0,0,116,128,
  	3,12,6,0,117,121,3,16,8,0,118,122,5,4,0,0,119,122,5,5,0,0,120,122,5,75,
  	0,0,121,118,1,0,0,0,121,119,1,0,0,0,121,120,1,0,0,0,121,122,1,0,0,0,122,
  	129,1,0,0,0,123,124,5,75,0,0,124,126,3,16,8,0,125,127,5,75,0,0,126,125,
  	1,0,0,0,126,127,1,0,0,0,127,129,1,0,0,0,128,117,1,0,0,0,128,123,1,0,0,
  	0,129,130,1,0,0,0,130,131,3,12,6,0,131,132,5,74,0,0,132,15,1,0,0,0,133,
  	134,7,4,0,0,134,17,1,0,0,0,135,144,5,36,0,0,136,137,7,5,0,0,137,145,3,
  	12,6,0,138,139,5,35,0,0,139,142,3,12,6,0,140,141,5,47,0,0,141,143,3,12,
  	6,0,142,140,1,0,0,0,142,143,1,0,0,0,143,145,1,0,0,0,144,136,1,0,0,0,144,
  	138,1,0,0,0,145,146,1,0,0,0,146,147,5,74,0,0,147,19,1,0,0,0,148,149,7,
  	6,0,0,149,150,3,12,6,0,150,21,1,0,0,0,151,157,5,45,0,0,152,154,5,11,0,
  	0,153,155,5,11,0,0,154,153,1,0,0,0,154,155,1,0,0,0,155,158,1,0,0,0,156,
  	158,5,46,0,0,157,152,1,0,0,0,157,156,1,0,0,0,157,158,1,0,0,0,158,23,1,
  	0,0,0,159,160,7,7,0,0,160,161,3,12,6,0,161,162,5,74,0,0,162,25,1,0,0,
  	0,22,52,56,60,63,67,71,75,78,87,90,95,98,102,106,112,121,126,128,142,
  	144,154,157
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  mermaidsequenceparserParserStaticData = std::move(staticData);
}

}

MermaidSequenceParser::MermaidSequenceParser(TokenStream *input) : MermaidSequenceParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

MermaidSequenceParser::MermaidSequenceParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  MermaidSequenceParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *mermaidsequenceparserParserStaticData->atn, mermaidsequenceparserParserStaticData->decisionToDFA, mermaidsequenceparserParserStaticData->sharedContextCache, options);
}

MermaidSequenceParser::~MermaidSequenceParser() {
  delete _interpreter;
}

const atn::ATN& MermaidSequenceParser::getATN() const {
  return *mermaidsequenceparserParserStaticData->atn;
}

std::string MermaidSequenceParser::getGrammarFileName() const {
  return "MermaidSequenceParser.g4";
}

const std::vector<std::string>& MermaidSequenceParser::getRuleNames() const {
  return mermaidsequenceparserParserStaticData->ruleNames;
}

const dfa::Vocabulary& MermaidSequenceParser::getVocabulary() const {
  return mermaidsequenceparserParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView MermaidSequenceParser::getSerializedATN() const {
  return mermaidsequenceparserParserStaticData->serializedATN;
}


//----------------- ItemContext ------------------------------------------------------------------

MermaidSequenceParser::ItemContext::ItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MermaidSequenceParser::ItemContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleItem;
}

void MermaidSequenceParser::ItemContext::copyFrom(ItemContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- EndItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::EndItemContext::END() {
  return getToken(MermaidSequenceParser::END, 0);
}

MermaidSequenceParser::EndItemContext::EndItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::AccDescrItemContext::ACC_DESCR() {
  return getToken(MermaidSequenceParser::ACC_DESCR, 0);
}

tree::TerminalNode* MermaidSequenceParser::AccDescrItemContext::ACC_DESCR_VALUE() {
  return getToken(MermaidSequenceParser::ACC_DESCR_VALUE, 0);
}

MermaidSequenceParser::AccDescrItemContext::AccDescrItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AutonumberItemContext ------------------------------------------------------------------

MermaidSequenceParser::AutonumberContext* MermaidSequenceParser::AutonumberItemContext::autonumber() {
  return getRuleContext<MermaidSequenceParser::AutonumberContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::AutonumberItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::AutonumberItemContext::AutonumberItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- TitleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::TitleItemContext::TITLE() {
  return getToken(MermaidSequenceParser::TITLE, 0);
}

tree::TerminalNode* MermaidSequenceParser::TitleItemContext::LEGACY_TITLE() {
  return getToken(MermaidSequenceParser::LEGACY_TITLE, 0);
}

MermaidSequenceParser::TitleItemContext::TitleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ParticipantItemContext ------------------------------------------------------------------

MermaidSequenceParser::ParticipantLineContext* MermaidSequenceParser::ParticipantItemContext::participantLine() {
  return getRuleContext<MermaidSequenceParser::ParticipantLineContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::ParticipantItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::ParticipantItemContext::ParticipantItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- SectionItemContext ------------------------------------------------------------------

MermaidSequenceParser::SectionKeywordContext* MermaidSequenceParser::SectionItemContext::sectionKeyword() {
  return getRuleContext<MermaidSequenceParser::SectionKeywordContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::SectionItemContext::REST_OF_LINE() {
  return getToken(MermaidSequenceParser::REST_OF_LINE, 0);
}

MermaidSequenceParser::SectionItemContext::SectionItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- MessageItemContext ------------------------------------------------------------------

MermaidSequenceParser::MessageContext* MermaidSequenceParser::MessageItemContext::message() {
  return getRuleContext<MermaidSequenceParser::MessageContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::MessageItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::MessageItemContext::MessageItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- MenuItemContext ------------------------------------------------------------------

MermaidSequenceParser::MenuContext* MermaidSequenceParser::MenuItemContext::menu() {
  return getRuleContext<MermaidSequenceParser::MenuContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::MenuItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::MenuItemContext::MenuItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccTitleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::AccTitleItemContext::ACC_TITLE() {
  return getToken(MermaidSequenceParser::ACC_TITLE, 0);
}

tree::TerminalNode* MermaidSequenceParser::AccTitleItemContext::ACC_TITLE_VALUE() {
  return getToken(MermaidSequenceParser::ACC_TITLE_VALUE, 0);
}

MermaidSequenceParser::AccTitleItemContext::AccTitleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ActivationItemContext ------------------------------------------------------------------

MermaidSequenceParser::ActivationContext* MermaidSequenceParser::ActivationItemContext::activation() {
  return getRuleContext<MermaidSequenceParser::ActivationContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::ActivationItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::ActivationItemContext::ActivationItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- BoxItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::BoxItemContext::BOX() {
  return getToken(MermaidSequenceParser::BOX, 0);
}

tree::TerminalNode* MermaidSequenceParser::BoxItemContext::REST_OF_LINE() {
  return getToken(MermaidSequenceParser::REST_OF_LINE, 0);
}

MermaidSequenceParser::BoxItemContext::BoxItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- CreateItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::CreateItemContext::CREATE() {
  return getToken(MermaidSequenceParser::CREATE, 0);
}

MermaidSequenceParser::ParticipantLineContext* MermaidSequenceParser::CreateItemContext::participantLine() {
  return getRuleContext<MermaidSequenceParser::ParticipantLineContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::CreateItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::CreateItemContext::CreateItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- HeaderItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::HeaderItemContext::SEQUENCE_DIAGRAM() {
  return getToken(MermaidSequenceParser::SEQUENCE_DIAGRAM, 0);
}

MermaidSequenceParser::HeaderItemContext::HeaderItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrBlockItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::AccDescrBlockItemContext::ACC_DESCR_OPEN() {
  return getToken(MermaidSequenceParser::ACC_DESCR_OPEN, 0);
}

tree::TerminalNode* MermaidSequenceParser::AccDescrBlockItemContext::ACC_DESCR_MULTILINE_VALUE() {
  return getToken(MermaidSequenceParser::ACC_DESCR_MULTILINE_VALUE, 0);
}

tree::TerminalNode* MermaidSequenceParser::AccDescrBlockItemContext::ACC_DESCR_CLOSE() {
  return getToken(MermaidSequenceParser::ACC_DESCR_CLOSE, 0);
}

MermaidSequenceParser::AccDescrBlockItemContext::AccDescrBlockItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- BlockItemContext ------------------------------------------------------------------

MermaidSequenceParser::BlockKeywordContext* MermaidSequenceParser::BlockItemContext::blockKeyword() {
  return getRuleContext<MermaidSequenceParser::BlockKeywordContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::BlockItemContext::REST_OF_LINE() {
  return getToken(MermaidSequenceParser::REST_OF_LINE, 0);
}

MermaidSequenceParser::BlockItemContext::BlockItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- NoteItemContext ------------------------------------------------------------------

MermaidSequenceParser::NoteContext* MermaidSequenceParser::NoteItemContext::note() {
  return getRuleContext<MermaidSequenceParser::NoteContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::NoteItemContext::EOF() {
  return getToken(MermaidSequenceParser::EOF, 0);
}

MermaidSequenceParser::NoteItemContext::NoteItemContext(ItemContext *ctx) { copyFrom(ctx); }


MermaidSequenceParser::ItemContext* MermaidSequenceParser::item() {
  ItemContext *_localctx = _tracker.createInstance<ItemContext>(_ctx, getState());
  enterRule(_localctx, 0, MermaidSequenceParser::RuleItem);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(78);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 7, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::HeaderItemContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(26);
      match(MermaidSequenceParser::SEQUENCE_DIAGRAM);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::ParticipantItemContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(27);
      participantLine();
      setState(28);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::CreateItemContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(30);
      match(MermaidSequenceParser::CREATE);
      setState(31);
      participantLine();
      setState(32);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::MessageItemContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(34);
      message();
      setState(35);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::NoteItemContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(37);
      note();
      setState(38);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::ActivationItemContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(40);
      activation();
      setState(41);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::AutonumberItemContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(43);
      autonumber();
      setState(44);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::MenuItemContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(46);
      menu();
      setState(47);
      match(MermaidSequenceParser::EOF);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::TitleItemContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(49);
      _la = _input->LA(1);
      if (!(_la == MermaidSequenceParser::TITLE

      || _la == MermaidSequenceParser::LEGACY_TITLE)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::AccTitleItemContext>(_localctx);
      enterOuterAlt(_localctx, 10);
      setState(50);
      match(MermaidSequenceParser::ACC_TITLE);
      setState(52);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::ACC_TITLE_VALUE) {
        setState(51);
        match(MermaidSequenceParser::ACC_TITLE_VALUE);
      }
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::AccDescrItemContext>(_localctx);
      enterOuterAlt(_localctx, 11);
      setState(54);
      match(MermaidSequenceParser::ACC_DESCR);
      setState(56);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::ACC_DESCR_VALUE) {
        setState(55);
        match(MermaidSequenceParser::ACC_DESCR_VALUE);
      }
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::AccDescrBlockItemContext>(_localctx);
      enterOuterAlt(_localctx, 12);
      setState(58);
      match(MermaidSequenceParser::ACC_DESCR_OPEN);
      setState(60);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::ACC_DESCR_MULTILINE_VALUE) {
        setState(59);
        match(MermaidSequenceParser::ACC_DESCR_MULTILINE_VALUE);
      }
      setState(63);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::ACC_DESCR_CLOSE) {
        setState(62);
        antlrcpp::downCast<AccDescrBlockItemContext *>(_localctx)->close = match(MermaidSequenceParser::ACC_DESCR_CLOSE);
      }
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::BoxItemContext>(_localctx);
      enterOuterAlt(_localctx, 13);
      setState(65);
      match(MermaidSequenceParser::BOX);
      setState(67);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::REST_OF_LINE) {
        setState(66);
        match(MermaidSequenceParser::REST_OF_LINE);
      }
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::BlockItemContext>(_localctx);
      enterOuterAlt(_localctx, 14);
      setState(69);
      blockKeyword();
      setState(71);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::REST_OF_LINE) {
        setState(70);
        match(MermaidSequenceParser::REST_OF_LINE);
      }
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::SectionItemContext>(_localctx);
      enterOuterAlt(_localctx, 15);
      setState(73);
      sectionKeyword();
      setState(75);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidSequenceParser::REST_OF_LINE) {
        setState(74);
        match(MermaidSequenceParser::REST_OF_LINE);
      }
      break;
    }

    case 16: {
      _localctx = _tracker.createInstance<MermaidSequenceParser::EndItemContext>(_localctx);
      enterOuterAlt(_localctx, 16);
      setState(77);
      match(MermaidSequenceParser::END);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- BlockKeywordContext ------------------------------------------------------------------

MermaidSequenceParser::BlockKeywordContext::BlockKeywordContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::LOOP() {
  return getToken(MermaidSequenceParser::LOOP, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::OPT() {
  return getToken(MermaidSequenceParser::OPT, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::BREAK() {
  return getToken(MermaidSequenceParser::BREAK, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::ALT() {
  return getToken(MermaidSequenceParser::ALT, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::PAR() {
  return getToken(MermaidSequenceParser::PAR, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::PAR_OVER() {
  return getToken(MermaidSequenceParser::PAR_OVER, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::CRITICAL() {
  return getToken(MermaidSequenceParser::CRITICAL, 0);
}

tree::TerminalNode* MermaidSequenceParser::BlockKeywordContext::RECT() {
  return getToken(MermaidSequenceParser::RECT, 0);
}


size_t MermaidSequenceParser::BlockKeywordContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleBlockKeyword;
}


MermaidSequenceParser::BlockKeywordContext* MermaidSequenceParser::blockKeyword() {
  BlockKeywordContext *_localctx = _tracker.createInstance<BlockKeywordContext>(_ctx, getState());
  enterRule(_localctx, 2, MermaidSequenceParser::RuleBlockKeyword);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(80);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 182321152) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SectionKeywordContext ------------------------------------------------------------------

MermaidSequenceParser::SectionKeywordContext::SectionKeywordContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::SectionKeywordContext::ELSE() {
  return getToken(MermaidSequenceParser::ELSE, 0);
}

tree::TerminalNode* MermaidSequenceParser::SectionKeywordContext::AND() {
  return getToken(MermaidSequenceParser::AND, 0);
}

tree::TerminalNode* MermaidSequenceParser::SectionKeywordContext::OPTION() {
  return getToken(MermaidSequenceParser::OPTION, 0);
}


size_t MermaidSequenceParser::SectionKeywordContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleSectionKeyword;
}


MermaidSequenceParser::SectionKeywordContext* MermaidSequenceParser::sectionKeyword() {
  SectionKeywordContext *_localctx = _tracker.createInstance<SectionKeywordContext>(_ctx, getState());
  enterRule(_localctx, 4, MermaidSequenceParser::RuleSectionKeyword);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(82);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 85983232) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParticipantLineContext ------------------------------------------------------------------

MermaidSequenceParser::ParticipantLineContext::ParticipantLineContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MermaidSequenceParser::ParticipantLineContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleParticipantLine;
}

void MermaidSequenceParser::ParticipantLineContext::copyFrom(ParticipantLineContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- ParticipantDeclContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::ParticipantDeclContext::PARTICIPANT() {
  return getToken(MermaidSequenceParser::PARTICIPANT, 0);
}

tree::TerminalNode* MermaidSequenceParser::ParticipantDeclContext::ACTOR() {
  return getToken(MermaidSequenceParser::ACTOR, 0);
}

MermaidSequenceParser::ConfigContext* MermaidSequenceParser::ParticipantDeclContext::config() {
  return getRuleContext<MermaidSequenceParser::ConfigContext>(0);
}

MermaidSequenceParser::AliasContext* MermaidSequenceParser::ParticipantDeclContext::alias() {
  return getRuleContext<MermaidSequenceParser::AliasContext>(0);
}

MermaidSequenceParser::ParticipantDeclContext::ParticipantDeclContext(ParticipantLineContext *ctx) { copyFrom(ctx); }


//----------------- ActorDeclContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::ActorDeclContext::ACTOR_KEYWORD() {
  return getToken(MermaidSequenceParser::ACTOR_KEYWORD, 0);
}

tree::TerminalNode* MermaidSequenceParser::ActorDeclContext::ACTOR() {
  return getToken(MermaidSequenceParser::ACTOR, 0);
}

MermaidSequenceParser::ConfigContext* MermaidSequenceParser::ActorDeclContext::config() {
  return getRuleContext<MermaidSequenceParser::ConfigContext>(0);
}

MermaidSequenceParser::AliasContext* MermaidSequenceParser::ActorDeclContext::alias() {
  return getRuleContext<MermaidSequenceParser::AliasContext>(0);
}

MermaidSequenceParser::ActorDeclContext::ActorDeclContext(ParticipantLineContext *ctx) { copyFrom(ctx); }


//----------------- DestroyDeclContext ------------------------------------------------------------------

tree::TerminalNode* MermaidSequenceParser::DestroyDeclContext::DESTROY() {
  return getToken(MermaidSequenceParser::DESTROY, 0);
}

MermaidSequenceParser::ActorContext* MermaidSequenceParser::DestroyDeclContext::actor() {
  return getRuleContext<MermaidSequenceParser::ActorContext>(0);
}

MermaidSequenceParser::DestroyDeclContext::DestroyDeclContext(ParticipantLineContext *ctx) { copyFrom(ctx); }


MermaidSequenceParser::ParticipantLineContext* MermaidSequenceParser::participantLine() {
  ParticipantLineContext *_localctx = _tracker.createInstance<ParticipantLineContext>(_ctx, getState());
  enterRule(_localctx, 6, MermaidSequenceParser::RuleParticipantLine);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(102);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MermaidSequenceParser::PARTICIPANT: {
        _localctx = _tracker.createInstance<MermaidSequenceParser::ParticipantDeclContext>(_localctx);
        enterOuterAlt(_localctx, 1);
        setState(84);
        match(MermaidSequenceParser::PARTICIPANT);
        setState(85);
        match(MermaidSequenceParser::ACTOR);
        setState(87);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::CONFIG_START) {
          setState(86);
          config();
        }
        setState(90);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::AS) {
          setState(89);
          alias();
        }
        break;
      }

      case MermaidSequenceParser::ACTOR_KEYWORD: {
        _localctx = _tracker.createInstance<MermaidSequenceParser::ActorDeclContext>(_localctx);
        enterOuterAlt(_localctx, 2);
        setState(92);
        match(MermaidSequenceParser::ACTOR_KEYWORD);
        setState(93);
        match(MermaidSequenceParser::ACTOR);
        setState(95);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::CONFIG_START) {
          setState(94);
          config();
        }
        setState(98);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::AS) {
          setState(97);
          alias();
        }
        break;
      }

      case MermaidSequenceParser::DESTROY: {
        _localctx = _tracker.createInstance<MermaidSequenceParser::DestroyDeclContext>(_localctx);
        enterOuterAlt(_localctx, 3);
        setState(100);
        match(MermaidSequenceParser::DESTROY);
        setState(101);
        actor();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ConfigContext ------------------------------------------------------------------

MermaidSequenceParser::ConfigContext::ConfigContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::ConfigContext::CONFIG_START() {
  return getToken(MermaidSequenceParser::CONFIG_START, 0);
}

tree::TerminalNode* MermaidSequenceParser::ConfigContext::CONFIG_END_TOKEN() {
  return getToken(MermaidSequenceParser::CONFIG_END_TOKEN, 0);
}

tree::TerminalNode* MermaidSequenceParser::ConfigContext::CONFIG_CONTENT() {
  return getToken(MermaidSequenceParser::CONFIG_CONTENT, 0);
}


size_t MermaidSequenceParser::ConfigContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleConfig;
}


MermaidSequenceParser::ConfigContext* MermaidSequenceParser::config() {
  ConfigContext *_localctx = _tracker.createInstance<ConfigContext>(_ctx, getState());
  enterRule(_localctx, 8, MermaidSequenceParser::RuleConfig);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(104);
    match(MermaidSequenceParser::CONFIG_START);
    setState(106);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidSequenceParser::CONFIG_CONTENT) {
      setState(105);
      match(MermaidSequenceParser::CONFIG_CONTENT);
    }
    setState(108);
    match(MermaidSequenceParser::CONFIG_END_TOKEN);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AliasContext ------------------------------------------------------------------

MermaidSequenceParser::AliasContext::AliasContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::AliasContext::AS() {
  return getToken(MermaidSequenceParser::AS, 0);
}

tree::TerminalNode* MermaidSequenceParser::AliasContext::REST_OF_LINE() {
  return getToken(MermaidSequenceParser::REST_OF_LINE, 0);
}


size_t MermaidSequenceParser::AliasContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleAlias;
}


MermaidSequenceParser::AliasContext* MermaidSequenceParser::alias() {
  AliasContext *_localctx = _tracker.createInstance<AliasContext>(_ctx, getState());
  enterRule(_localctx, 10, MermaidSequenceParser::RuleAlias);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(110);
    match(MermaidSequenceParser::AS);
    setState(112);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidSequenceParser::REST_OF_LINE) {
      setState(111);
      match(MermaidSequenceParser::REST_OF_LINE);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ActorContext ------------------------------------------------------------------

MermaidSequenceParser::ActorContext::ActorContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::ActorContext::ACTOR() {
  return getToken(MermaidSequenceParser::ACTOR, 0);
}

tree::TerminalNode* MermaidSequenceParser::ActorContext::LINK() {
  return getToken(MermaidSequenceParser::LINK, 0);
}


size_t MermaidSequenceParser::ActorContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleActor;
}


MermaidSequenceParser::ActorContext* MermaidSequenceParser::actor() {
  ActorContext *_localctx = _tracker.createInstance<ActorContext>(_ctx, getState());
  enterRule(_localctx, 12, MermaidSequenceParser::RuleActor);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(114);
    _la = _input->LA(1);
    if (!(_la == MermaidSequenceParser::ACTOR

    || _la == MermaidSequenceParser::LINK)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MessageContext ------------------------------------------------------------------

MermaidSequenceParser::MessageContext::MessageContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::MessageContext::TXT() {
  return getToken(MermaidSequenceParser::TXT, 0);
}

std::vector<MermaidSequenceParser::ActorContext *> MermaidSequenceParser::MessageContext::actor() {
  return getRuleContexts<MermaidSequenceParser::ActorContext>();
}

MermaidSequenceParser::ActorContext* MermaidSequenceParser::MessageContext::actor(size_t i) {
  return getRuleContext<MermaidSequenceParser::ActorContext>(i);
}

MermaidSequenceParser::ArrowContext* MermaidSequenceParser::MessageContext::arrow() {
  return getRuleContext<MermaidSequenceParser::ArrowContext>(0);
}

std::vector<tree::TerminalNode *> MermaidSequenceParser::MessageContext::PARENS() {
  return getTokens(MermaidSequenceParser::PARENS);
}

tree::TerminalNode* MermaidSequenceParser::MessageContext::PARENS(size_t i) {
  return getToken(MermaidSequenceParser::PARENS, i);
}

tree::TerminalNode* MermaidSequenceParser::MessageContext::PLUS() {
  return getToken(MermaidSequenceParser::PLUS, 0);
}

tree::TerminalNode* MermaidSequenceParser::MessageContext::MINUS() {
  return getToken(MermaidSequenceParser::MINUS, 0);
}


size_t MermaidSequenceParser::MessageContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleMessage;
}


MermaidSequenceParser::MessageContext* MermaidSequenceParser::message() {
  MessageContext *_localctx = _tracker.createInstance<MessageContext>(_ctx, getState());
  enterRule(_localctx, 14, MermaidSequenceParser::RuleMessage);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(116);
    antlrcpp::downCast<MessageContext *>(_localctx)->from = actor();
    setState(128);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MermaidSequenceParser::SOLID_ARROW:
      case MermaidSequenceParser::BIDIRECTIONAL_SOLID_ARROW:
      case MermaidSequenceParser::DOTTED_ARROW:
      case MermaidSequenceParser::BIDIRECTIONAL_DOTTED_ARROW:
      case MermaidSequenceParser::SOLID_OPEN_ARROW:
      case MermaidSequenceParser::DOTTED_OPEN_ARROW:
      case MermaidSequenceParser::SOLID_CROSS:
      case MermaidSequenceParser::DOTTED_CROSS:
      case MermaidSequenceParser::SOLID_POINT:
      case MermaidSequenceParser::DOTTED_POINT:
      case MermaidSequenceParser::SOLID_ARROW_TOP_DOTTED:
      case MermaidSequenceParser::SOLID_ARROW_BOTTOM_DOTTED:
      case MermaidSequenceParser::STICK_ARROW_TOP_DOTTED:
      case MermaidSequenceParser::STICK_ARROW_BOTTOM_DOTTED:
      case MermaidSequenceParser::SOLID_ARROW_TOP_REVERSE_DOTTED:
      case MermaidSequenceParser::SOLID_ARROW_BOTTOM_REVERSE_DOTTED:
      case MermaidSequenceParser::STICK_ARROW_TOP_REVERSE_DOTTED:
      case MermaidSequenceParser::STICK_ARROW_BOTTOM_REVERSE_DOTTED:
      case MermaidSequenceParser::SOLID_ARROW_TOP:
      case MermaidSequenceParser::SOLID_ARROW_BOTTOM:
      case MermaidSequenceParser::STICK_ARROW_TOP:
      case MermaidSequenceParser::STICK_ARROW_BOTTOM:
      case MermaidSequenceParser::SOLID_ARROW_TOP_REVERSE:
      case MermaidSequenceParser::SOLID_ARROW_BOTTOM_REVERSE:
      case MermaidSequenceParser::STICK_ARROW_TOP_REVERSE:
      case MermaidSequenceParser::STICK_ARROW_BOTTOM_REVERSE: {
        setState(117);
        arrow();
        setState(121);
        _errHandler->sync(this);
        switch (_input->LA(1)) {
          case MermaidSequenceParser::PLUS: {
            setState(118);
            match(MermaidSequenceParser::PLUS);
            break;
          }

          case MermaidSequenceParser::MINUS: {
            setState(119);
            match(MermaidSequenceParser::MINUS);
            break;
          }

          case MermaidSequenceParser::PARENS: {
            setState(120);
            antlrcpp::downCast<MessageContext *>(_localctx)->targetParens = match(MermaidSequenceParser::PARENS);
            break;
          }

          case MermaidSequenceParser::ACTOR:
          case MermaidSequenceParser::LINK: {
            break;
          }

        default:
          break;
        }
        break;
      }

      case MermaidSequenceParser::PARENS: {
        setState(123);
        antlrcpp::downCast<MessageContext *>(_localctx)->sourceParens = match(MermaidSequenceParser::PARENS);
        setState(124);
        arrow();
        setState(126);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::PARENS) {
          setState(125);
          antlrcpp::downCast<MessageContext *>(_localctx)->bothParens = match(MermaidSequenceParser::PARENS);
        }
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(130);
    antlrcpp::downCast<MessageContext *>(_localctx)->to = actor();
    setState(131);
    match(MermaidSequenceParser::TXT);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ArrowContext ------------------------------------------------------------------

MermaidSequenceParser::ArrowContext::ArrowContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW() {
  return getToken(MermaidSequenceParser::SOLID_ARROW, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::BIDIRECTIONAL_SOLID_ARROW() {
  return getToken(MermaidSequenceParser::BIDIRECTIONAL_SOLID_ARROW, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::DOTTED_ARROW() {
  return getToken(MermaidSequenceParser::DOTTED_ARROW, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::BIDIRECTIONAL_DOTTED_ARROW() {
  return getToken(MermaidSequenceParser::BIDIRECTIONAL_DOTTED_ARROW, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_OPEN_ARROW() {
  return getToken(MermaidSequenceParser::SOLID_OPEN_ARROW, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::DOTTED_OPEN_ARROW() {
  return getToken(MermaidSequenceParser::DOTTED_OPEN_ARROW, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_CROSS() {
  return getToken(MermaidSequenceParser::SOLID_CROSS, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::DOTTED_CROSS() {
  return getToken(MermaidSequenceParser::DOTTED_CROSS, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_POINT() {
  return getToken(MermaidSequenceParser::SOLID_POINT, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::DOTTED_POINT() {
  return getToken(MermaidSequenceParser::DOTTED_POINT, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_TOP_DOTTED() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_TOP_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_BOTTOM_DOTTED() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_BOTTOM_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_TOP_DOTTED() {
  return getToken(MermaidSequenceParser::STICK_ARROW_TOP_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_BOTTOM_DOTTED() {
  return getToken(MermaidSequenceParser::STICK_ARROW_BOTTOM_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_TOP_REVERSE_DOTTED() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_TOP_REVERSE_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_BOTTOM_REVERSE_DOTTED() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_BOTTOM_REVERSE_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_TOP_REVERSE_DOTTED() {
  return getToken(MermaidSequenceParser::STICK_ARROW_TOP_REVERSE_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_BOTTOM_REVERSE_DOTTED() {
  return getToken(MermaidSequenceParser::STICK_ARROW_BOTTOM_REVERSE_DOTTED, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_TOP() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_TOP, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_BOTTOM() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_BOTTOM, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_TOP() {
  return getToken(MermaidSequenceParser::STICK_ARROW_TOP, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_BOTTOM() {
  return getToken(MermaidSequenceParser::STICK_ARROW_BOTTOM, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_TOP_REVERSE() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_TOP_REVERSE, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::SOLID_ARROW_BOTTOM_REVERSE() {
  return getToken(MermaidSequenceParser::SOLID_ARROW_BOTTOM_REVERSE, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_TOP_REVERSE() {
  return getToken(MermaidSequenceParser::STICK_ARROW_TOP_REVERSE, 0);
}

tree::TerminalNode* MermaidSequenceParser::ArrowContext::STICK_ARROW_BOTTOM_REVERSE() {
  return getToken(MermaidSequenceParser::STICK_ARROW_BOTTOM_REVERSE, 0);
}


size_t MermaidSequenceParser::ArrowContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleArrow;
}


MermaidSequenceParser::ArrowContext* MermaidSequenceParser::arrow() {
  ArrowContext *_localctx = _tracker.createInstance<ArrowContext>(_ctx, getState());
  enterRule(_localctx, 16, MermaidSequenceParser::RuleArrow);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(133);
    _la = _input->LA(1);
    if (!(((((_la - 48) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 48)) & 67108863) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NoteContext ------------------------------------------------------------------

MermaidSequenceParser::NoteContext::NoteContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::NoteContext::NOTE() {
  return getToken(MermaidSequenceParser::NOTE, 0);
}

tree::TerminalNode* MermaidSequenceParser::NoteContext::TXT() {
  return getToken(MermaidSequenceParser::TXT, 0);
}

std::vector<MermaidSequenceParser::ActorContext *> MermaidSequenceParser::NoteContext::actor() {
  return getRuleContexts<MermaidSequenceParser::ActorContext>();
}

MermaidSequenceParser::ActorContext* MermaidSequenceParser::NoteContext::actor(size_t i) {
  return getRuleContext<MermaidSequenceParser::ActorContext>(i);
}

tree::TerminalNode* MermaidSequenceParser::NoteContext::OVER() {
  return getToken(MermaidSequenceParser::OVER, 0);
}

tree::TerminalNode* MermaidSequenceParser::NoteContext::LEFT_OF() {
  return getToken(MermaidSequenceParser::LEFT_OF, 0);
}

tree::TerminalNode* MermaidSequenceParser::NoteContext::RIGHT_OF() {
  return getToken(MermaidSequenceParser::RIGHT_OF, 0);
}

tree::TerminalNode* MermaidSequenceParser::NoteContext::COMMA() {
  return getToken(MermaidSequenceParser::COMMA, 0);
}


size_t MermaidSequenceParser::NoteContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleNote;
}


MermaidSequenceParser::NoteContext* MermaidSequenceParser::note() {
  NoteContext *_localctx = _tracker.createInstance<NoteContext>(_ctx, getState());
  enterRule(_localctx, 18, MermaidSequenceParser::RuleNote);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(135);
    match(MermaidSequenceParser::NOTE);
    setState(144);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MermaidSequenceParser::LEFT_OF:
      case MermaidSequenceParser::RIGHT_OF: {
        setState(136);
        _la = _input->LA(1);
        if (!(_la == MermaidSequenceParser::LEFT_OF

        || _la == MermaidSequenceParser::RIGHT_OF)) {
        _errHandler->recoverInline(this);
        }
        else {
          _errHandler->reportMatch(this);
          consume();
        }
        setState(137);
        actor();
        break;
      }

      case MermaidSequenceParser::OVER: {
        setState(138);
        match(MermaidSequenceParser::OVER);
        setState(139);
        actor();
        setState(142);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::COMMA) {
          setState(140);
          match(MermaidSequenceParser::COMMA);
          setState(141);
          actor();
        }
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(146);
    match(MermaidSequenceParser::TXT);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ActivationContext ------------------------------------------------------------------

MermaidSequenceParser::ActivationContext::ActivationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MermaidSequenceParser::ActorContext* MermaidSequenceParser::ActivationContext::actor() {
  return getRuleContext<MermaidSequenceParser::ActorContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::ActivationContext::ACTIVATE() {
  return getToken(MermaidSequenceParser::ACTIVATE, 0);
}

tree::TerminalNode* MermaidSequenceParser::ActivationContext::DEACTIVATE() {
  return getToken(MermaidSequenceParser::DEACTIVATE, 0);
}


size_t MermaidSequenceParser::ActivationContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleActivation;
}


MermaidSequenceParser::ActivationContext* MermaidSequenceParser::activation() {
  ActivationContext *_localctx = _tracker.createInstance<ActivationContext>(_ctx, getState());
  enterRule(_localctx, 20, MermaidSequenceParser::RuleActivation);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(148);
    _la = _input->LA(1);
    if (!(_la == MermaidSequenceParser::ACTIVATE

    || _la == MermaidSequenceParser::DEACTIVATE)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(149);
    actor();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AutonumberContext ------------------------------------------------------------------

MermaidSequenceParser::AutonumberContext::AutonumberContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidSequenceParser::AutonumberContext::AUTONUMBER() {
  return getToken(MermaidSequenceParser::AUTONUMBER, 0);
}

std::vector<tree::TerminalNode *> MermaidSequenceParser::AutonumberContext::NUM() {
  return getTokens(MermaidSequenceParser::NUM);
}

tree::TerminalNode* MermaidSequenceParser::AutonumberContext::NUM(size_t i) {
  return getToken(MermaidSequenceParser::NUM, i);
}

tree::TerminalNode* MermaidSequenceParser::AutonumberContext::OFF() {
  return getToken(MermaidSequenceParser::OFF, 0);
}


size_t MermaidSequenceParser::AutonumberContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleAutonumber;
}


MermaidSequenceParser::AutonumberContext* MermaidSequenceParser::autonumber() {
  AutonumberContext *_localctx = _tracker.createInstance<AutonumberContext>(_ctx, getState());
  enterRule(_localctx, 22, MermaidSequenceParser::RuleAutonumber);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(151);
    match(MermaidSequenceParser::AUTONUMBER);
    setState(157);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MermaidSequenceParser::NUM: {
        setState(152);
        match(MermaidSequenceParser::NUM);
        setState(154);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidSequenceParser::NUM) {
          setState(153);
          match(MermaidSequenceParser::NUM);
        }
        break;
      }

      case MermaidSequenceParser::OFF: {
        setState(156);
        match(MermaidSequenceParser::OFF);
        break;
      }

      case MermaidSequenceParser::EOF: {
        break;
      }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MenuContext ------------------------------------------------------------------

MermaidSequenceParser::MenuContext::MenuContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MermaidSequenceParser::ActorContext* MermaidSequenceParser::MenuContext::actor() {
  return getRuleContext<MermaidSequenceParser::ActorContext>(0);
}

tree::TerminalNode* MermaidSequenceParser::MenuContext::TXT() {
  return getToken(MermaidSequenceParser::TXT, 0);
}

tree::TerminalNode* MermaidSequenceParser::MenuContext::LINKS() {
  return getToken(MermaidSequenceParser::LINKS, 0);
}

tree::TerminalNode* MermaidSequenceParser::MenuContext::LINK() {
  return getToken(MermaidSequenceParser::LINK, 0);
}

tree::TerminalNode* MermaidSequenceParser::MenuContext::PROPERTIES() {
  return getToken(MermaidSequenceParser::PROPERTIES, 0);
}

tree::TerminalNode* MermaidSequenceParser::MenuContext::DETAILS() {
  return getToken(MermaidSequenceParser::DETAILS, 0);
}


size_t MermaidSequenceParser::MenuContext::getRuleIndex() const {
  return MermaidSequenceParser::RuleMenu;
}


MermaidSequenceParser::MenuContext* MermaidSequenceParser::menu() {
  MenuContext *_localctx = _tracker.createInstance<MenuContext>(_ctx, getState());
  enterRule(_localctx, 24, MermaidSequenceParser::RuleMenu);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(159);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 32212254720) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(160);
    actor();
    setState(161);
    match(MermaidSequenceParser::TXT);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void MermaidSequenceParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  mermaidsequenceparserParserInitialize();
#else
  ::antlr4::internal::call_once(mermaidsequenceparserParserOnceFlag, mermaidsequenceparserParserInitialize);
#endif
}
