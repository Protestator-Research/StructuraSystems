
// Generated from MermaidStateParser.g4 by ANTLR 4.13.2



#include "MermaidStateParser.h"


using namespace antlrcpp;
using namespace StructuraSystems::Mermaid;

using namespace antlr4;

namespace {

struct MermaidStateParserStaticData final {
  MermaidStateParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  MermaidStateParserStaticData(const MermaidStateParserStaticData&) = delete;
  MermaidStateParserStaticData(MermaidStateParserStaticData&&) = delete;
  MermaidStateParserStaticData& operator=(const MermaidStateParserStaticData&) = delete;
  MermaidStateParserStaticData& operator=(MermaidStateParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag mermaidstateparserParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<MermaidStateParserStaticData> mermaidstateparserParserStaticData = nullptr;

void mermaidstateparserParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (mermaidstateparserParserStaticData != nullptr) {
    return;
  }
#else
  assert(mermaidstateparserParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<MermaidStateParserStaticData>(
    std::vector<std::string>{
      "item", "stateRef"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
      "", "", "", "", "", "", "", "", "'-->'", "'--'", "", "", "", "", "", 
      "", "", "", "", "", "", "'\\n'", "", "", "", "", "", "", "", "", "", 
      "':'"
    },
    std::vector<std::string>{
      "", "NEWLINE", "ID", "STRING", "DESCR", "STYLE_SEPARATOR", "STRUCT_START", 
      "STRUCT_STOP", "WS", "PERCENT_COMMENT", "HASH_COMMENT", "STATE_DIAGRAM", 
      "ACC_TITLE", "ACC_DESCR", "ACC_DESCR_OPEN", "DIRECTION", "HIDE_EMPTY", 
      "SCALE", "STATE_KEYWORD", "NOTE_KEYWORD", "CLASSDEF", "CLASS_KEYWORD", 
      "STYLE", "CLICK", "EDGE_STATE", "ARROW", "CONCURRENT", "INVALID", 
      "STATE_WS", "STATE_COMMENT", "AS", "STEREOTYPE", "NOTE_WS", "LEFT_OF", 
      "RIGHT_OF", "TARGET_WS", "END_NOTE", "NOTE_LINE", "NOTE_BREAK", "NAMES_WS", 
      "NAMES", "REST_WS", "REST", "ACC_TITLE_VALUE", "ACC_DESCR_VALUE", 
      "ACC_DESCR_CLOSE", "ACC_DESCR_MULTILINE_VALUE", "SEPARATOR", "EMPTY_DESCR", 
      "OPEN_BRACE", "CLOSE_BRACE"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,50,121,2,0,7,0,2,1,7,1,1,0,1,0,3,0,7,8,0,1,0,1,0,1,0,1,0,3,0,13,8,
  	0,1,0,1,0,1,0,1,0,3,0,19,8,0,1,0,1,0,1,0,1,0,1,0,3,0,26,8,0,1,0,1,0,1,
  	0,3,0,31,8,0,1,0,3,0,34,8,0,1,0,3,0,37,8,0,1,0,3,0,40,8,0,1,0,1,0,1,0,
  	1,0,1,0,1,0,1,0,3,0,49,8,0,1,0,1,0,1,0,1,0,5,0,55,8,0,10,0,12,0,58,9,
  	0,1,0,3,0,61,8,0,3,0,63,8,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,
  	0,1,0,3,0,77,8,0,1,0,1,0,1,0,1,0,3,0,83,8,0,1,0,1,0,1,0,1,0,3,0,89,8,
  	0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,3,0,98,8,0,1,0,1,0,1,0,3,0,103,8,0,1,0,
  	1,0,1,0,3,0,108,8,0,1,0,3,0,111,8,0,1,0,3,0,114,8,0,1,1,1,1,1,1,3,1,119,
  	8,1,1,1,0,0,2,0,2,0,3,1,0,37,38,1,0,16,17,2,0,2,2,24,24,154,0,113,1,0,
  	0,0,2,115,1,0,0,0,4,6,5,11,0,0,5,7,5,0,0,1,6,5,1,0,0,0,6,7,1,0,0,0,7,
  	114,1,0,0,0,8,9,3,2,1,0,9,10,5,25,0,0,10,12,3,2,1,0,11,13,5,4,0,0,12,
  	11,1,0,0,0,12,13,1,0,0,0,13,14,1,0,0,0,14,15,5,0,0,1,15,114,1,0,0,0,16,
  	18,3,2,1,0,17,19,5,4,0,0,18,17,1,0,0,0,18,19,1,0,0,0,19,20,1,0,0,0,20,
  	21,5,0,0,1,21,114,1,0,0,0,22,25,5,18,0,0,23,24,5,3,0,0,24,26,5,30,0,0,
  	25,23,1,0,0,0,25,26,1,0,0,0,26,27,1,0,0,0,27,30,5,2,0,0,28,29,5,5,0,0,
  	29,31,5,2,0,0,30,28,1,0,0,0,30,31,1,0,0,0,31,33,1,0,0,0,32,34,5,31,0,
  	0,33,32,1,0,0,0,33,34,1,0,0,0,34,36,1,0,0,0,35,37,5,4,0,0,36,35,1,0,0,
  	0,36,37,1,0,0,0,37,39,1,0,0,0,38,40,5,6,0,0,39,38,1,0,0,0,39,40,1,0,0,
  	0,40,41,1,0,0,0,41,114,5,0,0,1,42,114,5,7,0,0,43,44,5,26,0,0,44,114,5,
  	0,0,1,45,48,5,19,0,0,46,49,5,33,0,0,47,49,5,34,0,0,48,46,1,0,0,0,48,47,
  	1,0,0,0,49,50,1,0,0,0,50,62,3,2,1,0,51,63,5,4,0,0,52,56,5,38,0,0,53,55,
  	7,0,0,0,54,53,1,0,0,0,55,58,1,0,0,0,56,54,1,0,0,0,56,57,1,0,0,0,57,60,
  	1,0,0,0,58,56,1,0,0,0,59,61,5,36,0,0,60,59,1,0,0,0,60,61,1,0,0,0,61,63,
  	1,0,0,0,62,51,1,0,0,0,62,52,1,0,0,0,63,64,1,0,0,0,64,65,5,0,0,1,65,114,
  	1,0,0,0,66,67,5,19,0,0,67,68,5,3,0,0,68,69,5,30,0,0,69,70,5,2,0,0,70,
  	114,5,0,0,1,71,72,5,15,0,0,72,114,5,0,0,1,73,74,5,20,0,0,74,76,5,40,0,
  	0,75,77,5,42,0,0,76,75,1,0,0,0,76,77,1,0,0,0,77,78,1,0,0,0,78,114,5,0,
  	0,1,79,80,5,21,0,0,80,82,5,40,0,0,81,83,5,42,0,0,82,81,1,0,0,0,82,83,
  	1,0,0,0,83,84,1,0,0,0,84,114,5,0,0,1,85,86,5,22,0,0,86,88,5,40,0,0,87,
  	89,5,42,0,0,88,87,1,0,0,0,88,89,1,0,0,0,89,90,1,0,0,0,90,114,5,0,0,1,
  	91,92,5,23,0,0,92,114,5,0,0,1,93,94,7,1,0,0,94,114,5,0,0,1,95,97,5,12,
  	0,0,96,98,5,43,0,0,97,96,1,0,0,0,97,98,1,0,0,0,98,99,1,0,0,0,99,114,5,
  	0,0,1,100,102,5,13,0,0,101,103,5,44,0,0,102,101,1,0,0,0,102,103,1,0,0,
  	0,103,104,1,0,0,0,104,114,5,0,0,1,105,107,5,14,0,0,106,108,5,46,0,0,107,
  	106,1,0,0,0,107,108,1,0,0,0,108,110,1,0,0,0,109,111,5,45,0,0,110,109,
  	1,0,0,0,110,111,1,0,0,0,111,112,1,0,0,0,112,114,5,0,0,1,113,4,1,0,0,0,
  	113,8,1,0,0,0,113,16,1,0,0,0,113,22,1,0,0,0,113,42,1,0,0,0,113,43,1,0,
  	0,0,113,45,1,0,0,0,113,66,1,0,0,0,113,71,1,0,0,0,113,73,1,0,0,0,113,79,
  	1,0,0,0,113,85,1,0,0,0,113,91,1,0,0,0,113,93,1,0,0,0,113,95,1,0,0,0,113,
  	100,1,0,0,0,113,105,1,0,0,0,114,1,1,0,0,0,115,118,7,2,0,0,116,117,5,5,
  	0,0,117,119,5,2,0,0,118,116,1,0,0,0,118,119,1,0,0,0,119,3,1,0,0,0,21,
  	6,12,18,25,30,33,36,39,48,56,60,62,76,82,88,97,102,107,110,113,118
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  mermaidstateparserParserStaticData = std::move(staticData);
}

}

MermaidStateParser::MermaidStateParser(TokenStream *input) : MermaidStateParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

MermaidStateParser::MermaidStateParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  MermaidStateParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *mermaidstateparserParserStaticData->atn, mermaidstateparserParserStaticData->decisionToDFA, mermaidstateparserParserStaticData->sharedContextCache, options);
}

MermaidStateParser::~MermaidStateParser() {
  delete _interpreter;
}

const atn::ATN& MermaidStateParser::getATN() const {
  return *mermaidstateparserParserStaticData->atn;
}

std::string MermaidStateParser::getGrammarFileName() const {
  return "MermaidStateParser.g4";
}

const std::vector<std::string>& MermaidStateParser::getRuleNames() const {
  return mermaidstateparserParserStaticData->ruleNames;
}

const dfa::Vocabulary& MermaidStateParser::getVocabulary() const {
  return mermaidstateparserParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView MermaidStateParser::getSerializedATN() const {
  return mermaidstateparserParserStaticData->serializedATN;
}


//----------------- ItemContext ------------------------------------------------------------------

MermaidStateParser::ItemContext::ItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MermaidStateParser::ItemContext::getRuleIndex() const {
  return MermaidStateParser::RuleItem;
}

void MermaidStateParser::ItemContext::copyFrom(ItemContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- DividerItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::DividerItemContext::CONCURRENT() {
  return getToken(MermaidStateParser::CONCURRENT, 0);
}

tree::TerminalNode* MermaidStateParser::DividerItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

MermaidStateParser::DividerItemContext::DividerItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClickItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::ClickItemContext::CLICK() {
  return getToken(MermaidStateParser::CLICK, 0);
}

tree::TerminalNode* MermaidStateParser::ClickItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

MermaidStateParser::ClickItemContext::ClickItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- DeclarationItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::STATE_KEYWORD() {
  return getToken(MermaidStateParser::STATE_KEYWORD, 0);
}

std::vector<tree::TerminalNode *> MermaidStateParser::DeclarationItemContext::ID() {
  return getTokens(MermaidStateParser::ID);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::ID(size_t i) {
  return getToken(MermaidStateParser::ID, i);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::STRING() {
  return getToken(MermaidStateParser::STRING, 0);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::AS() {
  return getToken(MermaidStateParser::AS, 0);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::STYLE_SEPARATOR() {
  return getToken(MermaidStateParser::STYLE_SEPARATOR, 0);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::STEREOTYPE() {
  return getToken(MermaidStateParser::STEREOTYPE, 0);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::DESCR() {
  return getToken(MermaidStateParser::DESCR, 0);
}

tree::TerminalNode* MermaidStateParser::DeclarationItemContext::STRUCT_START() {
  return getToken(MermaidStateParser::STRUCT_START, 0);
}

MermaidStateParser::DeclarationItemContext::DeclarationItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- IgnoredItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::IgnoredItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::IgnoredItemContext::HIDE_EMPTY() {
  return getToken(MermaidStateParser::HIDE_EMPTY, 0);
}

tree::TerminalNode* MermaidStateParser::IgnoredItemContext::SCALE() {
  return getToken(MermaidStateParser::SCALE, 0);
}

MermaidStateParser::IgnoredItemContext::IgnoredItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::AccDescrItemContext::ACC_DESCR() {
  return getToken(MermaidStateParser::ACC_DESCR, 0);
}

tree::TerminalNode* MermaidStateParser::AccDescrItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::AccDescrItemContext::ACC_DESCR_VALUE() {
  return getToken(MermaidStateParser::ACC_DESCR_VALUE, 0);
}

MermaidStateParser::AccDescrItemContext::AccDescrItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClassApplyItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::ClassApplyItemContext::CLASS_KEYWORD() {
  return getToken(MermaidStateParser::CLASS_KEYWORD, 0);
}

tree::TerminalNode* MermaidStateParser::ClassApplyItemContext::NAMES() {
  return getToken(MermaidStateParser::NAMES, 0);
}

tree::TerminalNode* MermaidStateParser::ClassApplyItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::ClassApplyItemContext::REST() {
  return getToken(MermaidStateParser::REST, 0);
}

MermaidStateParser::ClassApplyItemContext::ClassApplyItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- TransitionItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::TransitionItemContext::ARROW() {
  return getToken(MermaidStateParser::ARROW, 0);
}

tree::TerminalNode* MermaidStateParser::TransitionItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

std::vector<MermaidStateParser::StateRefContext *> MermaidStateParser::TransitionItemContext::stateRef() {
  return getRuleContexts<MermaidStateParser::StateRefContext>();
}

MermaidStateParser::StateRefContext* MermaidStateParser::TransitionItemContext::stateRef(size_t i) {
  return getRuleContext<MermaidStateParser::StateRefContext>(i);
}

tree::TerminalNode* MermaidStateParser::TransitionItemContext::DESCR() {
  return getToken(MermaidStateParser::DESCR, 0);
}

MermaidStateParser::TransitionItemContext::TransitionItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClassDefItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::ClassDefItemContext::CLASSDEF() {
  return getToken(MermaidStateParser::CLASSDEF, 0);
}

tree::TerminalNode* MermaidStateParser::ClassDefItemContext::NAMES() {
  return getToken(MermaidStateParser::NAMES, 0);
}

tree::TerminalNode* MermaidStateParser::ClassDefItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::ClassDefItemContext::REST() {
  return getToken(MermaidStateParser::REST, 0);
}

MermaidStateParser::ClassDefItemContext::ClassDefItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccTitleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::AccTitleItemContext::ACC_TITLE() {
  return getToken(MermaidStateParser::ACC_TITLE, 0);
}

tree::TerminalNode* MermaidStateParser::AccTitleItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::AccTitleItemContext::ACC_TITLE_VALUE() {
  return getToken(MermaidStateParser::ACC_TITLE_VALUE, 0);
}

MermaidStateParser::AccTitleItemContext::AccTitleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- StyleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::StyleItemContext::STYLE() {
  return getToken(MermaidStateParser::STYLE, 0);
}

tree::TerminalNode* MermaidStateParser::StyleItemContext::NAMES() {
  return getToken(MermaidStateParser::NAMES, 0);
}

tree::TerminalNode* MermaidStateParser::StyleItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::StyleItemContext::REST() {
  return getToken(MermaidStateParser::REST, 0);
}

MermaidStateParser::StyleItemContext::StyleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- CloseItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::CloseItemContext::STRUCT_STOP() {
  return getToken(MermaidStateParser::STRUCT_STOP, 0);
}

MermaidStateParser::CloseItemContext::CloseItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- PlainItemContext ------------------------------------------------------------------

MermaidStateParser::StateRefContext* MermaidStateParser::PlainItemContext::stateRef() {
  return getRuleContext<MermaidStateParser::StateRefContext>(0);
}

tree::TerminalNode* MermaidStateParser::PlainItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::PlainItemContext::DESCR() {
  return getToken(MermaidStateParser::DESCR, 0);
}

MermaidStateParser::PlainItemContext::PlainItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- DirectionItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::DirectionItemContext::DIRECTION() {
  return getToken(MermaidStateParser::DIRECTION, 0);
}

tree::TerminalNode* MermaidStateParser::DirectionItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

MermaidStateParser::DirectionItemContext::DirectionItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- HeaderItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::HeaderItemContext::STATE_DIAGRAM() {
  return getToken(MermaidStateParser::STATE_DIAGRAM, 0);
}

tree::TerminalNode* MermaidStateParser::HeaderItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

MermaidStateParser::HeaderItemContext::HeaderItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrBlockItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::AccDescrBlockItemContext::ACC_DESCR_OPEN() {
  return getToken(MermaidStateParser::ACC_DESCR_OPEN, 0);
}

tree::TerminalNode* MermaidStateParser::AccDescrBlockItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

tree::TerminalNode* MermaidStateParser::AccDescrBlockItemContext::ACC_DESCR_MULTILINE_VALUE() {
  return getToken(MermaidStateParser::ACC_DESCR_MULTILINE_VALUE, 0);
}

tree::TerminalNode* MermaidStateParser::AccDescrBlockItemContext::ACC_DESCR_CLOSE() {
  return getToken(MermaidStateParser::ACC_DESCR_CLOSE, 0);
}

MermaidStateParser::AccDescrBlockItemContext::AccDescrBlockItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- NoteItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::NoteItemContext::NOTE_KEYWORD() {
  return getToken(MermaidStateParser::NOTE_KEYWORD, 0);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

MermaidStateParser::StateRefContext* MermaidStateParser::NoteItemContext::stateRef() {
  return getRuleContext<MermaidStateParser::StateRefContext>(0);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::DESCR() {
  return getToken(MermaidStateParser::DESCR, 0);
}

std::vector<tree::TerminalNode *> MermaidStateParser::NoteItemContext::NOTE_BREAK() {
  return getTokens(MermaidStateParser::NOTE_BREAK);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::NOTE_BREAK(size_t i) {
  return getToken(MermaidStateParser::NOTE_BREAK, i);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::LEFT_OF() {
  return getToken(MermaidStateParser::LEFT_OF, 0);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::RIGHT_OF() {
  return getToken(MermaidStateParser::RIGHT_OF, 0);
}

std::vector<tree::TerminalNode *> MermaidStateParser::NoteItemContext::NOTE_LINE() {
  return getTokens(MermaidStateParser::NOTE_LINE);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::NOTE_LINE(size_t i) {
  return getToken(MermaidStateParser::NOTE_LINE, i);
}

tree::TerminalNode* MermaidStateParser::NoteItemContext::END_NOTE() {
  return getToken(MermaidStateParser::END_NOTE, 0);
}

MermaidStateParser::NoteItemContext::NoteItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- FloatingNoteItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidStateParser::FloatingNoteItemContext::NOTE_KEYWORD() {
  return getToken(MermaidStateParser::NOTE_KEYWORD, 0);
}

tree::TerminalNode* MermaidStateParser::FloatingNoteItemContext::STRING() {
  return getToken(MermaidStateParser::STRING, 0);
}

tree::TerminalNode* MermaidStateParser::FloatingNoteItemContext::AS() {
  return getToken(MermaidStateParser::AS, 0);
}

tree::TerminalNode* MermaidStateParser::FloatingNoteItemContext::ID() {
  return getToken(MermaidStateParser::ID, 0);
}

tree::TerminalNode* MermaidStateParser::FloatingNoteItemContext::EOF() {
  return getToken(MermaidStateParser::EOF, 0);
}

MermaidStateParser::FloatingNoteItemContext::FloatingNoteItemContext(ItemContext *ctx) { copyFrom(ctx); }


MermaidStateParser::ItemContext* MermaidStateParser::item() {
  ItemContext *_localctx = _tracker.createInstance<ItemContext>(_ctx, getState());
  enterRule(_localctx, 0, MermaidStateParser::RuleItem);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(113);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 19, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<MermaidStateParser::HeaderItemContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(4);
      match(MermaidStateParser::STATE_DIAGRAM);
      setState(6);
      _errHandler->sync(this);

      switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx)) {
      case 1: {
        setState(5);
        match(MermaidStateParser::EOF);
        break;
      }

      default:
        break;
      }
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<MermaidStateParser::TransitionItemContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(8);
      antlrcpp::downCast<TransitionItemContext *>(_localctx)->source = stateRef();
      setState(9);
      match(MermaidStateParser::ARROW);
      setState(10);
      antlrcpp::downCast<TransitionItemContext *>(_localctx)->target = stateRef();
      setState(12);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::DESCR) {
        setState(11);
        match(MermaidStateParser::DESCR);
      }
      setState(14);
      match(MermaidStateParser::EOF);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<MermaidStateParser::PlainItemContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(16);
      stateRef();
      setState(18);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::DESCR) {
        setState(17);
        match(MermaidStateParser::DESCR);
      }
      setState(20);
      match(MermaidStateParser::EOF);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<MermaidStateParser::DeclarationItemContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(22);
      match(MermaidStateParser::STATE_KEYWORD);
      setState(25);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::STRING) {
        setState(23);
        match(MermaidStateParser::STRING);
        setState(24);
        match(MermaidStateParser::AS);
      }
      setState(27);
      match(MermaidStateParser::ID);
      setState(30);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::STYLE_SEPARATOR) {
        setState(28);
        match(MermaidStateParser::STYLE_SEPARATOR);
        setState(29);
        antlrcpp::downCast<DeclarationItemContext *>(_localctx)->style = match(MermaidStateParser::ID);
      }
      setState(33);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::STEREOTYPE) {
        setState(32);
        match(MermaidStateParser::STEREOTYPE);
      }
      setState(36);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::DESCR) {
        setState(35);
        match(MermaidStateParser::DESCR);
      }
      setState(39);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::STRUCT_START) {
        setState(38);
        match(MermaidStateParser::STRUCT_START);
      }
      setState(41);
      match(MermaidStateParser::EOF);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<MermaidStateParser::CloseItemContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(42);
      match(MermaidStateParser::STRUCT_STOP);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<MermaidStateParser::DividerItemContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(43);
      match(MermaidStateParser::CONCURRENT);
      setState(44);
      match(MermaidStateParser::EOF);
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<MermaidStateParser::NoteItemContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(45);
      match(MermaidStateParser::NOTE_KEYWORD);
      setState(48);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case MermaidStateParser::LEFT_OF: {
          setState(46);
          antlrcpp::downCast<NoteItemContext *>(_localctx)->side = match(MermaidStateParser::LEFT_OF);
          break;
        }

        case MermaidStateParser::RIGHT_OF: {
          setState(47);
          antlrcpp::downCast<NoteItemContext *>(_localctx)->side = match(MermaidStateParser::RIGHT_OF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(50);
      antlrcpp::downCast<NoteItemContext *>(_localctx)->target = stateRef();
      setState(62);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case MermaidStateParser::DESCR: {
          setState(51);
          match(MermaidStateParser::DESCR);
          break;
        }

        case MermaidStateParser::NOTE_BREAK: {
          setState(52);
          match(MermaidStateParser::NOTE_BREAK);
          setState(56);
          _errHandler->sync(this);
          _la = _input->LA(1);
          while (_la == MermaidStateParser::NOTE_LINE

          || _la == MermaidStateParser::NOTE_BREAK) {
            setState(53);
            _la = _input->LA(1);
            if (!(_la == MermaidStateParser::NOTE_LINE

            || _la == MermaidStateParser::NOTE_BREAK)) {
            _errHandler->recoverInline(this);
            }
            else {
              _errHandler->reportMatch(this);
              consume();
            }
            setState(58);
            _errHandler->sync(this);
            _la = _input->LA(1);
          }
          setState(60);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if (_la == MermaidStateParser::END_NOTE) {
            setState(59);
            antlrcpp::downCast<NoteItemContext *>(_localctx)->end = match(MermaidStateParser::END_NOTE);
          }
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(64);
      match(MermaidStateParser::EOF);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<MermaidStateParser::FloatingNoteItemContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(66);
      match(MermaidStateParser::NOTE_KEYWORD);
      setState(67);
      match(MermaidStateParser::STRING);
      setState(68);
      match(MermaidStateParser::AS);
      setState(69);
      match(MermaidStateParser::ID);
      setState(70);
      match(MermaidStateParser::EOF);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<MermaidStateParser::DirectionItemContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(71);
      match(MermaidStateParser::DIRECTION);
      setState(72);
      match(MermaidStateParser::EOF);
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<MermaidStateParser::ClassDefItemContext>(_localctx);
      enterOuterAlt(_localctx, 10);
      setState(73);
      match(MermaidStateParser::CLASSDEF);
      setState(74);
      match(MermaidStateParser::NAMES);
      setState(76);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::REST) {
        setState(75);
        match(MermaidStateParser::REST);
      }
      setState(78);
      match(MermaidStateParser::EOF);
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<MermaidStateParser::ClassApplyItemContext>(_localctx);
      enterOuterAlt(_localctx, 11);
      setState(79);
      match(MermaidStateParser::CLASS_KEYWORD);
      setState(80);
      match(MermaidStateParser::NAMES);
      setState(82);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::REST) {
        setState(81);
        match(MermaidStateParser::REST);
      }
      setState(84);
      match(MermaidStateParser::EOF);
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<MermaidStateParser::StyleItemContext>(_localctx);
      enterOuterAlt(_localctx, 12);
      setState(85);
      match(MermaidStateParser::STYLE);
      setState(86);
      match(MermaidStateParser::NAMES);
      setState(88);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::REST) {
        setState(87);
        match(MermaidStateParser::REST);
      }
      setState(90);
      match(MermaidStateParser::EOF);
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<MermaidStateParser::ClickItemContext>(_localctx);
      enterOuterAlt(_localctx, 13);
      setState(91);
      match(MermaidStateParser::CLICK);
      setState(92);
      match(MermaidStateParser::EOF);
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<MermaidStateParser::IgnoredItemContext>(_localctx);
      enterOuterAlt(_localctx, 14);
      setState(93);
      _la = _input->LA(1);
      if (!(_la == MermaidStateParser::HIDE_EMPTY

      || _la == MermaidStateParser::SCALE)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(94);
      match(MermaidStateParser::EOF);
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<MermaidStateParser::AccTitleItemContext>(_localctx);
      enterOuterAlt(_localctx, 15);
      setState(95);
      match(MermaidStateParser::ACC_TITLE);
      setState(97);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::ACC_TITLE_VALUE) {
        setState(96);
        match(MermaidStateParser::ACC_TITLE_VALUE);
      }
      setState(99);
      match(MermaidStateParser::EOF);
      break;
    }

    case 16: {
      _localctx = _tracker.createInstance<MermaidStateParser::AccDescrItemContext>(_localctx);
      enterOuterAlt(_localctx, 16);
      setState(100);
      match(MermaidStateParser::ACC_DESCR);
      setState(102);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::ACC_DESCR_VALUE) {
        setState(101);
        match(MermaidStateParser::ACC_DESCR_VALUE);
      }
      setState(104);
      match(MermaidStateParser::EOF);
      break;
    }

    case 17: {
      _localctx = _tracker.createInstance<MermaidStateParser::AccDescrBlockItemContext>(_localctx);
      enterOuterAlt(_localctx, 17);
      setState(105);
      match(MermaidStateParser::ACC_DESCR_OPEN);
      setState(107);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::ACC_DESCR_MULTILINE_VALUE) {
        setState(106);
        match(MermaidStateParser::ACC_DESCR_MULTILINE_VALUE);
      }
      setState(110);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidStateParser::ACC_DESCR_CLOSE) {
        setState(109);
        antlrcpp::downCast<AccDescrBlockItemContext *>(_localctx)->close = match(MermaidStateParser::ACC_DESCR_CLOSE);
      }
      setState(112);
      match(MermaidStateParser::EOF);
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

//----------------- StateRefContext ------------------------------------------------------------------

MermaidStateParser::StateRefContext::StateRefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> MermaidStateParser::StateRefContext::ID() {
  return getTokens(MermaidStateParser::ID);
}

tree::TerminalNode* MermaidStateParser::StateRefContext::ID(size_t i) {
  return getToken(MermaidStateParser::ID, i);
}

tree::TerminalNode* MermaidStateParser::StateRefContext::EDGE_STATE() {
  return getToken(MermaidStateParser::EDGE_STATE, 0);
}

tree::TerminalNode* MermaidStateParser::StateRefContext::STYLE_SEPARATOR() {
  return getToken(MermaidStateParser::STYLE_SEPARATOR, 0);
}


size_t MermaidStateParser::StateRefContext::getRuleIndex() const {
  return MermaidStateParser::RuleStateRef;
}


MermaidStateParser::StateRefContext* MermaidStateParser::stateRef() {
  StateRefContext *_localctx = _tracker.createInstance<StateRefContext>(_ctx, getState());
  enterRule(_localctx, 2, MermaidStateParser::RuleStateRef);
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
    setState(115);
    _la = _input->LA(1);
    if (!(_la == MermaidStateParser::ID

    || _la == MermaidStateParser::EDGE_STATE)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(118);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidStateParser::STYLE_SEPARATOR) {
      setState(116);
      match(MermaidStateParser::STYLE_SEPARATOR);
      setState(117);
      antlrcpp::downCast<StateRefContext *>(_localctx)->style = match(MermaidStateParser::ID);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void MermaidStateParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  mermaidstateparserParserInitialize();
#else
  ::antlr4::internal::call_once(mermaidstateparserParserOnceFlag, mermaidstateparserParserInitialize);
#endif
}
