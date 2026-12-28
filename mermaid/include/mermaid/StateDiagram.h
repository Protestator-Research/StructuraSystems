/**
 * Model of a state diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_STATEDIAGRAM_H
#define STRUCTURASYSTEMS_MERMAID_STATEDIAGRAM_H

#include "mermaid/Geometry.h"

#include <map>
#include <optional>
#include <string>
#include <vector>

namespace StructuraSystems::Mermaid {
    enum class StateKind { Simple, Composite, Start, End, Choice, Fork, Join };

    struct State {
        std::string Id;
        std::string Label;                      ///< Text to show (not used by the start, end and pseudo states).
        std::vector<std::string> Descriptions;  ///< Lines below the name.
        StateKind Kind = StateKind::Simple;
        int Parent = -1;                        ///< Index of the composite state around it.
        int Region = 0;                         ///< Concurrent region of the parent it is in.
        int Regions = 1;                        ///< Composite states: number of concurrent regions.
        std::optional<Direction> Flow;          ///< `direction` inside a composite state.
        std::vector<std::string> StyleClasses;
        std::vector<std::string> Styles;        ///< `style` statements, CSS declarations.
        std::string Link;                       ///< `click`; never opened.
        std::string Tooltip;
        int Line = 0;                           ///< First line that names it.
    };

    struct Transition {
        int From = 0;  ///< Index in StateDiagram::States.
        int To = 0;
        std::string Label;
    };

    enum class NoteSide { Left, Right };

    struct StateNoteText {
        int State = 0;
        NoteSide Side = NoteSide::Right;
        std::string Text;
    };

    struct StateDiagram {
        std::string Title;
        std::string AccTitle;
        std::string AccDescription;
        Direction Flow = Direction::TopToBottom;
        std::vector<State> States;
        std::vector<Transition> Transitions;
        std::vector<StateNoteText> Notes;
        std::map<std::string, std::string> StyleDefinitions;  ///< `classDef` name -> CSS declarations.
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_STATEDIAGRAM_H
