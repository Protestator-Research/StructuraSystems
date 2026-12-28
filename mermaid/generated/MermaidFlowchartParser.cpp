
// Generated from MermaidFlowchartParser.g4 by ANTLR 4.13.2



#include "MermaidFlowchartParser.h"


using namespace antlrcpp;
using namespace StructuraSystems::Mermaid;

using namespace antlr4;

namespace {

struct MermaidFlowchartParserStaticData final {
  MermaidFlowchartParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  MermaidFlowchartParserStaticData(const MermaidFlowchartParserStaticData&) = delete;
  MermaidFlowchartParserStaticData(MermaidFlowchartParserStaticData&&) = delete;
  MermaidFlowchartParserStaticData& operator=(const MermaidFlowchartParserStaticData&) = delete;
  MermaidFlowchartParserStaticData& operator=(MermaidFlowchartParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag mermaidflowchartparserParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<MermaidFlowchartParserStaticData> mermaidflowchartparserParserStaticData = nullptr;

void mermaidflowchartparserParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (mermaidflowchartparserParserStaticData != nullptr) {
    return;
  }
#else
  assert(mermaidflowchartparserParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<MermaidFlowchartParserStaticData>(
    std::vector<std::string>{
      "item", "subgraphHead", "subgraphWord", "chain", "group", "node", 
      "shapeData", "shape", "link", "labelText"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "'subgraph'", "'end'", "", 
      "", "", "", "", "", "", "", "", "", "'@{'", "':::'", "'&'", "", "", 
      "", "", "'((('", "'(('", "'(['", "'[('", "'[['", "'(-'", "'[/'", "'[\\'", 
      "'['", "'('", "'{{'", "'{'", "'>'", "", "", "", "')))'", "'))'", "'])'", 
      "')]'", "']]'", "']'", "')'", "'}}'", "", "", "'/]'", "'\\]'"
    },
    std::vector<std::string>{
      "", "NEWLINE", "TEXT", "STRING", "INVALID", "STRUCT_START", "STRUCT_STOP", 
      "WS", "PERCENT_COMMENT", "GRAPH", "SUBGRAPH", "END", "DIRECTION", 
      "ACC_TITLE", "ACC_DESCR", "ACC_DESCR_OPEN", "STYLE", "CLASSDEF", "CLASS_KEYWORD", 
      "LINKSTYLE", "CLICK", "LINK_ID", "SHAPE_DATA", "STYLE_SEPARATOR", 
      "AMP", "NAME", "LINK", "START_LINK", "PIPE", "OPEN_DOUBLE_CIRCLE", 
      "OPEN_CIRCLE", "OPEN_STADIUM", "OPEN_CYLINDER", "OPEN_SUBROUTINE", 
      "OPEN_ELLIPSE", "OPEN_TRAPEZOID", "OPEN_INV_TRAPEZOID", "OPEN_SQUARE", 
      "OPEN_ROUND", "OPEN_HEXAGON", "OPEN_DIAMOND", "OPEN_ODD", "HEADER_WS", 
      "HEADER_COMMENT", "DIR", "CLOSE_DOUBLE_CIRCLE", "CLOSE_CIRCLE", "CLOSE_STADIUM", 
      "CLOSE_CYLINDER", "CLOSE_SUBROUTINE", "CLOSE_SQUARE", "CLOSE_ROUND", 
      "CLOSE_HEXAGON", "CLOSE_DIAMOND", "CLOSE_PIPE", "TRAPEZOID_CLOSE", 
      "INV_TRAPEZOID_CLOSE", "ELLIPSE_CLOSE", "SUBGRAPH_WS", "SUBGRAPH_COMMENT", 
      "DATA_CLOSE", "DATA_STRING", "DATA_TEXT", "NAMES_WS", "NAMES", "REST_WS", 
      "REST", "ACC_TITLE_VALUE", "ACC_DESCR_VALUE", "ACC_DESCR_CLOSE", "ACC_DESCR_MULTILINE_VALUE", 
      "LABEL_UNCLOSED"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,71,227,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,1,0,1,0,3,0,23,8,0,1,0,1,0,1,0,1,0,1,0,1,0,3,0,
  	31,8,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,3,0,41,8,0,1,0,1,0,1,0,1,0,3,0,
  	47,8,0,1,0,1,0,1,0,1,0,3,0,53,8,0,1,0,1,0,1,0,1,0,3,0,59,8,0,1,0,1,0,
  	1,0,1,0,1,0,3,0,66,8,0,1,0,1,0,1,0,3,0,71,8,0,1,0,1,0,1,0,3,0,76,8,0,
  	1,0,3,0,79,8,0,1,0,3,0,82,8,0,1,1,4,1,85,8,1,11,1,12,1,86,1,1,1,1,1,1,
  	1,1,3,1,93,8,1,1,1,1,1,1,1,1,1,1,1,3,1,100,8,1,3,1,102,8,1,1,2,1,2,1,
  	3,1,3,1,3,1,3,5,3,110,8,3,10,3,12,3,113,9,3,1,4,1,4,1,4,5,4,118,8,4,10,
  	4,12,4,121,9,4,1,5,1,5,3,5,125,8,5,1,5,1,5,3,5,129,8,5,1,5,3,5,132,8,
  	5,1,6,1,6,5,6,136,8,6,10,6,12,6,139,9,6,1,6,1,6,1,7,1,7,1,7,1,7,1,7,1,
  	7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,
  	1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,
  	7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,1,7,
  	3,7,201,8,7,1,8,3,8,204,8,8,1,8,1,8,1,8,1,8,1,8,3,8,211,8,8,1,8,3,8,214,
  	8,8,1,8,1,8,1,8,1,8,3,8,220,8,8,1,9,4,9,223,8,9,11,9,12,9,224,1,9,0,0,
  	10,0,2,4,6,8,10,12,14,16,18,0,3,1,0,61,62,1,0,55,56,1,0,2,3,266,0,81,
  	1,0,0,0,2,101,1,0,0,0,4,103,1,0,0,0,6,105,1,0,0,0,8,114,1,0,0,0,10,122,
  	1,0,0,0,12,133,1,0,0,0,14,200,1,0,0,0,16,219,1,0,0,0,18,222,1,0,0,0,20,
  	22,5,9,0,0,21,23,5,44,0,0,22,21,1,0,0,0,22,23,1,0,0,0,23,24,1,0,0,0,24,
  	82,5,0,0,1,25,26,3,6,3,0,26,27,5,0,0,1,27,82,1,0,0,0,28,30,5,10,0,0,29,
  	31,3,2,1,0,30,29,1,0,0,0,30,31,1,0,0,0,31,32,1,0,0,0,32,82,5,0,0,1,33,
  	34,5,11,0,0,34,82,5,0,0,1,35,36,5,12,0,0,36,82,5,0,0,1,37,38,5,16,0,0,
  	38,40,5,64,0,0,39,41,5,66,0,0,40,39,1,0,0,0,40,41,1,0,0,0,41,42,1,0,0,
  	0,42,82,5,0,0,1,43,44,5,17,0,0,44,46,5,64,0,0,45,47,5,66,0,0,46,45,1,
  	0,0,0,46,47,1,0,0,0,47,48,1,0,0,0,48,82,5,0,0,1,49,50,5,18,0,0,50,52,
  	5,64,0,0,51,53,5,66,0,0,52,51,1,0,0,0,52,53,1,0,0,0,53,54,1,0,0,0,54,
  	82,5,0,0,1,55,56,5,19,0,0,56,58,5,64,0,0,57,59,5,66,0,0,58,57,1,0,0,0,
  	58,59,1,0,0,0,59,60,1,0,0,0,60,82,5,0,0,1,61,62,5,20,0,0,62,82,5,0,0,
  	1,63,65,5,13,0,0,64,66,5,67,0,0,65,64,1,0,0,0,65,66,1,0,0,0,66,67,1,0,
  	0,0,67,82,5,0,0,1,68,70,5,14,0,0,69,71,5,68,0,0,70,69,1,0,0,0,70,71,1,
  	0,0,0,71,72,1,0,0,0,72,82,5,0,0,1,73,75,5,15,0,0,74,76,5,70,0,0,75,74,
  	1,0,0,0,75,76,1,0,0,0,76,78,1,0,0,0,77,79,5,69,0,0,78,77,1,0,0,0,78,79,
  	1,0,0,0,79,80,1,0,0,0,80,82,5,0,0,1,81,20,1,0,0,0,81,25,1,0,0,0,81,28,
  	1,0,0,0,81,33,1,0,0,0,81,35,1,0,0,0,81,37,1,0,0,0,81,43,1,0,0,0,81,49,
  	1,0,0,0,81,55,1,0,0,0,81,61,1,0,0,0,81,63,1,0,0,0,81,68,1,0,0,0,81,73,
  	1,0,0,0,82,1,1,0,0,0,83,85,3,4,2,0,84,83,1,0,0,0,85,86,1,0,0,0,86,84,
  	1,0,0,0,86,87,1,0,0,0,87,92,1,0,0,0,88,89,5,37,0,0,89,90,3,18,9,0,90,
  	91,5,50,0,0,91,93,1,0,0,0,92,88,1,0,0,0,92,93,1,0,0,0,93,102,1,0,0,0,
  	94,99,5,3,0,0,95,96,5,37,0,0,96,97,3,18,9,0,97,98,5,50,0,0,98,100,1,0,
  	0,0,99,95,1,0,0,0,99,100,1,0,0,0,100,102,1,0,0,0,101,84,1,0,0,0,101,94,
  	1,0,0,0,102,3,1,0,0,0,103,104,5,25,0,0,104,5,1,0,0,0,105,111,3,8,4,0,
  	106,107,3,16,8,0,107,108,3,8,4,0,108,110,1,0,0,0,109,106,1,0,0,0,110,
  	113,1,0,0,0,111,109,1,0,0,0,111,112,1,0,0,0,112,7,1,0,0,0,113,111,1,0,
  	0,0,114,119,3,10,5,0,115,116,5,24,0,0,116,118,3,10,5,0,117,115,1,0,0,
  	0,118,121,1,0,0,0,119,117,1,0,0,0,119,120,1,0,0,0,120,9,1,0,0,0,121,119,
  	1,0,0,0,122,124,5,25,0,0,123,125,3,14,7,0,124,123,1,0,0,0,124,125,1,0,
  	0,0,125,128,1,0,0,0,126,127,5,23,0,0,127,129,5,25,0,0,128,126,1,0,0,0,
  	128,129,1,0,0,0,129,131,1,0,0,0,130,132,3,12,6,0,131,130,1,0,0,0,131,
  	132,1,0,0,0,132,11,1,0,0,0,133,137,5,22,0,0,134,136,7,0,0,0,135,134,1,
  	0,0,0,136,139,1,0,0,0,137,135,1,0,0,0,137,138,1,0,0,0,138,140,1,0,0,0,
  	139,137,1,0,0,0,140,141,5,60,0,0,141,13,1,0,0,0,142,143,5,29,0,0,143,
  	144,3,18,9,0,144,145,5,45,0,0,145,201,1,0,0,0,146,147,5,30,0,0,147,148,
  	3,18,9,0,148,149,5,46,0,0,149,201,1,0,0,0,150,151,5,38,0,0,151,152,5,
  	38,0,0,152,153,3,18,9,0,153,154,5,51,0,0,154,155,5,51,0,0,155,201,1,0,
  	0,0,156,157,5,31,0,0,157,158,3,18,9,0,158,159,5,47,0,0,159,201,1,0,0,
  	0,160,161,5,32,0,0,161,162,3,18,9,0,162,163,5,48,0,0,163,201,1,0,0,0,
  	164,165,5,33,0,0,165,166,3,18,9,0,166,167,5,49,0,0,167,201,1,0,0,0,168,
  	169,5,34,0,0,169,170,3,18,9,0,170,171,5,57,0,0,171,201,1,0,0,0,172,173,
  	5,35,0,0,173,174,3,18,9,0,174,175,7,1,0,0,175,201,1,0,0,0,176,177,5,36,
  	0,0,177,178,3,18,9,0,178,179,7,1,0,0,179,201,1,0,0,0,180,181,5,37,0,0,
  	181,182,3,18,9,0,182,183,5,50,0,0,183,201,1,0,0,0,184,185,5,38,0,0,185,
  	186,3,18,9,0,186,187,5,51,0,0,187,201,1,0,0,0,188,189,5,39,0,0,189,190,
  	3,18,9,0,190,191,5,52,0,0,191,201,1,0,0,0,192,193,5,40,0,0,193,194,3,
  	18,9,0,194,195,5,53,0,0,195,201,1,0,0,0,196,197,5,41,0,0,197,198,3,18,
  	9,0,198,199,5,50,0,0,199,201,1,0,0,0,200,142,1,0,0,0,200,146,1,0,0,0,
  	200,150,1,0,0,0,200,156,1,0,0,0,200,160,1,0,0,0,200,164,1,0,0,0,200,168,
  	1,0,0,0,200,172,1,0,0,0,200,176,1,0,0,0,200,180,1,0,0,0,200,184,1,0,0,
  	0,200,188,1,0,0,0,200,192,1,0,0,0,200,196,1,0,0,0,201,15,1,0,0,0,202,
  	204,5,21,0,0,203,202,1,0,0,0,203,204,1,0,0,0,204,205,1,0,0,0,205,210,
  	5,26,0,0,206,207,5,28,0,0,207,208,3,18,9,0,208,209,5,54,0,0,209,211,1,
  	0,0,0,210,206,1,0,0,0,210,211,1,0,0,0,211,220,1,0,0,0,212,214,5,21,0,
  	0,213,212,1,0,0,0,213,214,1,0,0,0,214,215,1,0,0,0,215,216,5,27,0,0,216,
  	217,3,18,9,0,217,218,5,26,0,0,218,220,1,0,0,0,219,203,1,0,0,0,219,213,
  	1,0,0,0,220,17,1,0,0,0,221,223,7,2,0,0,222,221,1,0,0,0,223,224,1,0,0,
  	0,224,222,1,0,0,0,224,225,1,0,0,0,225,19,1,0,0,0,27,22,30,40,46,52,58,
  	65,70,75,78,81,86,92,99,101,111,119,124,128,131,137,200,203,210,213,219,
  	224
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  mermaidflowchartparserParserStaticData = std::move(staticData);
}

}

MermaidFlowchartParser::MermaidFlowchartParser(TokenStream *input) : MermaidFlowchartParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

MermaidFlowchartParser::MermaidFlowchartParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  MermaidFlowchartParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *mermaidflowchartparserParserStaticData->atn, mermaidflowchartparserParserStaticData->decisionToDFA, mermaidflowchartparserParserStaticData->sharedContextCache, options);
}

MermaidFlowchartParser::~MermaidFlowchartParser() {
  delete _interpreter;
}

const atn::ATN& MermaidFlowchartParser::getATN() const {
  return *mermaidflowchartparserParserStaticData->atn;
}

std::string MermaidFlowchartParser::getGrammarFileName() const {
  return "MermaidFlowchartParser.g4";
}

const std::vector<std::string>& MermaidFlowchartParser::getRuleNames() const {
  return mermaidflowchartparserParserStaticData->ruleNames;
}

const dfa::Vocabulary& MermaidFlowchartParser::getVocabulary() const {
  return mermaidflowchartparserParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView MermaidFlowchartParser::getSerializedATN() const {
  return mermaidflowchartparserParserStaticData->serializedATN;
}


//----------------- ItemContext ------------------------------------------------------------------

MermaidFlowchartParser::ItemContext::ItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MermaidFlowchartParser::ItemContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleItem;
}

void MermaidFlowchartParser::ItemContext::copyFrom(ItemContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- EndItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::EndItemContext::END() {
  return getToken(MermaidFlowchartParser::END, 0);
}

tree::TerminalNode* MermaidFlowchartParser::EndItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

MermaidFlowchartParser::EndItemContext::EndItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClickItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::ClickItemContext::CLICK() {
  return getToken(MermaidFlowchartParser::CLICK, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClickItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

MermaidFlowchartParser::ClickItemContext::ClickItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::AccDescrItemContext::ACC_DESCR() {
  return getToken(MermaidFlowchartParser::ACC_DESCR, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccDescrItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccDescrItemContext::ACC_DESCR_VALUE() {
  return getToken(MermaidFlowchartParser::ACC_DESCR_VALUE, 0);
}

MermaidFlowchartParser::AccDescrItemContext::AccDescrItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClassApplyItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::ClassApplyItemContext::CLASS_KEYWORD() {
  return getToken(MermaidFlowchartParser::CLASS_KEYWORD, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClassApplyItemContext::NAMES() {
  return getToken(MermaidFlowchartParser::NAMES, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClassApplyItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClassApplyItemContext::REST() {
  return getToken(MermaidFlowchartParser::REST, 0);
}

MermaidFlowchartParser::ClassApplyItemContext::ClassApplyItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClassDefItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::ClassDefItemContext::CLASSDEF() {
  return getToken(MermaidFlowchartParser::CLASSDEF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClassDefItemContext::NAMES() {
  return getToken(MermaidFlowchartParser::NAMES, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClassDefItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ClassDefItemContext::REST() {
  return getToken(MermaidFlowchartParser::REST, 0);
}

MermaidFlowchartParser::ClassDefItemContext::ClassDefItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- LinkStyleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::LinkStyleItemContext::LINKSTYLE() {
  return getToken(MermaidFlowchartParser::LINKSTYLE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkStyleItemContext::NAMES() {
  return getToken(MermaidFlowchartParser::NAMES, 0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkStyleItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkStyleItemContext::REST() {
  return getToken(MermaidFlowchartParser::REST, 0);
}

MermaidFlowchartParser::LinkStyleItemContext::LinkStyleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccTitleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::AccTitleItemContext::ACC_TITLE() {
  return getToken(MermaidFlowchartParser::ACC_TITLE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccTitleItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccTitleItemContext::ACC_TITLE_VALUE() {
  return getToken(MermaidFlowchartParser::ACC_TITLE_VALUE, 0);
}

MermaidFlowchartParser::AccTitleItemContext::AccTitleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- StyleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::StyleItemContext::STYLE() {
  return getToken(MermaidFlowchartParser::STYLE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::StyleItemContext::NAMES() {
  return getToken(MermaidFlowchartParser::NAMES, 0);
}

tree::TerminalNode* MermaidFlowchartParser::StyleItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::StyleItemContext::REST() {
  return getToken(MermaidFlowchartParser::REST, 0);
}

MermaidFlowchartParser::StyleItemContext::StyleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- SubgraphItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::SubgraphItemContext::SUBGRAPH() {
  return getToken(MermaidFlowchartParser::SUBGRAPH, 0);
}

tree::TerminalNode* MermaidFlowchartParser::SubgraphItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

MermaidFlowchartParser::SubgraphHeadContext* MermaidFlowchartParser::SubgraphItemContext::subgraphHead() {
  return getRuleContext<MermaidFlowchartParser::SubgraphHeadContext>(0);
}

MermaidFlowchartParser::SubgraphItemContext::SubgraphItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- DirectionItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::DirectionItemContext::DIRECTION() {
  return getToken(MermaidFlowchartParser::DIRECTION, 0);
}

tree::TerminalNode* MermaidFlowchartParser::DirectionItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

MermaidFlowchartParser::DirectionItemContext::DirectionItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- HeaderItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::HeaderItemContext::GRAPH() {
  return getToken(MermaidFlowchartParser::GRAPH, 0);
}

tree::TerminalNode* MermaidFlowchartParser::HeaderItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::HeaderItemContext::DIR() {
  return getToken(MermaidFlowchartParser::DIR, 0);
}

MermaidFlowchartParser::HeaderItemContext::HeaderItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrBlockItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidFlowchartParser::AccDescrBlockItemContext::ACC_DESCR_OPEN() {
  return getToken(MermaidFlowchartParser::ACC_DESCR_OPEN, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccDescrBlockItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccDescrBlockItemContext::ACC_DESCR_MULTILINE_VALUE() {
  return getToken(MermaidFlowchartParser::ACC_DESCR_MULTILINE_VALUE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::AccDescrBlockItemContext::ACC_DESCR_CLOSE() {
  return getToken(MermaidFlowchartParser::ACC_DESCR_CLOSE, 0);
}

MermaidFlowchartParser::AccDescrBlockItemContext::AccDescrBlockItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ChainItemContext ------------------------------------------------------------------

MermaidFlowchartParser::ChainContext* MermaidFlowchartParser::ChainItemContext::chain() {
  return getRuleContext<MermaidFlowchartParser::ChainContext>(0);
}

tree::TerminalNode* MermaidFlowchartParser::ChainItemContext::EOF() {
  return getToken(MermaidFlowchartParser::EOF, 0);
}

MermaidFlowchartParser::ChainItemContext::ChainItemContext(ItemContext *ctx) { copyFrom(ctx); }


MermaidFlowchartParser::ItemContext* MermaidFlowchartParser::item() {
  ItemContext *_localctx = _tracker.createInstance<ItemContext>(_ctx, getState());
  enterRule(_localctx, 0, MermaidFlowchartParser::RuleItem);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(81);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MermaidFlowchartParser::GRAPH: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::HeaderItemContext>(_localctx);
        enterOuterAlt(_localctx, 1);
        setState(20);
        match(MermaidFlowchartParser::GRAPH);
        setState(22);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::DIR) {
          setState(21);
          match(MermaidFlowchartParser::DIR);
        }
        setState(24);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::NAME: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::ChainItemContext>(_localctx);
        enterOuterAlt(_localctx, 2);
        setState(25);
        chain();
        setState(26);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::SUBGRAPH: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::SubgraphItemContext>(_localctx);
        enterOuterAlt(_localctx, 3);
        setState(28);
        match(MermaidFlowchartParser::SUBGRAPH);
        setState(30);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::STRING

        || _la == MermaidFlowchartParser::NAME) {
          setState(29);
          subgraphHead();
        }
        setState(32);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::END: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::EndItemContext>(_localctx);
        enterOuterAlt(_localctx, 4);
        setState(33);
        match(MermaidFlowchartParser::END);
        setState(34);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::DIRECTION: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::DirectionItemContext>(_localctx);
        enterOuterAlt(_localctx, 5);
        setState(35);
        match(MermaidFlowchartParser::DIRECTION);
        setState(36);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::STYLE: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::StyleItemContext>(_localctx);
        enterOuterAlt(_localctx, 6);
        setState(37);
        match(MermaidFlowchartParser::STYLE);
        setState(38);
        match(MermaidFlowchartParser::NAMES);
        setState(40);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::REST) {
          setState(39);
          match(MermaidFlowchartParser::REST);
        }
        setState(42);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::CLASSDEF: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::ClassDefItemContext>(_localctx);
        enterOuterAlt(_localctx, 7);
        setState(43);
        match(MermaidFlowchartParser::CLASSDEF);
        setState(44);
        match(MermaidFlowchartParser::NAMES);
        setState(46);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::REST) {
          setState(45);
          match(MermaidFlowchartParser::REST);
        }
        setState(48);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::CLASS_KEYWORD: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::ClassApplyItemContext>(_localctx);
        enterOuterAlt(_localctx, 8);
        setState(49);
        match(MermaidFlowchartParser::CLASS_KEYWORD);
        setState(50);
        match(MermaidFlowchartParser::NAMES);
        setState(52);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::REST) {
          setState(51);
          match(MermaidFlowchartParser::REST);
        }
        setState(54);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::LINKSTYLE: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::LinkStyleItemContext>(_localctx);
        enterOuterAlt(_localctx, 9);
        setState(55);
        match(MermaidFlowchartParser::LINKSTYLE);
        setState(56);
        match(MermaidFlowchartParser::NAMES);
        setState(58);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::REST) {
          setState(57);
          match(MermaidFlowchartParser::REST);
        }
        setState(60);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::CLICK: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::ClickItemContext>(_localctx);
        enterOuterAlt(_localctx, 10);
        setState(61);
        match(MermaidFlowchartParser::CLICK);
        setState(62);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::ACC_TITLE: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::AccTitleItemContext>(_localctx);
        enterOuterAlt(_localctx, 11);
        setState(63);
        match(MermaidFlowchartParser::ACC_TITLE);
        setState(65);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::ACC_TITLE_VALUE) {
          setState(64);
          match(MermaidFlowchartParser::ACC_TITLE_VALUE);
        }
        setState(67);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::ACC_DESCR: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::AccDescrItemContext>(_localctx);
        enterOuterAlt(_localctx, 12);
        setState(68);
        match(MermaidFlowchartParser::ACC_DESCR);
        setState(70);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::ACC_DESCR_VALUE) {
          setState(69);
          match(MermaidFlowchartParser::ACC_DESCR_VALUE);
        }
        setState(72);
        match(MermaidFlowchartParser::EOF);
        break;
      }

      case MermaidFlowchartParser::ACC_DESCR_OPEN: {
        _localctx = _tracker.createInstance<MermaidFlowchartParser::AccDescrBlockItemContext>(_localctx);
        enterOuterAlt(_localctx, 13);
        setState(73);
        match(MermaidFlowchartParser::ACC_DESCR_OPEN);
        setState(75);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::ACC_DESCR_MULTILINE_VALUE) {
          setState(74);
          match(MermaidFlowchartParser::ACC_DESCR_MULTILINE_VALUE);
        }
        setState(78);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::ACC_DESCR_CLOSE) {
          setState(77);
          antlrcpp::downCast<AccDescrBlockItemContext *>(_localctx)->close = match(MermaidFlowchartParser::ACC_DESCR_CLOSE);
        }
        setState(80);
        match(MermaidFlowchartParser::EOF);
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

//----------------- SubgraphHeadContext ------------------------------------------------------------------

MermaidFlowchartParser::SubgraphHeadContext::SubgraphHeadContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<MermaidFlowchartParser::SubgraphWordContext *> MermaidFlowchartParser::SubgraphHeadContext::subgraphWord() {
  return getRuleContexts<MermaidFlowchartParser::SubgraphWordContext>();
}

MermaidFlowchartParser::SubgraphWordContext* MermaidFlowchartParser::SubgraphHeadContext::subgraphWord(size_t i) {
  return getRuleContext<MermaidFlowchartParser::SubgraphWordContext>(i);
}

tree::TerminalNode* MermaidFlowchartParser::SubgraphHeadContext::OPEN_SQUARE() {
  return getToken(MermaidFlowchartParser::OPEN_SQUARE, 0);
}

MermaidFlowchartParser::LabelTextContext* MermaidFlowchartParser::SubgraphHeadContext::labelText() {
  return getRuleContext<MermaidFlowchartParser::LabelTextContext>(0);
}

tree::TerminalNode* MermaidFlowchartParser::SubgraphHeadContext::CLOSE_SQUARE() {
  return getToken(MermaidFlowchartParser::CLOSE_SQUARE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::SubgraphHeadContext::STRING() {
  return getToken(MermaidFlowchartParser::STRING, 0);
}


size_t MermaidFlowchartParser::SubgraphHeadContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleSubgraphHead;
}


MermaidFlowchartParser::SubgraphHeadContext* MermaidFlowchartParser::subgraphHead() {
  SubgraphHeadContext *_localctx = _tracker.createInstance<SubgraphHeadContext>(_ctx, getState());
  enterRule(_localctx, 2, MermaidFlowchartParser::RuleSubgraphHead);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(101);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case MermaidFlowchartParser::NAME: {
        enterOuterAlt(_localctx, 1);
        setState(84); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(83);
          subgraphWord();
          setState(86); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == MermaidFlowchartParser::NAME);
        setState(92);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::OPEN_SQUARE) {
          setState(88);
          match(MermaidFlowchartParser::OPEN_SQUARE);
          setState(89);
          labelText();
          setState(90);
          match(MermaidFlowchartParser::CLOSE_SQUARE);
        }
        break;
      }

      case MermaidFlowchartParser::STRING: {
        enterOuterAlt(_localctx, 2);
        setState(94);
        match(MermaidFlowchartParser::STRING);
        setState(99);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == MermaidFlowchartParser::OPEN_SQUARE) {
          setState(95);
          match(MermaidFlowchartParser::OPEN_SQUARE);
          setState(96);
          labelText();
          setState(97);
          match(MermaidFlowchartParser::CLOSE_SQUARE);
        }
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

//----------------- SubgraphWordContext ------------------------------------------------------------------

MermaidFlowchartParser::SubgraphWordContext::SubgraphWordContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidFlowchartParser::SubgraphWordContext::NAME() {
  return getToken(MermaidFlowchartParser::NAME, 0);
}


size_t MermaidFlowchartParser::SubgraphWordContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleSubgraphWord;
}


MermaidFlowchartParser::SubgraphWordContext* MermaidFlowchartParser::subgraphWord() {
  SubgraphWordContext *_localctx = _tracker.createInstance<SubgraphWordContext>(_ctx, getState());
  enterRule(_localctx, 4, MermaidFlowchartParser::RuleSubgraphWord);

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
    match(MermaidFlowchartParser::NAME);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ChainContext ------------------------------------------------------------------

MermaidFlowchartParser::ChainContext::ChainContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<MermaidFlowchartParser::GroupContext *> MermaidFlowchartParser::ChainContext::group() {
  return getRuleContexts<MermaidFlowchartParser::GroupContext>();
}

MermaidFlowchartParser::GroupContext* MermaidFlowchartParser::ChainContext::group(size_t i) {
  return getRuleContext<MermaidFlowchartParser::GroupContext>(i);
}

std::vector<MermaidFlowchartParser::LinkContext *> MermaidFlowchartParser::ChainContext::link() {
  return getRuleContexts<MermaidFlowchartParser::LinkContext>();
}

MermaidFlowchartParser::LinkContext* MermaidFlowchartParser::ChainContext::link(size_t i) {
  return getRuleContext<MermaidFlowchartParser::LinkContext>(i);
}


size_t MermaidFlowchartParser::ChainContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleChain;
}


MermaidFlowchartParser::ChainContext* MermaidFlowchartParser::chain() {
  ChainContext *_localctx = _tracker.createInstance<ChainContext>(_ctx, getState());
  enterRule(_localctx, 6, MermaidFlowchartParser::RuleChain);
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
    group();
    setState(111);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 203423744) != 0)) {
      setState(106);
      link();
      setState(107);
      group();
      setState(113);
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

//----------------- GroupContext ------------------------------------------------------------------

MermaidFlowchartParser::GroupContext::GroupContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<MermaidFlowchartParser::NodeContext *> MermaidFlowchartParser::GroupContext::node() {
  return getRuleContexts<MermaidFlowchartParser::NodeContext>();
}

MermaidFlowchartParser::NodeContext* MermaidFlowchartParser::GroupContext::node(size_t i) {
  return getRuleContext<MermaidFlowchartParser::NodeContext>(i);
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::GroupContext::AMP() {
  return getTokens(MermaidFlowchartParser::AMP);
}

tree::TerminalNode* MermaidFlowchartParser::GroupContext::AMP(size_t i) {
  return getToken(MermaidFlowchartParser::AMP, i);
}


size_t MermaidFlowchartParser::GroupContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleGroup;
}


MermaidFlowchartParser::GroupContext* MermaidFlowchartParser::group() {
  GroupContext *_localctx = _tracker.createInstance<GroupContext>(_ctx, getState());
  enterRule(_localctx, 8, MermaidFlowchartParser::RuleGroup);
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
    node();
    setState(119);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == MermaidFlowchartParser::AMP) {
      setState(115);
      match(MermaidFlowchartParser::AMP);
      setState(116);
      node();
      setState(121);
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

//----------------- NodeContext ------------------------------------------------------------------

MermaidFlowchartParser::NodeContext::NodeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::NodeContext::NAME() {
  return getTokens(MermaidFlowchartParser::NAME);
}

tree::TerminalNode* MermaidFlowchartParser::NodeContext::NAME(size_t i) {
  return getToken(MermaidFlowchartParser::NAME, i);
}

MermaidFlowchartParser::ShapeContext* MermaidFlowchartParser::NodeContext::shape() {
  return getRuleContext<MermaidFlowchartParser::ShapeContext>(0);
}

tree::TerminalNode* MermaidFlowchartParser::NodeContext::STYLE_SEPARATOR() {
  return getToken(MermaidFlowchartParser::STYLE_SEPARATOR, 0);
}

MermaidFlowchartParser::ShapeDataContext* MermaidFlowchartParser::NodeContext::shapeData() {
  return getRuleContext<MermaidFlowchartParser::ShapeDataContext>(0);
}


size_t MermaidFlowchartParser::NodeContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleNode;
}


MermaidFlowchartParser::NodeContext* MermaidFlowchartParser::node() {
  NodeContext *_localctx = _tracker.createInstance<NodeContext>(_ctx, getState());
  enterRule(_localctx, 10, MermaidFlowchartParser::RuleNode);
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
    setState(122);
    match(MermaidFlowchartParser::NAME);
    setState(124);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4397509640192) != 0)) {
      setState(123);
      shape();
    }
    setState(128);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidFlowchartParser::STYLE_SEPARATOR) {
      setState(126);
      match(MermaidFlowchartParser::STYLE_SEPARATOR);
      setState(127);
      antlrcpp::downCast<NodeContext *>(_localctx)->style = match(MermaidFlowchartParser::NAME);
    }
    setState(131);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidFlowchartParser::SHAPE_DATA) {
      setState(130);
      shapeData();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ShapeDataContext ------------------------------------------------------------------

MermaidFlowchartParser::ShapeDataContext::ShapeDataContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidFlowchartParser::ShapeDataContext::SHAPE_DATA() {
  return getToken(MermaidFlowchartParser::SHAPE_DATA, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeDataContext::DATA_CLOSE() {
  return getToken(MermaidFlowchartParser::DATA_CLOSE, 0);
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::ShapeDataContext::DATA_TEXT() {
  return getTokens(MermaidFlowchartParser::DATA_TEXT);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeDataContext::DATA_TEXT(size_t i) {
  return getToken(MermaidFlowchartParser::DATA_TEXT, i);
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::ShapeDataContext::DATA_STRING() {
  return getTokens(MermaidFlowchartParser::DATA_STRING);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeDataContext::DATA_STRING(size_t i) {
  return getToken(MermaidFlowchartParser::DATA_STRING, i);
}


size_t MermaidFlowchartParser::ShapeDataContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleShapeData;
}


MermaidFlowchartParser::ShapeDataContext* MermaidFlowchartParser::shapeData() {
  ShapeDataContext *_localctx = _tracker.createInstance<ShapeDataContext>(_ctx, getState());
  enterRule(_localctx, 12, MermaidFlowchartParser::RuleShapeData);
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
    match(MermaidFlowchartParser::SHAPE_DATA);
    setState(137);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == MermaidFlowchartParser::DATA_STRING

    || _la == MermaidFlowchartParser::DATA_TEXT) {
      setState(134);
      _la = _input->LA(1);
      if (!(_la == MermaidFlowchartParser::DATA_STRING

      || _la == MermaidFlowchartParser::DATA_TEXT)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(139);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(140);
    match(MermaidFlowchartParser::DATA_CLOSE);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ShapeContext ------------------------------------------------------------------

MermaidFlowchartParser::ShapeContext::ShapeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_DOUBLE_CIRCLE() {
  return getToken(MermaidFlowchartParser::OPEN_DOUBLE_CIRCLE, 0);
}

MermaidFlowchartParser::LabelTextContext* MermaidFlowchartParser::ShapeContext::labelText() {
  return getRuleContext<MermaidFlowchartParser::LabelTextContext>(0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_DOUBLE_CIRCLE() {
  return getToken(MermaidFlowchartParser::CLOSE_DOUBLE_CIRCLE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_CIRCLE() {
  return getToken(MermaidFlowchartParser::OPEN_CIRCLE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_CIRCLE() {
  return getToken(MermaidFlowchartParser::CLOSE_CIRCLE, 0);
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::ShapeContext::OPEN_ROUND() {
  return getTokens(MermaidFlowchartParser::OPEN_ROUND);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_ROUND(size_t i) {
  return getToken(MermaidFlowchartParser::OPEN_ROUND, i);
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::ShapeContext::CLOSE_ROUND() {
  return getTokens(MermaidFlowchartParser::CLOSE_ROUND);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_ROUND(size_t i) {
  return getToken(MermaidFlowchartParser::CLOSE_ROUND, i);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_STADIUM() {
  return getToken(MermaidFlowchartParser::OPEN_STADIUM, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_STADIUM() {
  return getToken(MermaidFlowchartParser::CLOSE_STADIUM, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_CYLINDER() {
  return getToken(MermaidFlowchartParser::OPEN_CYLINDER, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_CYLINDER() {
  return getToken(MermaidFlowchartParser::CLOSE_CYLINDER, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_SUBROUTINE() {
  return getToken(MermaidFlowchartParser::OPEN_SUBROUTINE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_SUBROUTINE() {
  return getToken(MermaidFlowchartParser::CLOSE_SUBROUTINE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_ELLIPSE() {
  return getToken(MermaidFlowchartParser::OPEN_ELLIPSE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::ELLIPSE_CLOSE() {
  return getToken(MermaidFlowchartParser::ELLIPSE_CLOSE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_TRAPEZOID() {
  return getToken(MermaidFlowchartParser::OPEN_TRAPEZOID, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::TRAPEZOID_CLOSE() {
  return getToken(MermaidFlowchartParser::TRAPEZOID_CLOSE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::INV_TRAPEZOID_CLOSE() {
  return getToken(MermaidFlowchartParser::INV_TRAPEZOID_CLOSE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_INV_TRAPEZOID() {
  return getToken(MermaidFlowchartParser::OPEN_INV_TRAPEZOID, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_SQUARE() {
  return getToken(MermaidFlowchartParser::OPEN_SQUARE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_SQUARE() {
  return getToken(MermaidFlowchartParser::CLOSE_SQUARE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_HEXAGON() {
  return getToken(MermaidFlowchartParser::OPEN_HEXAGON, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_HEXAGON() {
  return getToken(MermaidFlowchartParser::CLOSE_HEXAGON, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_DIAMOND() {
  return getToken(MermaidFlowchartParser::OPEN_DIAMOND, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::CLOSE_DIAMOND() {
  return getToken(MermaidFlowchartParser::CLOSE_DIAMOND, 0);
}

tree::TerminalNode* MermaidFlowchartParser::ShapeContext::OPEN_ODD() {
  return getToken(MermaidFlowchartParser::OPEN_ODD, 0);
}


size_t MermaidFlowchartParser::ShapeContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleShape;
}


MermaidFlowchartParser::ShapeContext* MermaidFlowchartParser::shape() {
  ShapeContext *_localctx = _tracker.createInstance<ShapeContext>(_ctx, getState());
  enterRule(_localctx, 14, MermaidFlowchartParser::RuleShape);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(200);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 21, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(142);
      match(MermaidFlowchartParser::OPEN_DOUBLE_CIRCLE);
      setState(143);
      labelText();
      setState(144);
      match(MermaidFlowchartParser::CLOSE_DOUBLE_CIRCLE);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(146);
      match(MermaidFlowchartParser::OPEN_CIRCLE);
      setState(147);
      labelText();
      setState(148);
      match(MermaidFlowchartParser::CLOSE_CIRCLE);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(150);
      match(MermaidFlowchartParser::OPEN_ROUND);
      setState(151);
      match(MermaidFlowchartParser::OPEN_ROUND);
      setState(152);
      labelText();
      setState(153);
      match(MermaidFlowchartParser::CLOSE_ROUND);
      setState(154);
      match(MermaidFlowchartParser::CLOSE_ROUND);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(156);
      match(MermaidFlowchartParser::OPEN_STADIUM);
      setState(157);
      labelText();
      setState(158);
      match(MermaidFlowchartParser::CLOSE_STADIUM);
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(160);
      match(MermaidFlowchartParser::OPEN_CYLINDER);
      setState(161);
      labelText();
      setState(162);
      match(MermaidFlowchartParser::CLOSE_CYLINDER);
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(164);
      match(MermaidFlowchartParser::OPEN_SUBROUTINE);
      setState(165);
      labelText();
      setState(166);
      match(MermaidFlowchartParser::CLOSE_SUBROUTINE);
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(168);
      match(MermaidFlowchartParser::OPEN_ELLIPSE);
      setState(169);
      labelText();
      setState(170);
      match(MermaidFlowchartParser::ELLIPSE_CLOSE);
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(172);
      match(MermaidFlowchartParser::OPEN_TRAPEZOID);
      setState(173);
      labelText();
      setState(174);
      _la = _input->LA(1);
      if (!(_la == MermaidFlowchartParser::TRAPEZOID_CLOSE

      || _la == MermaidFlowchartParser::INV_TRAPEZOID_CLOSE)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(176);
      match(MermaidFlowchartParser::OPEN_INV_TRAPEZOID);
      setState(177);
      labelText();
      setState(178);
      _la = _input->LA(1);
      if (!(_la == MermaidFlowchartParser::TRAPEZOID_CLOSE

      || _la == MermaidFlowchartParser::INV_TRAPEZOID_CLOSE)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(180);
      match(MermaidFlowchartParser::OPEN_SQUARE);
      setState(181);
      labelText();
      setState(182);
      match(MermaidFlowchartParser::CLOSE_SQUARE);
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(184);
      match(MermaidFlowchartParser::OPEN_ROUND);
      setState(185);
      labelText();
      setState(186);
      match(MermaidFlowchartParser::CLOSE_ROUND);
      break;
    }

    case 12: {
      enterOuterAlt(_localctx, 12);
      setState(188);
      match(MermaidFlowchartParser::OPEN_HEXAGON);
      setState(189);
      labelText();
      setState(190);
      match(MermaidFlowchartParser::CLOSE_HEXAGON);
      break;
    }

    case 13: {
      enterOuterAlt(_localctx, 13);
      setState(192);
      match(MermaidFlowchartParser::OPEN_DIAMOND);
      setState(193);
      labelText();
      setState(194);
      match(MermaidFlowchartParser::CLOSE_DIAMOND);
      break;
    }

    case 14: {
      enterOuterAlt(_localctx, 14);
      setState(196);
      match(MermaidFlowchartParser::OPEN_ODD);
      setState(197);
      labelText();
      setState(198);
      match(MermaidFlowchartParser::CLOSE_SQUARE);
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

//----------------- LinkContext ------------------------------------------------------------------

MermaidFlowchartParser::LinkContext::LinkContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidFlowchartParser::LinkContext::LINK() {
  return getToken(MermaidFlowchartParser::LINK, 0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkContext::PIPE() {
  return getToken(MermaidFlowchartParser::PIPE, 0);
}

MermaidFlowchartParser::LabelTextContext* MermaidFlowchartParser::LinkContext::labelText() {
  return getRuleContext<MermaidFlowchartParser::LabelTextContext>(0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkContext::CLOSE_PIPE() {
  return getToken(MermaidFlowchartParser::CLOSE_PIPE, 0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkContext::LINK_ID() {
  return getToken(MermaidFlowchartParser::LINK_ID, 0);
}

tree::TerminalNode* MermaidFlowchartParser::LinkContext::START_LINK() {
  return getToken(MermaidFlowchartParser::START_LINK, 0);
}


size_t MermaidFlowchartParser::LinkContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleLink;
}


MermaidFlowchartParser::LinkContext* MermaidFlowchartParser::link() {
  LinkContext *_localctx = _tracker.createInstance<LinkContext>(_ctx, getState());
  enterRule(_localctx, 16, MermaidFlowchartParser::RuleLink);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(219);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 25, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(203);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidFlowchartParser::LINK_ID) {
        setState(202);
        antlrcpp::downCast<LinkContext *>(_localctx)->id = match(MermaidFlowchartParser::LINK_ID);
      }
      setState(205);
      antlrcpp::downCast<LinkContext *>(_localctx)->open = match(MermaidFlowchartParser::LINK);
      setState(210);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidFlowchartParser::PIPE) {
        setState(206);
        match(MermaidFlowchartParser::PIPE);
        setState(207);
        labelText();
        setState(208);
        match(MermaidFlowchartParser::CLOSE_PIPE);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(213);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidFlowchartParser::LINK_ID) {
        setState(212);
        antlrcpp::downCast<LinkContext *>(_localctx)->id = match(MermaidFlowchartParser::LINK_ID);
      }
      setState(215);
      match(MermaidFlowchartParser::START_LINK);
      setState(216);
      labelText();
      setState(217);
      antlrcpp::downCast<LinkContext *>(_localctx)->close = match(MermaidFlowchartParser::LINK);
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

//----------------- LabelTextContext ------------------------------------------------------------------

MermaidFlowchartParser::LabelTextContext::LabelTextContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::LabelTextContext::TEXT() {
  return getTokens(MermaidFlowchartParser::TEXT);
}

tree::TerminalNode* MermaidFlowchartParser::LabelTextContext::TEXT(size_t i) {
  return getToken(MermaidFlowchartParser::TEXT, i);
}

std::vector<tree::TerminalNode *> MermaidFlowchartParser::LabelTextContext::STRING() {
  return getTokens(MermaidFlowchartParser::STRING);
}

tree::TerminalNode* MermaidFlowchartParser::LabelTextContext::STRING(size_t i) {
  return getToken(MermaidFlowchartParser::STRING, i);
}


size_t MermaidFlowchartParser::LabelTextContext::getRuleIndex() const {
  return MermaidFlowchartParser::RuleLabelText;
}


MermaidFlowchartParser::LabelTextContext* MermaidFlowchartParser::labelText() {
  LabelTextContext *_localctx = _tracker.createInstance<LabelTextContext>(_ctx, getState());
  enterRule(_localctx, 18, MermaidFlowchartParser::RuleLabelText);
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
    setState(222); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(221);
      _la = _input->LA(1);
      if (!(_la == MermaidFlowchartParser::TEXT

      || _la == MermaidFlowchartParser::STRING)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(224); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == MermaidFlowchartParser::TEXT

    || _la == MermaidFlowchartParser::STRING);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void MermaidFlowchartParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  mermaidflowchartparserParserInitialize();
#else
  ::antlr4::internal::call_once(mermaidflowchartparserParserOnceFlag, mermaidflowchartparserParserInitialize);
#endif
}
