
// Generated from MermaidClassParser.g4 by ANTLR 4.13.2



#include "MermaidClassParser.h"


using namespace antlrcpp;
using namespace StructuraSystems::Mermaid;

using namespace antlr4;

namespace {

struct MermaidClassParserStaticData final {
  MermaidClassParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  MermaidClassParserStaticData(const MermaidClassParserStaticData&) = delete;
  MermaidClassParserStaticData(MermaidClassParserStaticData&&) = delete;
  MermaidClassParserStaticData& operator=(const MermaidClassParserStaticData&) = delete;
  MermaidClassParserStaticData& operator=(MermaidClassParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag mermaidclassparserParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<MermaidClassParserStaticData> mermaidclassparserParserStaticData = nullptr;

void mermaidclassparserParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (mermaidclassparserParserStaticData != nullptr) {
    return;
  }
#else
  assert(mermaidclassparserParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<MermaidClassParserStaticData>(
    std::vector<std::string>{
      "item", "classDeclaration", "relation", "endName", "annotation", "generic", 
      "name"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
      "", "'class'", "'namespace'", "", "'note'", "'classDef'", "'style'", 
      "'cssClass'", "'click'", "'link'", "'callback'", "", "'href'", "", 
      "", "", "", "','", "", "", "", "", "", "", "", "", "", "", "", "", 
      "", "':::'", "", "'{'"
    },
    std::vector<std::string>{
      "", "NEWLINE", "RELATION", "NAME", "BACKTICK", "GENERIC", "STRING", 
      "STYLE_SEPARATOR", "LABEL", "STRUCT_START", "STRUCT_STOP", "WS", "PERCENT_COMMENT", 
      "ACC_TITLE", "ACC_DESCR", "ACC_DESCR_OPEN", "DIRECTION", "CLASS_DIAGRAM", 
      "CLASS", "NAMESPACE", "NOTE_FOR", "NOTE", "CLASSDEF", "STYLE", "CSSCLASS", 
      "CLICK", "LINK", "CALLBACK", "CALL", "HREF", "LINK_TARGET", "ANNOTATION", 
      "LBRACKET", "RBRACKET", "COMMA", "INVALID", "BODY_WS", "BODY_COMMENT", 
      "MEMBER", "NAMESPACE_WS", "STYLE_NAMES_WS", "STYLE_NAMES", "STYLE_REST_WS", 
      "STYLES", "ACC_TITLE_VALUE", "ACC_DESCR_VALUE", "ACC_DESCR_CLOSE", 
      "ACC_DESCR_MULTILINE_VALUE", "SEPARATOR", "CLOSE_BRACE", "NAMESPACE_OPEN"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,50,197,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,1,
  	0,1,0,3,0,17,8,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,3,0,27,8,0,1,0,1,0,1,
  	0,1,0,1,0,1,0,3,0,35,8,0,1,0,1,0,1,0,1,0,3,0,41,8,0,1,0,1,0,3,0,45,8,
  	0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,3,0,56,8,0,1,0,3,0,59,8,0,1,0,1,
  	0,1,0,1,0,1,0,1,0,3,0,67,8,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,
  	1,0,3,0,80,8,0,1,0,1,0,1,0,1,0,3,0,86,8,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,
  	1,0,1,0,1,0,3,0,98,8,0,1,0,1,0,1,0,3,0,103,8,0,1,0,3,0,106,8,0,3,0,108,
  	8,0,1,0,1,0,1,0,1,0,1,0,1,0,3,0,116,8,0,1,0,3,0,119,8,0,1,0,1,0,1,0,1,
  	0,1,0,1,0,3,0,127,8,0,1,0,1,0,1,0,1,0,3,0,133,8,0,1,0,1,0,1,0,3,0,138,
  	8,0,1,0,1,0,1,0,3,0,143,8,0,1,0,3,0,146,8,0,1,0,3,0,149,8,0,1,1,1,1,1,
  	1,3,1,154,8,1,1,1,1,1,1,1,3,1,159,8,1,1,1,1,1,3,1,163,8,1,1,1,3,1,166,
  	8,1,1,1,3,1,169,8,1,1,2,1,2,3,2,173,8,2,1,2,1,2,3,2,177,8,2,1,2,1,2,3,
  	2,181,8,2,1,3,1,3,3,3,185,8,3,1,3,1,3,3,3,189,8,3,1,4,1,4,1,5,1,5,1,6,
  	1,6,1,6,0,0,7,0,2,4,6,8,10,12,0,1,4,0,3,4,17,19,21,27,29,30,240,0,148,
  	1,0,0,0,2,150,1,0,0,0,4,170,1,0,0,0,6,182,1,0,0,0,8,190,1,0,0,0,10,192,
  	1,0,0,0,12,194,1,0,0,0,14,16,5,17,0,0,15,17,5,0,0,1,16,15,1,0,0,0,16,
  	17,1,0,0,0,17,149,1,0,0,0,18,19,3,2,1,0,19,20,5,0,0,1,20,149,1,0,0,0,
  	21,22,3,4,2,0,22,23,5,0,0,1,23,149,1,0,0,0,24,26,3,12,6,0,25,27,3,10,
  	5,0,26,25,1,0,0,0,26,27,1,0,0,0,27,28,1,0,0,0,28,29,5,8,0,0,29,30,5,0,
  	0,1,30,149,1,0,0,0,31,32,3,8,4,0,32,34,3,12,6,0,33,35,3,10,5,0,34,33,
  	1,0,0,0,34,35,1,0,0,0,35,36,1,0,0,0,36,37,5,0,0,1,37,149,1,0,0,0,38,40,
  	3,12,6,0,39,41,3,10,5,0,40,39,1,0,0,0,40,41,1,0,0,0,41,44,1,0,0,0,42,
  	43,5,7,0,0,43,45,3,12,6,0,44,42,1,0,0,0,44,45,1,0,0,0,45,46,1,0,0,0,46,
  	47,5,0,0,1,47,149,1,0,0,0,48,49,5,38,0,0,49,149,5,0,0,1,50,51,5,19,0,
  	0,51,55,3,12,6,0,52,53,5,32,0,0,53,54,5,6,0,0,54,56,5,33,0,0,55,52,1,
  	0,0,0,55,56,1,0,0,0,56,58,1,0,0,0,57,59,5,9,0,0,58,57,1,0,0,0,58,59,1,
  	0,0,0,59,60,1,0,0,0,60,61,5,0,0,1,61,149,1,0,0,0,62,149,5,10,0,0,63,64,
  	5,20,0,0,64,66,3,12,6,0,65,67,3,10,5,0,66,65,1,0,0,0,66,67,1,0,0,0,67,
  	68,1,0,0,0,68,69,5,6,0,0,69,70,5,0,0,1,70,149,1,0,0,0,71,72,5,21,0,0,
  	72,73,5,6,0,0,73,149,5,0,0,1,74,75,5,16,0,0,75,149,5,0,0,1,76,77,5,22,
  	0,0,77,79,5,41,0,0,78,80,5,43,0,0,79,78,1,0,0,0,79,80,1,0,0,0,80,81,1,
  	0,0,0,81,149,5,0,0,1,82,83,5,23,0,0,83,85,5,41,0,0,84,86,5,43,0,0,85,
  	84,1,0,0,0,85,86,1,0,0,0,86,87,1,0,0,0,87,149,5,0,0,1,88,89,5,24,0,0,
  	89,90,5,6,0,0,90,91,3,12,6,0,91,92,5,0,0,1,92,149,1,0,0,0,93,94,5,25,
  	0,0,94,107,3,12,6,0,95,97,5,28,0,0,96,98,5,6,0,0,97,96,1,0,0,0,97,98,
  	1,0,0,0,98,108,1,0,0,0,99,100,5,29,0,0,100,102,5,6,0,0,101,103,5,6,0,
  	0,102,101,1,0,0,0,102,103,1,0,0,0,103,105,1,0,0,0,104,106,5,30,0,0,105,
  	104,1,0,0,0,105,106,1,0,0,0,106,108,1,0,0,0,107,95,1,0,0,0,107,99,1,0,
  	0,0,108,109,1,0,0,0,109,110,5,0,0,1,110,149,1,0,0,0,111,112,5,26,0,0,
  	112,113,3,12,6,0,113,115,5,6,0,0,114,116,5,6,0,0,115,114,1,0,0,0,115,
  	116,1,0,0,0,116,118,1,0,0,0,117,119,5,30,0,0,118,117,1,0,0,0,118,119,
  	1,0,0,0,119,120,1,0,0,0,120,121,5,0,0,1,121,149,1,0,0,0,122,123,5,27,
  	0,0,123,124,3,12,6,0,124,126,5,6,0,0,125,127,5,6,0,0,126,125,1,0,0,0,
  	126,127,1,0,0,0,127,128,1,0,0,0,128,129,5,0,0,1,129,149,1,0,0,0,130,132,
  	5,13,0,0,131,133,5,44,0,0,132,131,1,0,0,0,132,133,1,0,0,0,133,134,1,0,
  	0,0,134,149,5,0,0,1,135,137,5,14,0,0,136,138,5,45,0,0,137,136,1,0,0,0,
  	137,138,1,0,0,0,138,139,1,0,0,0,139,149,5,0,0,1,140,142,5,15,0,0,141,
  	143,5,47,0,0,142,141,1,0,0,0,142,143,1,0,0,0,143,145,1,0,0,0,144,146,
  	5,46,0,0,145,144,1,0,0,0,145,146,1,0,0,0,146,147,1,0,0,0,147,149,5,0,
  	0,1,148,14,1,0,0,0,148,18,1,0,0,0,148,21,1,0,0,0,148,24,1,0,0,0,148,31,
  	1,0,0,0,148,38,1,0,0,0,148,48,1,0,0,0,148,50,1,0,0,0,148,62,1,0,0,0,148,
  	63,1,0,0,0,148,71,1,0,0,0,148,74,1,0,0,0,148,76,1,0,0,0,148,82,1,0,0,
  	0,148,88,1,0,0,0,148,93,1,0,0,0,148,111,1,0,0,0,148,122,1,0,0,0,148,130,
  	1,0,0,0,148,135,1,0,0,0,148,140,1,0,0,0,149,1,1,0,0,0,150,151,5,18,0,
  	0,151,153,3,12,6,0,152,154,3,10,5,0,153,152,1,0,0,0,153,154,1,0,0,0,154,
  	158,1,0,0,0,155,156,5,32,0,0,156,157,5,6,0,0,157,159,5,33,0,0,158,155,
  	1,0,0,0,158,159,1,0,0,0,159,162,1,0,0,0,160,161,5,7,0,0,161,163,3,12,
  	6,0,162,160,1,0,0,0,162,163,1,0,0,0,163,165,1,0,0,0,164,166,3,8,4,0,165,
  	164,1,0,0,0,165,166,1,0,0,0,166,168,1,0,0,0,167,169,5,9,0,0,168,167,1,
  	0,0,0,168,169,1,0,0,0,169,3,1,0,0,0,170,172,3,6,3,0,171,173,5,6,0,0,172,
  	171,1,0,0,0,172,173,1,0,0,0,173,174,1,0,0,0,174,176,5,2,0,0,175,177,5,
  	6,0,0,176,175,1,0,0,0,176,177,1,0,0,0,177,178,1,0,0,0,178,180,3,6,3,0,
  	179,181,5,8,0,0,180,179,1,0,0,0,180,181,1,0,0,0,181,5,1,0,0,0,182,184,
  	3,12,6,0,183,185,3,10,5,0,184,183,1,0,0,0,184,185,1,0,0,0,185,188,1,0,
  	0,0,186,187,5,7,0,0,187,189,3,12,6,0,188,186,1,0,0,0,188,189,1,0,0,0,
  	189,7,1,0,0,0,190,191,5,31,0,0,191,9,1,0,0,0,192,193,5,5,0,0,193,11,1,
  	0,0,0,194,195,7,0,0,0,195,13,1,0,0,0,32,16,26,34,40,44,55,58,66,79,85,
  	97,102,105,107,115,118,126,132,137,142,145,148,153,158,162,165,168,172,
  	176,180,184,188
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  mermaidclassparserParserStaticData = std::move(staticData);
}

}

MermaidClassParser::MermaidClassParser(TokenStream *input) : MermaidClassParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

MermaidClassParser::MermaidClassParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  MermaidClassParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *mermaidclassparserParserStaticData->atn, mermaidclassparserParserStaticData->decisionToDFA, mermaidclassparserParserStaticData->sharedContextCache, options);
}

MermaidClassParser::~MermaidClassParser() {
  delete _interpreter;
}

const atn::ATN& MermaidClassParser::getATN() const {
  return *mermaidclassparserParserStaticData->atn;
}

std::string MermaidClassParser::getGrammarFileName() const {
  return "MermaidClassParser.g4";
}

const std::vector<std::string>& MermaidClassParser::getRuleNames() const {
  return mermaidclassparserParserStaticData->ruleNames;
}

const dfa::Vocabulary& MermaidClassParser::getVocabulary() const {
  return mermaidclassparserParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView MermaidClassParser::getSerializedATN() const {
  return mermaidclassparserParserStaticData->serializedATN;
}


//----------------- ItemContext ------------------------------------------------------------------

MermaidClassParser::ItemContext::ItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t MermaidClassParser::ItemContext::getRuleIndex() const {
  return MermaidClassParser::RuleItem;
}

void MermaidClassParser::ItemContext::copyFrom(ItemContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- ClickItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::ClickItemContext::CLICK() {
  return getToken(MermaidClassParser::CLICK, 0);
}

MermaidClassParser::NameContext* MermaidClassParser::ClickItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

tree::TerminalNode* MermaidClassParser::ClickItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::ClickItemContext::CALL() {
  return getToken(MermaidClassParser::CALL, 0);
}

tree::TerminalNode* MermaidClassParser::ClickItemContext::HREF() {
  return getToken(MermaidClassParser::HREF, 0);
}

std::vector<tree::TerminalNode *> MermaidClassParser::ClickItemContext::STRING() {
  return getTokens(MermaidClassParser::STRING);
}

tree::TerminalNode* MermaidClassParser::ClickItemContext::STRING(size_t i) {
  return getToken(MermaidClassParser::STRING, i);
}

tree::TerminalNode* MermaidClassParser::ClickItemContext::LINK_TARGET() {
  return getToken(MermaidClassParser::LINK_TARGET, 0);
}

MermaidClassParser::ClickItemContext::ClickItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- BodyItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::BodyItemContext::MEMBER() {
  return getToken(MermaidClassParser::MEMBER, 0);
}

tree::TerminalNode* MermaidClassParser::BodyItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::BodyItemContext::BodyItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::AccDescrItemContext::ACC_DESCR() {
  return getToken(MermaidClassParser::ACC_DESCR, 0);
}

tree::TerminalNode* MermaidClassParser::AccDescrItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::AccDescrItemContext::ACC_DESCR_VALUE() {
  return getToken(MermaidClassParser::ACC_DESCR_VALUE, 0);
}

MermaidClassParser::AccDescrItemContext::AccDescrItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- CallbackItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::CallbackItemContext::CALLBACK() {
  return getToken(MermaidClassParser::CALLBACK, 0);
}

MermaidClassParser::NameContext* MermaidClassParser::CallbackItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

std::vector<tree::TerminalNode *> MermaidClassParser::CallbackItemContext::STRING() {
  return getTokens(MermaidClassParser::STRING);
}

tree::TerminalNode* MermaidClassParser::CallbackItemContext::STRING(size_t i) {
  return getToken(MermaidClassParser::STRING, i);
}

tree::TerminalNode* MermaidClassParser::CallbackItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::CallbackItemContext::CallbackItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- LinkItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::LinkItemContext::LINK() {
  return getToken(MermaidClassParser::LINK, 0);
}

MermaidClassParser::NameContext* MermaidClassParser::LinkItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

std::vector<tree::TerminalNode *> MermaidClassParser::LinkItemContext::STRING() {
  return getTokens(MermaidClassParser::STRING);
}

tree::TerminalNode* MermaidClassParser::LinkItemContext::STRING(size_t i) {
  return getToken(MermaidClassParser::STRING, i);
}

tree::TerminalNode* MermaidClassParser::LinkItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::LinkItemContext::LINK_TARGET() {
  return getToken(MermaidClassParser::LINK_TARGET, 0);
}

MermaidClassParser::LinkItemContext::LinkItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- MemberItemContext ------------------------------------------------------------------

MermaidClassParser::NameContext* MermaidClassParser::MemberItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

tree::TerminalNode* MermaidClassParser::MemberItemContext::LABEL() {
  return getToken(MermaidClassParser::LABEL, 0);
}

tree::TerminalNode* MermaidClassParser::MemberItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::GenericContext* MermaidClassParser::MemberItemContext::generic() {
  return getRuleContext<MermaidClassParser::GenericContext>(0);
}

MermaidClassParser::MemberItemContext::MemberItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClassDefItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::ClassDefItemContext::CLASSDEF() {
  return getToken(MermaidClassParser::CLASSDEF, 0);
}

tree::TerminalNode* MermaidClassParser::ClassDefItemContext::STYLE_NAMES() {
  return getToken(MermaidClassParser::STYLE_NAMES, 0);
}

tree::TerminalNode* MermaidClassParser::ClassDefItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::ClassDefItemContext::STYLES() {
  return getToken(MermaidClassParser::STYLES, 0);
}

MermaidClassParser::ClassDefItemContext::ClassDefItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- ClassItemContext ------------------------------------------------------------------

MermaidClassParser::ClassDeclarationContext* MermaidClassParser::ClassItemContext::classDeclaration() {
  return getRuleContext<MermaidClassParser::ClassDeclarationContext>(0);
}

tree::TerminalNode* MermaidClassParser::ClassItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::ClassItemContext::ClassItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccTitleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::AccTitleItemContext::ACC_TITLE() {
  return getToken(MermaidClassParser::ACC_TITLE, 0);
}

tree::TerminalNode* MermaidClassParser::AccTitleItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::AccTitleItemContext::ACC_TITLE_VALUE() {
  return getToken(MermaidClassParser::ACC_TITLE_VALUE, 0);
}

MermaidClassParser::AccTitleItemContext::AccTitleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- CssClassItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::CssClassItemContext::CSSCLASS() {
  return getToken(MermaidClassParser::CSSCLASS, 0);
}

tree::TerminalNode* MermaidClassParser::CssClassItemContext::STRING() {
  return getToken(MermaidClassParser::STRING, 0);
}

MermaidClassParser::NameContext* MermaidClassParser::CssClassItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

tree::TerminalNode* MermaidClassParser::CssClassItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::CssClassItemContext::CssClassItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- BareItemContext ------------------------------------------------------------------

std::vector<MermaidClassParser::NameContext *> MermaidClassParser::BareItemContext::name() {
  return getRuleContexts<MermaidClassParser::NameContext>();
}

MermaidClassParser::NameContext* MermaidClassParser::BareItemContext::name(size_t i) {
  return getRuleContext<MermaidClassParser::NameContext>(i);
}

tree::TerminalNode* MermaidClassParser::BareItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::GenericContext* MermaidClassParser::BareItemContext::generic() {
  return getRuleContext<MermaidClassParser::GenericContext>(0);
}

tree::TerminalNode* MermaidClassParser::BareItemContext::STYLE_SEPARATOR() {
  return getToken(MermaidClassParser::STYLE_SEPARATOR, 0);
}

MermaidClassParser::BareItemContext::BareItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- StyleItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::StyleItemContext::STYLE() {
  return getToken(MermaidClassParser::STYLE, 0);
}

tree::TerminalNode* MermaidClassParser::StyleItemContext::STYLE_NAMES() {
  return getToken(MermaidClassParser::STYLE_NAMES, 0);
}

tree::TerminalNode* MermaidClassParser::StyleItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::StyleItemContext::STYLES() {
  return getToken(MermaidClassParser::STYLES, 0);
}

MermaidClassParser::StyleItemContext::StyleItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- CloseItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::CloseItemContext::STRUCT_STOP() {
  return getToken(MermaidClassParser::STRUCT_STOP, 0);
}

MermaidClassParser::CloseItemContext::CloseItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- NoteForItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::NoteForItemContext::NOTE_FOR() {
  return getToken(MermaidClassParser::NOTE_FOR, 0);
}

MermaidClassParser::NameContext* MermaidClassParser::NoteForItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

tree::TerminalNode* MermaidClassParser::NoteForItemContext::STRING() {
  return getToken(MermaidClassParser::STRING, 0);
}

tree::TerminalNode* MermaidClassParser::NoteForItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::GenericContext* MermaidClassParser::NoteForItemContext::generic() {
  return getRuleContext<MermaidClassParser::GenericContext>(0);
}

MermaidClassParser::NoteForItemContext::NoteForItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- DirectionItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::DirectionItemContext::DIRECTION() {
  return getToken(MermaidClassParser::DIRECTION, 0);
}

tree::TerminalNode* MermaidClassParser::DirectionItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::DirectionItemContext::DirectionItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- NamespaceItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::NamespaceItemContext::NAMESPACE() {
  return getToken(MermaidClassParser::NAMESPACE, 0);
}

MermaidClassParser::NameContext* MermaidClassParser::NamespaceItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

tree::TerminalNode* MermaidClassParser::NamespaceItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::NamespaceItemContext::LBRACKET() {
  return getToken(MermaidClassParser::LBRACKET, 0);
}

tree::TerminalNode* MermaidClassParser::NamespaceItemContext::STRING() {
  return getToken(MermaidClassParser::STRING, 0);
}

tree::TerminalNode* MermaidClassParser::NamespaceItemContext::RBRACKET() {
  return getToken(MermaidClassParser::RBRACKET, 0);
}

tree::TerminalNode* MermaidClassParser::NamespaceItemContext::STRUCT_START() {
  return getToken(MermaidClassParser::STRUCT_START, 0);
}

MermaidClassParser::NamespaceItemContext::NamespaceItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- HeaderItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::HeaderItemContext::CLASS_DIAGRAM() {
  return getToken(MermaidClassParser::CLASS_DIAGRAM, 0);
}

tree::TerminalNode* MermaidClassParser::HeaderItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::HeaderItemContext::HeaderItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AnnotationItemContext ------------------------------------------------------------------

MermaidClassParser::AnnotationContext* MermaidClassParser::AnnotationItemContext::annotation() {
  return getRuleContext<MermaidClassParser::AnnotationContext>(0);
}

MermaidClassParser::NameContext* MermaidClassParser::AnnotationItemContext::name() {
  return getRuleContext<MermaidClassParser::NameContext>(0);
}

tree::TerminalNode* MermaidClassParser::AnnotationItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::GenericContext* MermaidClassParser::AnnotationItemContext::generic() {
  return getRuleContext<MermaidClassParser::GenericContext>(0);
}

MermaidClassParser::AnnotationItemContext::AnnotationItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- AccDescrBlockItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::AccDescrBlockItemContext::ACC_DESCR_OPEN() {
  return getToken(MermaidClassParser::ACC_DESCR_OPEN, 0);
}

tree::TerminalNode* MermaidClassParser::AccDescrBlockItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

tree::TerminalNode* MermaidClassParser::AccDescrBlockItemContext::ACC_DESCR_MULTILINE_VALUE() {
  return getToken(MermaidClassParser::ACC_DESCR_MULTILINE_VALUE, 0);
}

tree::TerminalNode* MermaidClassParser::AccDescrBlockItemContext::ACC_DESCR_CLOSE() {
  return getToken(MermaidClassParser::ACC_DESCR_CLOSE, 0);
}

MermaidClassParser::AccDescrBlockItemContext::AccDescrBlockItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- NoteItemContext ------------------------------------------------------------------

tree::TerminalNode* MermaidClassParser::NoteItemContext::NOTE() {
  return getToken(MermaidClassParser::NOTE, 0);
}

tree::TerminalNode* MermaidClassParser::NoteItemContext::STRING() {
  return getToken(MermaidClassParser::STRING, 0);
}

tree::TerminalNode* MermaidClassParser::NoteItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::NoteItemContext::NoteItemContext(ItemContext *ctx) { copyFrom(ctx); }


//----------------- RelationItemContext ------------------------------------------------------------------

MermaidClassParser::RelationContext* MermaidClassParser::RelationItemContext::relation() {
  return getRuleContext<MermaidClassParser::RelationContext>(0);
}

tree::TerminalNode* MermaidClassParser::RelationItemContext::EOF() {
  return getToken(MermaidClassParser::EOF, 0);
}

MermaidClassParser::RelationItemContext::RelationItemContext(ItemContext *ctx) { copyFrom(ctx); }


MermaidClassParser::ItemContext* MermaidClassParser::item() {
  ItemContext *_localctx = _tracker.createInstance<ItemContext>(_ctx, getState());
  enterRule(_localctx, 0, MermaidClassParser::RuleItem);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(148);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 21, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<MermaidClassParser::HeaderItemContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(14);
      match(MermaidClassParser::CLASS_DIAGRAM);
      setState(16);
      _errHandler->sync(this);

      switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx)) {
      case 1: {
        setState(15);
        match(MermaidClassParser::EOF);
        break;
      }

      default:
        break;
      }
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<MermaidClassParser::ClassItemContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(18);
      classDeclaration();
      setState(19);
      match(MermaidClassParser::EOF);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<MermaidClassParser::RelationItemContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(21);
      relation();
      setState(22);
      match(MermaidClassParser::EOF);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<MermaidClassParser::MemberItemContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(24);
      name();
      setState(26);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::GENERIC) {
        setState(25);
        generic();
      }
      setState(28);
      match(MermaidClassParser::LABEL);
      setState(29);
      match(MermaidClassParser::EOF);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<MermaidClassParser::AnnotationItemContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(31);
      annotation();
      setState(32);
      name();
      setState(34);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::GENERIC) {
        setState(33);
        generic();
      }
      setState(36);
      match(MermaidClassParser::EOF);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<MermaidClassParser::BareItemContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(38);
      name();
      setState(40);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::GENERIC) {
        setState(39);
        generic();
      }
      setState(44);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::STYLE_SEPARATOR) {
        setState(42);
        match(MermaidClassParser::STYLE_SEPARATOR);
        setState(43);
        antlrcpp::downCast<BareItemContext *>(_localctx)->style = name();
      }
      setState(46);
      match(MermaidClassParser::EOF);
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<MermaidClassParser::BodyItemContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(48);
      match(MermaidClassParser::MEMBER);
      setState(49);
      match(MermaidClassParser::EOF);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<MermaidClassParser::NamespaceItemContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(50);
      match(MermaidClassParser::NAMESPACE);
      setState(51);
      name();
      setState(55);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::LBRACKET) {
        setState(52);
        match(MermaidClassParser::LBRACKET);
        setState(53);
        match(MermaidClassParser::STRING);
        setState(54);
        match(MermaidClassParser::RBRACKET);
      }
      setState(58);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::STRUCT_START) {
        setState(57);
        match(MermaidClassParser::STRUCT_START);
      }
      setState(60);
      match(MermaidClassParser::EOF);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<MermaidClassParser::CloseItemContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(62);
      match(MermaidClassParser::STRUCT_STOP);
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<MermaidClassParser::NoteForItemContext>(_localctx);
      enterOuterAlt(_localctx, 10);
      setState(63);
      match(MermaidClassParser::NOTE_FOR);
      setState(64);
      name();
      setState(66);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::GENERIC) {
        setState(65);
        generic();
      }
      setState(68);
      match(MermaidClassParser::STRING);
      setState(69);
      match(MermaidClassParser::EOF);
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<MermaidClassParser::NoteItemContext>(_localctx);
      enterOuterAlt(_localctx, 11);
      setState(71);
      match(MermaidClassParser::NOTE);
      setState(72);
      match(MermaidClassParser::STRING);
      setState(73);
      match(MermaidClassParser::EOF);
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<MermaidClassParser::DirectionItemContext>(_localctx);
      enterOuterAlt(_localctx, 12);
      setState(74);
      match(MermaidClassParser::DIRECTION);
      setState(75);
      match(MermaidClassParser::EOF);
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<MermaidClassParser::ClassDefItemContext>(_localctx);
      enterOuterAlt(_localctx, 13);
      setState(76);
      match(MermaidClassParser::CLASSDEF);
      setState(77);
      match(MermaidClassParser::STYLE_NAMES);
      setState(79);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::STYLES) {
        setState(78);
        match(MermaidClassParser::STYLES);
      }
      setState(81);
      match(MermaidClassParser::EOF);
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<MermaidClassParser::StyleItemContext>(_localctx);
      enterOuterAlt(_localctx, 14);
      setState(82);
      match(MermaidClassParser::STYLE);
      setState(83);
      match(MermaidClassParser::STYLE_NAMES);
      setState(85);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::STYLES) {
        setState(84);
        match(MermaidClassParser::STYLES);
      }
      setState(87);
      match(MermaidClassParser::EOF);
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<MermaidClassParser::CssClassItemContext>(_localctx);
      enterOuterAlt(_localctx, 15);
      setState(88);
      match(MermaidClassParser::CSSCLASS);
      setState(89);
      match(MermaidClassParser::STRING);
      setState(90);
      name();
      setState(91);
      match(MermaidClassParser::EOF);
      break;
    }

    case 16: {
      _localctx = _tracker.createInstance<MermaidClassParser::ClickItemContext>(_localctx);
      enterOuterAlt(_localctx, 16);
      setState(93);
      match(MermaidClassParser::CLICK);
      setState(94);
      name();
      setState(107);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case MermaidClassParser::CALL: {
          setState(95);
          match(MermaidClassParser::CALL);
          setState(97);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if (_la == MermaidClassParser::STRING) {
            setState(96);
            match(MermaidClassParser::STRING);
          }
          break;
        }

        case MermaidClassParser::HREF: {
          setState(99);
          match(MermaidClassParser::HREF);
          setState(100);
          match(MermaidClassParser::STRING);
          setState(102);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if (_la == MermaidClassParser::STRING) {
            setState(101);
            match(MermaidClassParser::STRING);
          }
          setState(105);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if (_la == MermaidClassParser::LINK_TARGET) {
            setState(104);
            match(MermaidClassParser::LINK_TARGET);
          }
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(109);
      match(MermaidClassParser::EOF);
      break;
    }

    case 17: {
      _localctx = _tracker.createInstance<MermaidClassParser::LinkItemContext>(_localctx);
      enterOuterAlt(_localctx, 17);
      setState(111);
      match(MermaidClassParser::LINK);
      setState(112);
      name();
      setState(113);
      match(MermaidClassParser::STRING);
      setState(115);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::STRING) {
        setState(114);
        match(MermaidClassParser::STRING);
      }
      setState(118);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::LINK_TARGET) {
        setState(117);
        match(MermaidClassParser::LINK_TARGET);
      }
      setState(120);
      match(MermaidClassParser::EOF);
      break;
    }

    case 18: {
      _localctx = _tracker.createInstance<MermaidClassParser::CallbackItemContext>(_localctx);
      enterOuterAlt(_localctx, 18);
      setState(122);
      match(MermaidClassParser::CALLBACK);
      setState(123);
      name();
      setState(124);
      match(MermaidClassParser::STRING);
      setState(126);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::STRING) {
        setState(125);
        match(MermaidClassParser::STRING);
      }
      setState(128);
      match(MermaidClassParser::EOF);
      break;
    }

    case 19: {
      _localctx = _tracker.createInstance<MermaidClassParser::AccTitleItemContext>(_localctx);
      enterOuterAlt(_localctx, 19);
      setState(130);
      match(MermaidClassParser::ACC_TITLE);
      setState(132);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::ACC_TITLE_VALUE) {
        setState(131);
        match(MermaidClassParser::ACC_TITLE_VALUE);
      }
      setState(134);
      match(MermaidClassParser::EOF);
      break;
    }

    case 20: {
      _localctx = _tracker.createInstance<MermaidClassParser::AccDescrItemContext>(_localctx);
      enterOuterAlt(_localctx, 20);
      setState(135);
      match(MermaidClassParser::ACC_DESCR);
      setState(137);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::ACC_DESCR_VALUE) {
        setState(136);
        match(MermaidClassParser::ACC_DESCR_VALUE);
      }
      setState(139);
      match(MermaidClassParser::EOF);
      break;
    }

    case 21: {
      _localctx = _tracker.createInstance<MermaidClassParser::AccDescrBlockItemContext>(_localctx);
      enterOuterAlt(_localctx, 21);
      setState(140);
      match(MermaidClassParser::ACC_DESCR_OPEN);
      setState(142);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::ACC_DESCR_MULTILINE_VALUE) {
        setState(141);
        match(MermaidClassParser::ACC_DESCR_MULTILINE_VALUE);
      }
      setState(145);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == MermaidClassParser::ACC_DESCR_CLOSE) {
        setState(144);
        antlrcpp::downCast<AccDescrBlockItemContext *>(_localctx)->close = match(MermaidClassParser::ACC_DESCR_CLOSE);
      }
      setState(147);
      match(MermaidClassParser::EOF);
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

//----------------- ClassDeclarationContext ------------------------------------------------------------------

MermaidClassParser::ClassDeclarationContext::ClassDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidClassParser::ClassDeclarationContext::CLASS() {
  return getToken(MermaidClassParser::CLASS, 0);
}

std::vector<MermaidClassParser::NameContext *> MermaidClassParser::ClassDeclarationContext::name() {
  return getRuleContexts<MermaidClassParser::NameContext>();
}

MermaidClassParser::NameContext* MermaidClassParser::ClassDeclarationContext::name(size_t i) {
  return getRuleContext<MermaidClassParser::NameContext>(i);
}

MermaidClassParser::GenericContext* MermaidClassParser::ClassDeclarationContext::generic() {
  return getRuleContext<MermaidClassParser::GenericContext>(0);
}

tree::TerminalNode* MermaidClassParser::ClassDeclarationContext::LBRACKET() {
  return getToken(MermaidClassParser::LBRACKET, 0);
}

tree::TerminalNode* MermaidClassParser::ClassDeclarationContext::STRING() {
  return getToken(MermaidClassParser::STRING, 0);
}

tree::TerminalNode* MermaidClassParser::ClassDeclarationContext::RBRACKET() {
  return getToken(MermaidClassParser::RBRACKET, 0);
}

tree::TerminalNode* MermaidClassParser::ClassDeclarationContext::STYLE_SEPARATOR() {
  return getToken(MermaidClassParser::STYLE_SEPARATOR, 0);
}

MermaidClassParser::AnnotationContext* MermaidClassParser::ClassDeclarationContext::annotation() {
  return getRuleContext<MermaidClassParser::AnnotationContext>(0);
}

tree::TerminalNode* MermaidClassParser::ClassDeclarationContext::STRUCT_START() {
  return getToken(MermaidClassParser::STRUCT_START, 0);
}


size_t MermaidClassParser::ClassDeclarationContext::getRuleIndex() const {
  return MermaidClassParser::RuleClassDeclaration;
}


MermaidClassParser::ClassDeclarationContext* MermaidClassParser::classDeclaration() {
  ClassDeclarationContext *_localctx = _tracker.createInstance<ClassDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 2, MermaidClassParser::RuleClassDeclaration);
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
    setState(150);
    match(MermaidClassParser::CLASS);
    setState(151);
    name();
    setState(153);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::GENERIC) {
      setState(152);
      generic();
    }
    setState(158);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::LBRACKET) {
      setState(155);
      match(MermaidClassParser::LBRACKET);
      setState(156);
      match(MermaidClassParser::STRING);
      setState(157);
      match(MermaidClassParser::RBRACKET);
    }
    setState(162);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::STYLE_SEPARATOR) {
      setState(160);
      match(MermaidClassParser::STYLE_SEPARATOR);
      setState(161);
      antlrcpp::downCast<ClassDeclarationContext *>(_localctx)->style = name();
    }
    setState(165);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::ANNOTATION) {
      setState(164);
      annotation();
    }
    setState(168);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::STRUCT_START) {
      setState(167);
      antlrcpp::downCast<ClassDeclarationContext *>(_localctx)->open = match(MermaidClassParser::STRUCT_START);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- RelationContext ------------------------------------------------------------------

MermaidClassParser::RelationContext::RelationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidClassParser::RelationContext::RELATION() {
  return getToken(MermaidClassParser::RELATION, 0);
}

std::vector<MermaidClassParser::EndNameContext *> MermaidClassParser::RelationContext::endName() {
  return getRuleContexts<MermaidClassParser::EndNameContext>();
}

MermaidClassParser::EndNameContext* MermaidClassParser::RelationContext::endName(size_t i) {
  return getRuleContext<MermaidClassParser::EndNameContext>(i);
}

tree::TerminalNode* MermaidClassParser::RelationContext::LABEL() {
  return getToken(MermaidClassParser::LABEL, 0);
}

std::vector<tree::TerminalNode *> MermaidClassParser::RelationContext::STRING() {
  return getTokens(MermaidClassParser::STRING);
}

tree::TerminalNode* MermaidClassParser::RelationContext::STRING(size_t i) {
  return getToken(MermaidClassParser::STRING, i);
}


size_t MermaidClassParser::RelationContext::getRuleIndex() const {
  return MermaidClassParser::RuleRelation;
}


MermaidClassParser::RelationContext* MermaidClassParser::relation() {
  RelationContext *_localctx = _tracker.createInstance<RelationContext>(_ctx, getState());
  enterRule(_localctx, 4, MermaidClassParser::RuleRelation);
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
    setState(170);
    antlrcpp::downCast<RelationContext *>(_localctx)->from = endName();
    setState(172);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::STRING) {
      setState(171);
      antlrcpp::downCast<RelationContext *>(_localctx)->fromMultiplicity = match(MermaidClassParser::STRING);
    }
    setState(174);
    match(MermaidClassParser::RELATION);
    setState(176);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::STRING) {
      setState(175);
      antlrcpp::downCast<RelationContext *>(_localctx)->toMultiplicity = match(MermaidClassParser::STRING);
    }
    setState(178);
    antlrcpp::downCast<RelationContext *>(_localctx)->to = endName();
    setState(180);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::LABEL) {
      setState(179);
      match(MermaidClassParser::LABEL);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EndNameContext ------------------------------------------------------------------

MermaidClassParser::EndNameContext::EndNameContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<MermaidClassParser::NameContext *> MermaidClassParser::EndNameContext::name() {
  return getRuleContexts<MermaidClassParser::NameContext>();
}

MermaidClassParser::NameContext* MermaidClassParser::EndNameContext::name(size_t i) {
  return getRuleContext<MermaidClassParser::NameContext>(i);
}

MermaidClassParser::GenericContext* MermaidClassParser::EndNameContext::generic() {
  return getRuleContext<MermaidClassParser::GenericContext>(0);
}

tree::TerminalNode* MermaidClassParser::EndNameContext::STYLE_SEPARATOR() {
  return getToken(MermaidClassParser::STYLE_SEPARATOR, 0);
}


size_t MermaidClassParser::EndNameContext::getRuleIndex() const {
  return MermaidClassParser::RuleEndName;
}


MermaidClassParser::EndNameContext* MermaidClassParser::endName() {
  EndNameContext *_localctx = _tracker.createInstance<EndNameContext>(_ctx, getState());
  enterRule(_localctx, 6, MermaidClassParser::RuleEndName);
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
    setState(182);
    name();
    setState(184);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::GENERIC) {
      setState(183);
      generic();
    }
    setState(188);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == MermaidClassParser::STYLE_SEPARATOR) {
      setState(186);
      match(MermaidClassParser::STYLE_SEPARATOR);
      setState(187);
      antlrcpp::downCast<EndNameContext *>(_localctx)->style = name();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AnnotationContext ------------------------------------------------------------------

MermaidClassParser::AnnotationContext::AnnotationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidClassParser::AnnotationContext::ANNOTATION() {
  return getToken(MermaidClassParser::ANNOTATION, 0);
}


size_t MermaidClassParser::AnnotationContext::getRuleIndex() const {
  return MermaidClassParser::RuleAnnotation;
}


MermaidClassParser::AnnotationContext* MermaidClassParser::annotation() {
  AnnotationContext *_localctx = _tracker.createInstance<AnnotationContext>(_ctx, getState());
  enterRule(_localctx, 8, MermaidClassParser::RuleAnnotation);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(190);
    match(MermaidClassParser::ANNOTATION);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- GenericContext ------------------------------------------------------------------

MermaidClassParser::GenericContext::GenericContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidClassParser::GenericContext::GENERIC() {
  return getToken(MermaidClassParser::GENERIC, 0);
}


size_t MermaidClassParser::GenericContext::getRuleIndex() const {
  return MermaidClassParser::RuleGeneric;
}


MermaidClassParser::GenericContext* MermaidClassParser::generic() {
  GenericContext *_localctx = _tracker.createInstance<GenericContext>(_ctx, getState());
  enterRule(_localctx, 10, MermaidClassParser::RuleGeneric);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(192);
    match(MermaidClassParser::GENERIC);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NameContext ------------------------------------------------------------------

MermaidClassParser::NameContext::NameContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* MermaidClassParser::NameContext::NAME() {
  return getToken(MermaidClassParser::NAME, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::BACKTICK() {
  return getToken(MermaidClassParser::BACKTICK, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::CLASS() {
  return getToken(MermaidClassParser::CLASS, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::NAMESPACE() {
  return getToken(MermaidClassParser::NAMESPACE, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::NOTE() {
  return getToken(MermaidClassParser::NOTE, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::CLASSDEF() {
  return getToken(MermaidClassParser::CLASSDEF, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::STYLE() {
  return getToken(MermaidClassParser::STYLE, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::CSSCLASS() {
  return getToken(MermaidClassParser::CSSCLASS, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::CLICK() {
  return getToken(MermaidClassParser::CLICK, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::LINK() {
  return getToken(MermaidClassParser::LINK, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::CALLBACK() {
  return getToken(MermaidClassParser::CALLBACK, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::HREF() {
  return getToken(MermaidClassParser::HREF, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::LINK_TARGET() {
  return getToken(MermaidClassParser::LINK_TARGET, 0);
}

tree::TerminalNode* MermaidClassParser::NameContext::CLASS_DIAGRAM() {
  return getToken(MermaidClassParser::CLASS_DIAGRAM, 0);
}


size_t MermaidClassParser::NameContext::getRuleIndex() const {
  return MermaidClassParser::RuleName;
}


MermaidClassParser::NameContext* MermaidClassParser::name() {
  NameContext *_localctx = _tracker.createInstance<NameContext>(_ctx, getState());
  enterRule(_localctx, 12, MermaidClassParser::RuleName);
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
    setState(194);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 1877868568) != 0))) {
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

void MermaidClassParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  mermaidclassparserParserInitialize();
#else
  ::antlr4::internal::call_once(mermaidclassparserParserOnceFlag, mermaidclassparserParserInitialize);
#endif
}
