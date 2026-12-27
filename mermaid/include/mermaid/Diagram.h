/**
 * Model of a sequence diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_DIAGRAM_H
#define STRUCTURASYSTEMS_MERMAID_DIAGRAM_H

#include <map>
#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    enum class ParticipantType { Participant, Actor, Boundary, Control, Entity, Database, Collections, Queue };

    /** One menu link of a participant (`link` / `links`). Not drawn. */
    struct Link {
        std::string Label;
        std::string Url;
    };

    struct Participant {
        std::string Id;
        std::string Label;       ///< Text to show, may contain '\n'.
        ParticipantType Type = ParticipantType::Participant;
        int Box = -1;            ///< Index in Diagram::Boxes, -1 without box.
        bool Created = false;    ///< Appears with a message (`create`).
        bool Destroyed = false;  ///< Ends with a message (`destroy`).
        bool Wrap = false;       ///< Wrap a long label (`wrap:`).
        int Line = 0;            ///< First line that names it.
        std::vector<Link> Links;
        std::map<std::string, std::string> Properties;
        std::string Details;
    };

    /** A group of participants (`box`). */
    struct Box {
        std::string Label;
        std::string Color;  ///< CSS text as written, empty without colour.
    };

    enum class LineStyle { Solid, Dotted };

    /** Shape at one end of a message line. */
    enum class ArrowHead {
        None,
        Filled,      ///< `->>`
        Cross,       ///< `-x`
        Async,       ///< `-)`
        HalfTop,     ///< `-|\`
        HalfBottom,  ///< `-|/`
        StickTop,    ///< `-\\`
        StickBottom  ///< `-//`
    };

    struct Message {
        int From = 0;                          ///< Index in Diagram::Participants.
        int To = 0;
        std::string Text;                      ///< Entities are decoded, `<br/>` is '\n'.
        LineStyle Style = LineStyle::Solid;
        ArrowHead HeadAtTarget = ArrowHead::None;
        ArrowHead HeadAtSource = ArrowHead::None;  ///< Bidirectional and reverse arrows.
        bool CentralAtSource = false;          ///< `()` on the source side.
        bool CentralAtTarget = false;
        bool Wrap = false;
        std::string Number;                    ///< Set while `autonumber` is on.
        bool Creates = false;                  ///< This message creates participant To.
        std::vector<int> Destroys;             ///< Participants ending with this message.
    };

    enum class NotePosition { LeftOf, RightOf, Over };

    struct Note {
        NotePosition Position = NotePosition::Over;
        int First = 0;    ///< Index in Diagram::Participants.
        int Second = -1;  ///< Only for `over A,B`.
        std::string Text;
        bool Wrap = false;
    };

    enum class BlockKind { Loop, Opt, Break, Alt, Par, ParOver, Critical, Rect };

    enum class EventKind {
        Message,
        Note,
        Activate,
        Deactivate,
        BlockStart,
        BlockSection,  ///< `else`, `and`, `option`
        BlockEnd
    };

    /**
     * One step of the diagram. The events are a flat list in the order of the text; every BlockStart has its BlockEnd
     * later in the list, so blocks nest like brackets.
     */
    struct Event {
        EventKind Kind = EventKind::Message;
        int Line = 0;
        Mermaid::Message Message;              ///< Kind Message.
        Mermaid::Note Note;                    ///< Kind Note.
        int Participant = -1;                  ///< Kinds Activate and Deactivate.
        BlockKind Block = BlockKind::Loop;     ///< Kinds BlockStart, BlockSection and BlockEnd.
        std::string Label;                     ///< Condition of a block or section.
        std::string Color;                     ///< Rect: CSS text as written.
        bool Wrap = false;                     ///< Wrap the label.
    };

    struct Diagram {
        std::string Title;
        std::string AccTitle;
        std::string AccDescription;
        std::vector<Participant> Participants;  ///< In the order of their first appearance.
        std::vector<Box> Boxes;
        std::vector<Event> Events;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_DIAGRAM_H
