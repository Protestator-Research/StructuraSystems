/**
 * Builds the model from the statements of the parser and checks their meaning.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_DIAGRAMBUILDER_H
#define STRUCTURASYSTEMS_MERMAID_DIAGRAMBUILDER_H

#include "mermaid/Parser.h"

#include "MermaidSequenceParser.h"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace StructuraSystems::Mermaid {
    inline constexpr const char *MissingHeaderMessage = "A sequence diagram starts with 'sequenceDiagram'";

    class DiagramBuilder {
    public:
        explicit DiagramBuilder(ParseResult &result) : result(result) {}

        /** Wrap texts that have no own `wrap:` / `nowrap:`. */
        void setDefaultWrap(bool wrap) { defaultWrap = wrap; }

        /** The first statement does not start with `sequenceDiagram`: says so once, at its first word. */
        void reportMissingHeader(const antlr4::Token *token, int length);

        /** Takes over one successfully parsed statement. */
        void add(MermaidSequenceParser::ItemContext *item);

        /** Closes everything that is still open. */
        void finish();

        /** Adds a problem at the token. */
        void report(Severity level, const antlr4::Token *token, const std::string &message);

    private:
        /** Place of a statement, kept for problems that are only known later. */
        struct Place {
            int Line = 1;
            int Column = 0;
            int Length = 0;
        };

        struct OpenBlock {
            bool IsBox = false;
            BlockKind Kind = BlockKind::Loop;
            Place Start;
        };

        static Place placeOf(const antlr4::Token *token);
        void report(Severity level, const Place &place, const std::string &message);

        void statement(MermaidSequenceParser::ItemContext *item);
        void participantLine(MermaidSequenceParser::ParticipantLineContext *line, bool create);
        void declaration(antlr4::Token *id, ParticipantType type, MermaidSequenceParser::ConfigContext *config,
                         MermaidSequenceParser::AliasContext *alias, bool create);
        void message(MermaidSequenceParser::MessageContext *context);
        void note(MermaidSequenceParser::NoteContext *context);
        void autonumber(MermaidSequenceParser::AutonumberContext *context);
        void menu(MermaidSequenceParser::MenuContext *context);
        void box(MermaidSequenceParser::BoxItemContext *context);
        void block(MermaidSequenceParser::BlockItemContext *context);
        void section(MermaidSequenceParser::SectionItemContext *context);
        void end(antlr4::Token *token);
        void title(antlr4::Token *token);

        /** Index of the participant, declared implicitly if it is new. */
        int participant(const std::string &id, const antlr4::Token *token);
        int participantOf(antlr4::ParserRuleContext *actor);
        /** Index of a participant used in a message, note or activation. */
        int usedParticipant(antlr4::ParserRuleContext *actor);
        void activate(int index, int line);
        void deactivate(int index, const antlr4::Token *token, int line);
        void failPendingCreate();
        void failPendingDestroy();
        /** A label with its `wrap:` prefix removed and decoded. */
        std::string label(std::string_view raw, bool &wrap) const;

        ParseResult &result;
        bool defaultWrap = false;
        bool headerSeen = false;
        bool headerReported = false;

        std::unordered_map<std::string, int> ids;
        std::vector<int> activations;      ///< Open bars per participant.
        std::vector<bool> ended;           ///< The destroying message has been read.

        std::vector<OpenBlock> open;
        int ignoredBlocks = 0;             ///< Blocks beyond the depth limit that still wait for their `end`.
        int currentBox = -1;

        int pendingCreate = -1;
        Place createPlace;
        int pendingDestroy = -1;
        Place destroyPlace;

        bool numbering = false;
        std::int64_t number = 100;         ///< Hundredths.
        std::int64_t step = 100;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_DIAGRAMBUILDER_H
