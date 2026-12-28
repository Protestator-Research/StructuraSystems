
// Generated from MermaidErParser.g4 by ANTLR 4.13.2



#include "MermaidErParser.h"


using namespace antlrcpp;
using namespace StructuraSystems::Mermaid;

using namespace antlr4;

namespace {

struct MermaidErParserStaticData final {
  MermaidErParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  MermaidErParserStaticData(const MermaidErParserStaticData&) = delete;
  MermaidErParserStaticData(MermaidErParserStaticData&&) = delete;
  MermaidErParserStaticData& operator=(const MermaidErParserStaticData&) = delete;
  MermaidErParserStaticData& operator=(MermaidErParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag mermaiderparserParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<MermaidErParserStaticData> mermaiderparserParserStaticData = nullptr;

void mermaiderparserParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (mermaiderparserParserStaticData != nullptr) {
    return;
  }
#else
  assert(mermaiderparserParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<MermaidErParserStaticData>(
    std::vector<std::string>{
      "item", "statement", "endpoint", "entityName", "cardinality", "line", 
      "role", "idList", "block", "attribute"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "';'", "", "", "", "", "", "'erdiagram'", 
      "'subgraph'", "'end'", "", "", "'class'", "", "", "", "", "", "", 
      "", "", "'{'", "'['", "']'", "':::'", "':'", "", "", "", "'\\n'", 
      "", "", "", "'\\u003F'"
    },
    std::vector<std::string>{
      "", "NEWLINE", "STRUCT_START", "STRUCT_STOP", "INVALID", "ATTRIBUTE_WORD", 
      "MD_PARENT", "WS", "SEMI", "PERCENT_COMMENT", "ACC_TITLE", "ACC_DESCR", 
      "ACC_DESCR_OPEN", "DIRECTION", "ER_DIAGRAM", "SUBGRAPH", "END", "STYLE", 
      "CLASSDEF", "CLASS", "ZERO_OR_ONE", "ONE_OR_MORE", "ZERO_OR_MORE", 
      "ONLY_ONE", "IDENTIFYING", "NON_IDENTIFYING", "ENTITY_NAME", "WORD", 
      "BLOCK_START", "SQUARE_OPEN", "SQUARE_CLOSE", "STYLE_SEPARATOR", "COLON", 
      "COMMA", "NAME", "BLOCK_WS", "BLOCK_NEWLINE", "BLOCK_STOP", "ATTRIBUTE_KEY", 
      "ATTRIBUTE_COMMENT", "QMARK", "BLOCK_COMMA", "NAMES_WS", "NAMES", 
      "REST_WS", "REST", "ACC_TITLE_VALUE", "ACC_DESCR_VALUE", "ACC_DESCR_CLOSE", 
      "ACC_DESCR_MULTILINE_VALUE"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,49,145,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,1,0,4,0,22,8,0,11,0,12,0,23,1,0,1,0,1,1,1,1,1,1,
  	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3,1,42,8,1,1,1,1,1,3,1,46,
  	8,1,1,1,3,1,49,8,1,1,1,1,1,1,1,1,1,4,1,55,8,1,11,1,12,1,56,1,1,1,1,3,
  	1,61,8,1,1,1,1,1,1,1,1,1,1,1,3,1,68,8,1,1,1,1,1,1,1,3,1,73,8,1,1,1,1,
  	1,1,1,1,1,1,1,1,1,3,1,81,8,1,1,1,1,1,3,1,85,8,1,1,1,1,1,3,1,89,8,1,1,
  	1,3,1,92,8,1,1,1,3,1,95,8,1,1,2,1,2,1,2,3,2,100,8,2,1,3,1,3,1,4,1,4,1,
  	5,1,5,1,6,1,6,1,7,1,7,1,7,5,7,113,8,7,10,7,12,7,116,9,7,1,8,1,8,5,8,120,
  	8,8,10,8,12,8,123,9,8,1,8,1,8,1,9,1,9,3,9,129,8,9,1,9,1,9,1,9,1,9,5,9,
  	135,8,9,10,9,12,9,138,9,9,3,9,140,8,9,1,9,3,9,143,8,9,1,9,0,0,10,0,2,
  	4,6,8,10,12,14,16,18,0,4,2,0,26,26,34,34,2,0,6,6,20,23,1,0,24,25,2,0,
  	26,27,34,34,165,0,21,1,0,0,0,2,94,1,0,0,0,4,96,1,0,0,0,6,101,1,0,0,0,
  	8,103,1,0,0,0,10,105,1,0,0,0,12,107,1,0,0,0,14,109,1,0,0,0,16,117,1,0,
  	0,0,18,126,1,0,0,0,20,22,3,2,1,0,21,20,1,0,0,0,22,23,1,0,0,0,23,21,1,
  	0,0,0,23,24,1,0,0,0,24,25,1,0,0,0,25,26,5,0,0,1,26,1,1,0,0,0,27,95,5,
  	14,0,0,28,29,3,4,2,0,29,30,3,8,4,0,30,31,3,10,5,0,31,32,3,8,4,0,32,33,
  	3,4,2,0,33,34,5,32,0,0,34,35,3,12,6,0,35,95,1,0,0,0,36,41,3,6,3,0,37,
  	38,5,29,0,0,38,39,3,6,3,0,39,40,5,30,0,0,40,42,1,0,0,0,41,37,1,0,0,0,
  	41,42,1,0,0,0,42,45,1,0,0,0,43,44,5,31,0,0,44,46,3,14,7,0,45,43,1,0,0,
  	0,45,46,1,0,0,0,46,48,1,0,0,0,47,49,3,16,8,0,48,47,1,0,0,0,48,49,1,0,
  	0,0,49,95,1,0,0,0,50,51,5,15,0,0,51,60,3,6,3,0,52,54,5,29,0,0,53,55,3,
  	6,3,0,54,53,1,0,0,0,55,56,1,0,0,0,56,54,1,0,0,0,56,57,1,0,0,0,57,58,1,
  	0,0,0,58,59,5,30,0,0,59,61,1,0,0,0,60,52,1,0,0,0,60,61,1,0,0,0,61,95,
  	1,0,0,0,62,95,5,16,0,0,63,95,5,13,0,0,64,65,5,17,0,0,65,67,5,43,0,0,66,
  	68,5,45,0,0,67,66,1,0,0,0,67,68,1,0,0,0,68,95,1,0,0,0,69,70,5,18,0,0,
  	70,72,5,43,0,0,71,73,5,45,0,0,72,71,1,0,0,0,72,73,1,0,0,0,73,95,1,0,0,
  	0,74,75,5,19,0,0,75,76,3,14,7,0,76,77,3,14,7,0,77,95,1,0,0,0,78,80,5,
  	10,0,0,79,81,5,46,0,0,80,79,1,0,0,0,80,81,1,0,0,0,81,95,1,0,0,0,82,84,
  	5,11,0,0,83,85,5,47,0,0,84,83,1,0,0,0,84,85,1,0,0,0,85,95,1,0,0,0,86,
  	88,5,12,0,0,87,89,5,49,0,0,88,87,1,0,0,0,88,89,1,0,0,0,89,91,1,0,0,0,
  	90,92,5,48,0,0,91,90,1,0,0,0,91,92,1,0,0,0,92,95,1,0,0,0,93,95,5,8,0,
  	0,94,27,1,0,0,0,94,28,1,0,0,0,94,36,1,0,0,0,94,50,1,0,0,0,94,62,1,0,0,
  	0,94,63,1,0,0,0,94,64,1,0,0,0,94,69,1,0,0,0,94,74,1,0,0,0,94,78,1,0,0,
  	0,94,82,1,0,0,0,94,86,1,0,0,0,94,93,1,0,0,0,95,3,1,0,0,0,96,99,3,6,3,
  	0,97,98,5,31,0,0,98,100,3,14,7,0,99,97,1,0,0,0,99,100,1,0,0,0,100,5,1,
  	0,0,0,101,102,7,0,0,0,102,7,1,0,0,0,103,104,7,1,0,0,104,9,1,0,0,0,105,
  	106,7,2,0,0,106,11,1,0,0,0,107,108,7,3,0,0,108,13,1,0,0,0,109,114,5,34,
  	0,0,110,111,5,33,0,0,111,113,5,34,0,0,112,110,1,0,0,0,113,116,1,0,0,0,
  	114,112,1,0,0,0,114,115,1,0,0,0,115,15,1,0,0,0,116,114,1,0,0,0,117,121,
  	5,28,0,0,118,120,3,18,9,0,119,118,1,0,0,0,120,123,1,0,0,0,121,119,1,0,
  	0,0,121,122,1,0,0,0,122,124,1,0,0,0,123,121,1,0,0,0,124,125,5,37,0,0,
  	125,17,1,0,0,0,126,128,5,5,0,0,127,129,5,40,0,0,128,127,1,0,0,0,128,129,
  	1,0,0,0,129,130,1,0,0,0,130,139,5,5,0,0,131,136,5,38,0,0,132,133,5,41,
  	0,0,133,135,5,38,0,0,134,132,1,0,0,0,135,138,1,0,0,0,136,134,1,0,0,0,
  	136,137,1,0,0,0,137,140,1,0,0,0,138,136,1,0,0,0,139,131,1,0,0,0,139,140,
  	1,0,0,0,140,142,1,0,0,0,141,143,5,39,0,0,142,141,1,0,0,0,142,143,1,0,
  	0,0,143,19,1,0,0,0,20,23,41,45,48,56,60,67,72,80,84,88,91,94,99,114,121,
  	128,136,139,142
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  mermaiderparserParserStaticData = std::move(staticData);
}

}

MermaidErParser::MermaidErParser(TokenStream *input) : MermaidErParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

MermaidErParser::MermaidErParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  MermaidErParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *mermaiderparserParserStaticData->atn, mermaiderparserParserStaticData->decisionToDFA, mermaiderparserParserStaticData->sharedContextCache, options);
}

MermaidErParser::~MermaidErParser() {
  delete _interpreter;
}

const atn::ATN& MermaidErParser::getATN() const {
  return *mermaiderparserParserStaticData->atn;
}

std::string MermaidErParser::getGrammarFileName() const {
  return "MermaidErParser.g4";
}

const std::vector<std::string>& MermaidErParser::getRuleNames() const {
  return mermaiderparserParserStaticData->ruleNames;
}

const dfa::Vocabulary& MermaidErParser::getVocabulary() const {
  return mermaiderparserParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView MermaidErParser::getSerializedATN() const {
  return mermaiderparserParserStaticData->serializedATN;
}


//----------------- ItemContext ------------------------------------------------------------------

MermaidErParser::ItemContext::ItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidErParser::ItemContext::EOF() {
  return getToken(MermaidErParser::EOF, 0);
}

std::vector<MermaidErParser::StatementContext *> MermaidErParser::ItemContext::statement() {
  return getRuleContexts<MermaidErParser::StatementContext>();
}

MermaidErParser::StatementContext* MermaidErParser::ItemContext::statement(size_t i) {
  return getRuleContext<MermaidErParser::StatementContext>(i);
}


size_t MermaidErParser::ItemContext::getRuleIndex() const {
  return MermaidErParser::RuleItem;
}


MermaidErParser::ItemContext* MermaidErParser::item() {
  ItemContext *_localctx = _tracker.createInstance<ItemContext>(_ctx, getState());
  enterRule(_localctx, 0, MermaidErParser::RuleItem);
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
    setState(21); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(20);
      statement();
      setState(23); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 17248025856) != 0));
    setState(25);
    match(MermaidErParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatementContext ------------------------------------------------------------------

MermaidErParser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MermaidErParser::StatementContext::getRuleIndex() const {
  return MermaidErParser::RuleStatement;
}

void MermaidErParser::StatementContext::copyFrom(StatementContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- EndStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::EndStatementContext::END() {
  return getToken(MermaidErParser::END, 0);
}

MermaidErParser::EndStatementContext::EndStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- DirectionStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::DirectionStatementContext::DIRECTION() {
  return getToken(MermaidErParser::DIRECTION, 0);
}

MermaidErParser::DirectionStatementContext::DirectionStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- EmptyStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::EmptyStatementContext::SEMI() {
  return getToken(MermaidErParser::SEMI, 0);
}

MermaidErParser::EmptyStatementContext::EmptyStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- HeaderStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::HeaderStatementContext::ER_DIAGRAM() {
  return getToken(MermaidErParser::ER_DIAGRAM, 0);
}

MermaidErParser::HeaderStatementContext::HeaderStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- SubgraphStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::SubgraphStatementContext::SUBGRAPH() {
  return getToken(MermaidErParser::SUBGRAPH, 0);
}

std::vector<MermaidErParser::EntityNameContext *> MermaidErParser::SubgraphStatementContext::entityName() {
  return getRuleContexts<MermaidErParser::EntityNameContext>();
}

MermaidErParser::EntityNameContext* MermaidErParser::SubgraphStatementContext::entityName(size_t i) {
  return getRuleContext<MermaidErParser::EntityNameContext>(i);
}

tree::TerminalNode* MermaidErParser::SubgraphStatementContext::SQUARE_OPEN() {
  return getToken(MermaidErParser::SQUARE_OPEN, 0);
}

tree::TerminalNode* MermaidErParser::SubgraphStatementContext::SQUARE_CLOSE() {
  return getToken(MermaidErParser::SQUARE_CLOSE, 0);
}

MermaidErParser::SubgraphStatementContext::SubgraphStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- StyleStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::StyleStatementContext::STYLE() {
  return getToken(MermaidErParser::STYLE, 0);
}

tree::TerminalNode* MermaidErParser::StyleStatementContext::NAMES() {
  return getToken(MermaidErParser::NAMES, 0);
}

tree::TerminalNode* MermaidErParser::StyleStatementContext::REST() {
  return getToken(MermaidErParser::REST, 0);
}

MermaidErParser::StyleStatementContext::StyleStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- ClassStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::ClassStatementContext::CLASS() {
  return getToken(MermaidErParser::CLASS, 0);
}

std::vector<MermaidErParser::IdListContext *> MermaidErParser::ClassStatementContext::idList() {
  return getRuleContexts<MermaidErParser::IdListContext>();
}

MermaidErParser::IdListContext* MermaidErParser::ClassStatementContext::idList(size_t i) {
  return getRuleContext<MermaidErParser::IdListContext>(i);
}

MermaidErParser::ClassStatementContext::ClassStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- RelationshipStatementContext ------------------------------------------------------------------

std::vector<MermaidErParser::EndpointContext *> MermaidErParser::RelationshipStatementContext::endpoint() {
  return getRuleContexts<MermaidErParser::EndpointContext>();
}

MermaidErParser::EndpointContext* MermaidErParser::RelationshipStatementContext::endpoint(size_t i) {
  return getRuleContext<MermaidErParser::EndpointContext>(i);
}

std::vector<MermaidErParser::CardinalityContext *> MermaidErParser::RelationshipStatementContext::cardinality() {
  return getRuleContexts<MermaidErParser::CardinalityContext>();
}

MermaidErParser::CardinalityContext* MermaidErParser::RelationshipStatementContext::cardinality(size_t i) {
  return getRuleContext<MermaidErParser::CardinalityContext>(i);
}

MermaidErParser::LineContext* MermaidErParser::RelationshipStatementContext::line() {
  return getRuleContext<MermaidErParser::LineContext>(0);
}

tree::TerminalNode* MermaidErParser::RelationshipStatementContext::COLON() {
  return getToken(MermaidErParser::COLON, 0);
}

MermaidErParser::RoleContext* MermaidErParser::RelationshipStatementContext::role() {
  return getRuleContext<MermaidErParser::RoleContext>(0);
}

MermaidErParser::RelationshipStatementContext::RelationshipStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrBlockStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::AccDescrBlockStatementContext::ACC_DESCR_OPEN() {
  return getToken(MermaidErParser::ACC_DESCR_OPEN, 0);
}

tree::TerminalNode* MermaidErParser::AccDescrBlockStatementContext::ACC_DESCR_MULTILINE_VALUE() {
  return getToken(MermaidErParser::ACC_DESCR_MULTILINE_VALUE, 0);
}

tree::TerminalNode* MermaidErParser::AccDescrBlockStatementContext::ACC_DESCR_CLOSE() {
  return getToken(MermaidErParser::ACC_DESCR_CLOSE, 0);
}

MermaidErParser::AccDescrBlockStatementContext::AccDescrBlockStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- ClassDefStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::ClassDefStatementContext::CLASSDEF() {
  return getToken(MermaidErParser::CLASSDEF, 0);
}

tree::TerminalNode* MermaidErParser::ClassDefStatementContext::NAMES() {
  return getToken(MermaidErParser::NAMES, 0);
}

tree::TerminalNode* MermaidErParser::ClassDefStatementContext::REST() {
  return getToken(MermaidErParser::REST, 0);
}

MermaidErParser::ClassDefStatementContext::ClassDefStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- EntityStatementContext ------------------------------------------------------------------

std::vector<MermaidErParser::EntityNameContext *> MermaidErParser::EntityStatementContext::entityName() {
  return getRuleContexts<MermaidErParser::EntityNameContext>();
}

MermaidErParser::EntityNameContext* MermaidErParser::EntityStatementContext::entityName(size_t i) {
  return getRuleContext<MermaidErParser::EntityNameContext>(i);
}

tree::TerminalNode* MermaidErParser::EntityStatementContext::SQUARE_OPEN() {
  return getToken(MermaidErParser::SQUARE_OPEN, 0);
}

tree::TerminalNode* MermaidErParser::EntityStatementContext::SQUARE_CLOSE() {
  return getToken(MermaidErParser::SQUARE_CLOSE, 0);
}

tree::TerminalNode* MermaidErParser::EntityStatementContext::STYLE_SEPARATOR() {
  return getToken(MermaidErParser::STYLE_SEPARATOR, 0);
}

MermaidErParser::IdListContext* MermaidErParser::EntityStatementContext::idList() {
  return getRuleContext<MermaidErParser::IdListContext>(0);
}

MermaidErParser::BlockContext* MermaidErParser::EntityStatementContext::block() {
  return getRuleContext<MermaidErParser::BlockContext>(0);
}

MermaidErParser::EntityStatementContext::EntityStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::AccDescrStatementContext::ACC_DESCR() {
  return getToken(MermaidErParser::ACC_DESCR, 0);
}

tree::TerminalNode* MermaidErParser::AccDescrStatementContext::ACC_DESCR_VALUE() {
  return getToken(MermaidErParser::ACC_DESCR_VALUE, 0);
}

MermaidErParser::AccDescrStatementContext::AccDescrStatementContext(StatementContext *ctx) { copyFrom(ctx); }


//----------------- AccTitleStatementContext ------------------------------------------------------------------

tree::TerminalNode* MermaidErParser::AccTitleStatementContext::ACC_TITLE() {
  return getToken(MermaidErParser::ACC_TITLE, 0);
}

tree::TerminalNode* MermaidErParser::AccTitleStatementContext::ACC_TITLE_VALUE() {
  return getToken(MermaidErParser::ACC_TITLE_VALUE, 0);
}

MermaidErParser::AccTitleStatementContext::AccTitleStatementContext(StatementContext *ctx) { copyFrom(ctx); }


MermaidErParser::StatementContext* MermaidErParser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 2, MermaidErParser::RuleStatement);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(94);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<MermaidErParser::HeaderStatementContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(27);
      match(MermaidErParser::ER_DIAGRAM);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<MermaidErParser::RelationshipStatementContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(28);
      endpoint();
      setState(29);
      cardinality();
      setState(30);
      line();
      setState(31);
      cardinality();
      setState(32);
      endpoint();
      setState(33);
      match(MermaidErParser::COLON);
      setState(34);
      role();
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<MermaidErParser::EntityStatementContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(36);
      entityName();
      setState(41);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::SQUARE_OPEN) {
        setState(37);
        match(MermaidErParser::SQUARE_OPEN);
        setState(38);
        antlrcpp::downCast<EntityStatementContext *>(_localctx)->alias = entityName();
        setState(39);
        match(MermaidErParser::SQUARE_CLOSE);
      }
      setState(45);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::STYLE_SEPARATOR) {
        setState(43);
        match(MermaidErParser::STYLE_SEPARATOR);
        setState(44);
        idList();
      }
      setState(48);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::BLOCK_START) {
        setState(47);
        block();
      }
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<MermaidErParser::SubgraphStatementContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(50);
      match(MermaidErParser::SUBGRAPH);
      setState(51);
      entityName();
      setState(60);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::SQUARE_OPEN) {
        setState(52);
        match(MermaidErParser::SQUARE_OPEN);
        setState(54); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(53);
          entityName();
          setState(56); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == MermaidErParser::ENTITY_NAME

        || _la == MermaidErParser::NAME);
        setState(58);
        match(MermaidErParser::SQUARE_CLOSE);
      }
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<MermaidErParser::EndStatementContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(62);
      match(MermaidErParser::END);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<MermaidErParser::DirectionStatementContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(63);
      match(MermaidErParser::DIRECTION);
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<MermaidErParser::StyleStatementContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(64);
      match(MermaidErParser::STYLE);
      setState(65);
      match(MermaidErParser::NAMES);
      setState(67);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::REST) {
        setState(66);
        match(MermaidErParser::REST);
      }
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<MermaidErParser::ClassDefStatementContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(69);
      match(MermaidErParser::CLASSDEF);
      setState(70);
      match(MermaidErParser::NAMES);
      setState(72);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::REST) {
        setState(71);
        match(MermaidErParser::REST);
      }
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<MermaidErParser::ClassStatementContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(74);
      match(MermaidErParser::CLASS);
      setState(75);
      idList();
      setState(76);
      idList();
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<MermaidErParser::AccTitleStatementContext>(_localctx);
      enterOuterAlt(_localctx, 10);
      setState(78);
      match(MermaidErParser::ACC_TITLE);
      setState(80);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::ACC_TITLE_VALUE) {
        setState(79);
        match(MermaidErParser::ACC_TITLE_VALUE);
      }
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<MermaidErParser::AccDescrStatementContext>(_localctx);
      enterOuterAlt(_localctx, 11);
      setState(82);
      match(MermaidErParser::ACC_DESCR);
      setState(84);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::ACC_DESCR_VALUE) {
        setState(83);
        match(MermaidErParser::ACC_DESCR_VALUE);
      }
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<MermaidErParser::AccDescrBlockStatementContext>(_localctx);
      enterOuterAlt(_localctx, 12);
      setState(86);
      match(MermaidErParser::ACC_DESCR_OPEN);
      setState(88);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::ACC_DESCR_MULTILINE_VALUE) {
        setState(87);
        match(MermaidErParser::ACC_DESCR_MULTILINE_VALUE);
      }
      setState(91);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidErParser::ACC_DESCR_CLOSE) {
        setState(90);
        antlrcpp::downCast<AccDescrBlockStatementContext *>(_localctx)->close = match(MermaidErParser::ACC_DESCR_CLOSE);
      }
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<MermaidErParser::EmptyStatementContext>(_localctx);
      enterOuterAlt(_localctx, 13);
      setState(93);
      match(MermaidErParser::SEMI);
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

//----------------- EndpointContext ------------------------------------------------------------------

MermaidErParser::EndpointContext::EndpointContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

MermaidErParser::EntityNameContext* MermaidErParser::EndpointContext::entityName() {
  return getRuleContext<MermaidErParser::EntityNameContext>(0);
}

tree::TerminalNode* MermaidErParser::EndpointContext::STYLE_SEPARATOR() {
  return getToken(MermaidErParser::STYLE_SEPARATOR, 0);
}

MermaidErParser::IdListContext* MermaidErParser::EndpointContext::idList() {
  return getRuleContext<MermaidErParser::IdListContext>(0);
}


size_t MermaidErParser::EndpointContext::getRuleIndex() const {
  return MermaidErParser::RuleEndpoint;
}


MermaidErParser::EndpointContext* MermaidErParser::endpoint() {
  EndpointContext *_localctx = _tracker.createInstance<EndpointContext>(_ctx, getState());
  enterRule(_localctx, 4, MermaidErParser::RuleEndpoint);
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
    setState(96);
    entityName();
    setState(99);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidErParser::STYLE_SEPARATOR) {
      setState(97);
      match(MermaidErParser::STYLE_SEPARATOR);
      setState(98);
      idList();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EntityNameContext ------------------------------------------------------------------

MermaidErParser::EntityNameContext::EntityNameContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidErParser::EntityNameContext::NAME() {
  return getToken(MermaidErParser::NAME, 0);
}

tree::TerminalNode* MermaidErParser::EntityNameContext::ENTITY_NAME() {
  return getToken(MermaidErParser::ENTITY_NAME, 0);
}


size_t MermaidErParser::EntityNameContext::getRuleIndex() const {
  return MermaidErParser::RuleEntityName;
}


MermaidErParser::EntityNameContext* MermaidErParser::entityName() {
  EntityNameContext *_localctx = _tracker.createInstance<EntityNameContext>(_ctx, getState());
  enterRule(_localctx, 6, MermaidErParser::RuleEntityName);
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
    setState(101);
    _la = _input->LA(1);
    if (!(_la == MermaidErParser::ENTITY_NAME

    || _la == MermaidErParser::NAME)) {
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

//----------------- CardinalityContext ------------------------------------------------------------------

MermaidErParser::CardinalityContext::CardinalityContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidErParser::CardinalityContext::ZERO_OR_ONE() {
  return getToken(MermaidErParser::ZERO_OR_ONE, 0);
}

tree::TerminalNode* MermaidErParser::CardinalityContext::ZERO_OR_MORE() {
  return getToken(MermaidErParser::ZERO_OR_MORE, 0);
}

tree::TerminalNode* MermaidErParser::CardinalityContext::ONE_OR_MORE() {
  return getToken(MermaidErParser::ONE_OR_MORE, 0);
}

tree::TerminalNode* MermaidErParser::CardinalityContext::ONLY_ONE() {
  return getToken(MermaidErParser::ONLY_ONE, 0);
}

tree::TerminalNode* MermaidErParser::CardinalityContext::MD_PARENT() {
  return getToken(MermaidErParser::MD_PARENT, 0);
}


size_t MermaidErParser::CardinalityContext::getRuleIndex() const {
  return MermaidErParser::RuleCardinality;
}


MermaidErParser::CardinalityContext* MermaidErParser::cardinality() {
  CardinalityContext *_localctx = _tracker.createInstance<CardinalityContext>(_ctx, getState());
  enterRule(_localctx, 8, MermaidErParser::RuleCardinality);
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
    setState(103);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 15728704) != 0))) {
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

//----------------- LineContext ------------------------------------------------------------------

MermaidErParser::LineContext::LineContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidErParser::LineContext::IDENTIFYING() {
  return getToken(MermaidErParser::IDENTIFYING, 0);
}

tree::TerminalNode* MermaidErParser::LineContext::NON_IDENTIFYING() {
  return getToken(MermaidErParser::NON_IDENTIFYING, 0);
}


size_t MermaidErParser::LineContext::getRuleIndex() const {
  return MermaidErParser::RuleLine;
}


MermaidErParser::LineContext* MermaidErParser::line() {
  LineContext *_localctx = _tracker.createInstance<LineContext>(_ctx, getState());
  enterRule(_localctx, 10, MermaidErParser::RuleLine);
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
    setState(105);
    _la = _input->LA(1);
    if (!(_la == MermaidErParser::IDENTIFYING

    || _la == MermaidErParser::NON_IDENTIFYING)) {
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

//----------------- RoleContext ------------------------------------------------------------------

MermaidErParser::RoleContext::RoleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidErParser::RoleContext::WORD() {
  return getToken(MermaidErParser::WORD, 0);
}

tree::TerminalNode* MermaidErParser::RoleContext::ENTITY_NAME() {
  return getToken(MermaidErParser::ENTITY_NAME, 0);
}

tree::TerminalNode* MermaidErParser::RoleContext::NAME() {
  return getToken(MermaidErParser::NAME, 0);
}


size_t MermaidErParser::RoleContext::getRuleIndex() const {
  return MermaidErParser::RuleRole;
}


MermaidErParser::RoleContext* MermaidErParser::role() {
  RoleContext *_localctx = _tracker.createInstance<RoleContext>(_ctx, getState());
  enterRule(_localctx, 12, MermaidErParser::RuleRole);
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
    setState(107);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 17381195776) != 0))) {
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

//----------------- IdListContext ------------------------------------------------------------------

MermaidErParser::IdListContext::IdListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> MermaidErParser::IdListContext::NAME() {
  return getTokens(MermaidErParser::NAME);
}

tree::TerminalNode* MermaidErParser::IdListContext::NAME(size_t i) {
  return getToken(MermaidErParser::NAME, i);
}

std::vector<tree::TerminalNode *> MermaidErParser::IdListContext::COMMA() {
  return getTokens(MermaidErParser::COMMA);
}

tree::TerminalNode* MermaidErParser::IdListContext::COMMA(size_t i) {
  return getToken(MermaidErParser::COMMA, i);
}


size_t MermaidErParser::IdListContext::getRuleIndex() const {
  return MermaidErParser::RuleIdList;
}


MermaidErParser::IdListContext* MermaidErParser::idList() {
  IdListContext *_localctx = _tracker.createInstance<IdListContext>(_ctx, getState());
  enterRule(_localctx, 14, MermaidErParser::RuleIdList);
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
    setState(109);
    match(MermaidErParser::NAME);
    setState(114);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == MermaidErParser::COMMA) {
      setState(110);
      match(MermaidErParser::COMMA);
      setState(111);
      match(MermaidErParser::NAME);
      setState(116);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- BlockContext ------------------------------------------------------------------

MermaidErParser::BlockContext::BlockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidErParser::BlockContext::BLOCK_START() {
  return getToken(MermaidErParser::BLOCK_START, 0);
}

tree::TerminalNode* MermaidErParser::BlockContext::BLOCK_STOP() {
  return getToken(MermaidErParser::BLOCK_STOP, 0);
}

std::vector<MermaidErParser::AttributeContext *> MermaidErParser::BlockContext::attribute() {
  return getRuleContexts<MermaidErParser::AttributeContext>();
}

MermaidErParser::AttributeContext* MermaidErParser::BlockContext::attribute(size_t i) {
  return getRuleContext<MermaidErParser::AttributeContext>(i);
}


size_t MermaidErParser::BlockContext::getRuleIndex() const {
  return MermaidErParser::RuleBlock;
}


MermaidErParser::BlockContext* MermaidErParser::block() {
  BlockContext *_localctx = _tracker.createInstance<BlockContext>(_ctx, getState());
  enterRule(_localctx, 16, MermaidErParser::RuleBlock);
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
    setState(117);
    match(MermaidErParser::BLOCK_START);
    setState(121);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == MermaidErParser::ATTRIBUTE_WORD) {
      setState(118);
      attribute();
      setState(123);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(124);
    match(MermaidErParser::BLOCK_STOP);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AttributeContext ------------------------------------------------------------------

MermaidErParser::AttributeContext::AttributeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> MermaidErParser::AttributeContext::ATTRIBUTE_WORD() {
  return getTokens(MermaidErParser::ATTRIBUTE_WORD);
}

tree::TerminalNode* MermaidErParser::AttributeContext::ATTRIBUTE_WORD(size_t i) {
  return getToken(MermaidErParser::ATTRIBUTE_WORD, i);
}

tree::TerminalNode* MermaidErParser::AttributeContext::QMARK() {
  return getToken(MermaidErParser::QMARK, 0);
}

std::vector<tree::TerminalNode *> MermaidErParser::AttributeContext::ATTRIBUTE_KEY() {
  return getTokens(MermaidErParser::ATTRIBUTE_KEY);
}

tree::TerminalNode* MermaidErParser::AttributeContext::ATTRIBUTE_KEY(size_t i) {
  return getToken(MermaidErParser::ATTRIBUTE_KEY, i);
}

tree::TerminalNode* MermaidErParser::AttributeContext::ATTRIBUTE_COMMENT() {
  return getToken(MermaidErParser::ATTRIBUTE_COMMENT, 0);
}

std::vector<tree::TerminalNode *> MermaidErParser::AttributeContext::BLOCK_COMMA() {
  return getTokens(MermaidErParser::BLOCK_COMMA);
}

tree::TerminalNode* MermaidErParser::AttributeContext::BLOCK_COMMA(size_t i) {
  return getToken(MermaidErParser::BLOCK_COMMA, i);
}


size_t MermaidErParser::AttributeContext::getRuleIndex() const {
  return MermaidErParser::RuleAttribute;
}


MermaidErParser::AttributeContext* MermaidErParser::attribute() {
  AttributeContext *_localctx = _tracker.createInstance<AttributeContext>(_ctx, getState());
  enterRule(_localctx, 18, MermaidErParser::RuleAttribute);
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
    setState(126);
    antlrcpp::downCast<AttributeContext *>(_localctx)->type = match(MermaidErParser::ATTRIBUTE_WORD);
    setState(128);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidErParser::QMARK) {
      setState(127);
      match(MermaidErParser::QMARK);
    }
    setState(130);
    antlrcpp::downCast<AttributeContext *>(_localctx)->name = match(MermaidErParser::ATTRIBUTE_WORD);
    setState(139);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidErParser::ATTRIBUTE_KEY) {
      setState(131);
      match(MermaidErParser::ATTRIBUTE_KEY);
      setState(136);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == MermaidErParser::BLOCK_COMMA) {
        setState(132);
        match(MermaidErParser::BLOCK_COMMA);
        setState(133);
        match(MermaidErParser::ATTRIBUTE_KEY);
        setState(138);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
    }
    setState(142);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidErParser::ATTRIBUTE_COMMENT) {
      setState(141);
      match(MermaidErParser::ATTRIBUTE_COMMENT);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void MermaidErParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  mermaiderparserParserInitialize();
#else
  ::antlr4::internal::call_once(mermaiderparserParserOnceFlag, mermaiderparserParserInitialize);
#endif
}
