/**
 * Geometry of a sequence diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_LAYOUT_H
#define STRUCTURASYSTEMS_MERMAID_LAYOUT_H

#include "mermaid/Diagram.h"
#include "mermaid/TextMeasurer.h"

#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    struct LayoutOptions {
        double Margin = 12;              ///< Free space around the diagram.
        double ParticipantPadding = 12;  ///< Inside participant boxes.
        double MinimumParticipantWidth = 100;
        double ParticipantGap = 40;      ///< Smallest distance between participant boxes.
        double IconSize = 36;            ///< Height of the figure of actors, databases, ...
        double RowGap = 14;              ///< Vertical distance between rows.
        double TextPadding = 8;
        double ActivationWidth = 10;
        double WrapWidth = 200;          ///< Line width of texts with `wrap:`.
        bool MirrorParticipants = true;  ///< Repeat the participants at the bottom.
    };

    struct Point {
        double X = 0;
        double Y = 0;
    };

    struct Rect {
        double X = 0;
        double Y = 0;
        double Width = 0;
        double Height = 0;

        double right() const { return X + Width; }
        double bottom() const { return Y + Height; }
        double centerX() const { return X + Width / 2; }
        double centerY() const { return Y + Height / 2; }
    };

    /** Lines of one text, each horizontally centred in Bounds and LineHeight high. */
    struct TextBlock {
        std::vector<std::string> Lines;
        Rect Bounds;
        double LineHeight = 0;
        TextRole Role = TextRole::Message;
    };

    /** One drawn box or figure of a participant. */
    struct ParticipantShape {
        Rect Bounds;
        Rect Icon;        ///< Empty for ParticipantType::Participant.
        TextBlock Label;
    };

    struct ParticipantLayout {
        int Participant = 0;  ///< Index in Diagram::Participants.
        ParticipantType Type = ParticipantType::Participant;
        ParticipantShape Top;
        ParticipantShape Bottom;
        bool HasBottom = false;
        double LifelineX = 0;
        double LifelineStart = 0;
        double LifelineEnd = 0;
        bool Destroyed = false;  ///< Draw a cross at (LifelineX, LifelineEnd).
    };

    struct ActivationLayout {
        int Participant = 0;
        int Depth = 0;  ///< 0 for the outermost bar.
        Rect Bounds;
    };

    struct MessageLayout {
        int From = 0;
        int To = 0;
        LineStyle Style = LineStyle::Solid;
        ArrowHead HeadAtTarget = ArrowHead::None;
        ArrowHead HeadAtSource = ArrowHead::None;
        bool CentralAtSource = false;
        bool CentralAtTarget = false;
        Point Start;              ///< At the source.
        Point End;                ///< At the target (the lower point for self messages).
        bool Self = false;
        double LoopRight = 0;     ///< Self messages: right edge of the loop.
        TextBlock Text;
        std::string Number;
        Rect NumberBounds;        ///< Empty without number.
    };

    struct NoteLayout {
        Rect Bounds;
        TextBlock Text;
    };

    struct SectionLayout {
        double Y = 0;  ///< Separator line.
        TextBlock Label;
    };

    /** A `loop`, `alt`, ... frame. */
    struct FragmentLayout {
        BlockKind Kind = BlockKind::Loop;
        int Depth = 0;
        Rect Bounds;
        Rect Tab;               ///< Corner with the keyword.
        TextBlock Keyword;
        TextBlock Condition;
        std::vector<SectionLayout> Sections;
    };

    /** Background of a `rect` block. */
    struct BackgroundLayout {
        int Depth = 0;
        Rect Bounds;
        std::string Color;
    };

    struct BoxLayout {
        Rect Bounds;
        TextBlock Label;
        std::string Color;
    };

    struct Layout {
        double Width = 0;
        double Height = 0;
        TextBlock Title;
        std::vector<BoxLayout> Boxes;
        std::vector<BackgroundLayout> Backgrounds;  ///< Outer ones first.
        std::vector<ParticipantLayout> Participants;  ///< From left to right.
        std::vector<ActivationLayout> Activations;    ///< Outer ones first.
        std::vector<FragmentLayout> Fragments;
        std::vector<MessageLayout> Messages;
        std::vector<NoteLayout> Notes;
    };

    Layout layoutSequenceDiagram(const Diagram &diagram, const TextMeasurer &measurer,
                                 const LayoutOptions &options = LayoutOptions());
}

#endif //STRUCTURASYSTEMS_MERMAID_LAYOUT_H
