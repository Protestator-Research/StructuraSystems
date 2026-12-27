
#include "MermaidLexerBase.h"


// Generated from MermaidSequenceLexer.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"


namespace StructuraSystems::Mermaid {


class  MermaidSequenceLexer : public MermaidLexerBase {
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
    ID = 1, CONFIG_MODE = 2, ALIAS = 3, LINE = 4, COLOR_LINE = 5, ACC_TITLE_MODE = 6, 
    ACC_DESCR_MODE = 7, ACC_DESCR_MULTILINE_MODE = 8, ARROW_END = 9
  };

  explicit MermaidSequenceLexer(antlr4::CharStream *input);

  ~MermaidSequenceLexer() override;


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  void action(antlr4::RuleContext *context, size_t ruleIndex, size_t actionIndex) override;

  bool sempred(antlr4::RuleContext *_localctx, size_t ruleIndex, size_t predicateIndex) override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.
  void SOLID_ARROWAction(antlr4::RuleContext *context, size_t actionIndex);
  void BIDIRECTIONAL_SOLID_ARROWAction(antlr4::RuleContext *context, size_t actionIndex);
  void DOTTED_ARROWAction(antlr4::RuleContext *context, size_t actionIndex);
  void BIDIRECTIONAL_DOTTED_ARROWAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_OPEN_ARROWAction(antlr4::RuleContext *context, size_t actionIndex);
  void DOTTED_OPEN_ARROWAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_CROSSAction(antlr4::RuleContext *context, size_t actionIndex);
  void DOTTED_CROSSAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_POINTAction(antlr4::RuleContext *context, size_t actionIndex);
  void DOTTED_POINTAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_TOP_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_BOTTOM_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_TOP_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_BOTTOM_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_TOP_REVERSE_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_BOTTOM_REVERSE_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_TOP_REVERSE_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_BOTTOM_REVERSE_DOTTEDAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_TOPAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_BOTTOMAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_TOPAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_BOTTOMAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_TOP_REVERSEAction(antlr4::RuleContext *context, size_t actionIndex);
  void SOLID_ARROW_BOTTOM_REVERSEAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_TOP_REVERSEAction(antlr4::RuleContext *context, size_t actionIndex);
  void STICK_ARROW_BOTTOM_REVERSEAction(antlr4::RuleContext *context, size_t actionIndex);

  // Individual semantic predicate functions triggered by sempred() above.
  bool HASH_COMMENTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool PERCENT_COMMENTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool NUMSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool BOXSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool PARTICIPANTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ACTOR_KEYWORDSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool CREATESempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool DESTROYSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool LOOPSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool RECTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool OPTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ALTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ELSESempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool PARSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool PAR_OVERSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ANDSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool CRITICALSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool OPTIONSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool BREAKSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ENDSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool LEFT_OFSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool RIGHT_OFSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool LINKSSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool LINKSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool PROPERTIESSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool DETAILSSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool OVERSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool NOTESempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ACTIVATESempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool DEACTIVATESempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool SEQUENCE_DIAGRAMSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool AUTONUMBERSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool OFFSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ACTOR_DEFAULTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ID_HASH_COMMENTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ID_ALIASEDSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ID_CONFIGUREDSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool ID_PLAINSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool CONFIG_END_ASSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool LINE_HASH_COMMENTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool COLOR_HEXSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);
  bool COLOR_HASH_COMMENTSempred(antlr4::RuleContext *_localctx, size_t predicateIndex);

};

}  // namespace StructuraSystems::Mermaid
