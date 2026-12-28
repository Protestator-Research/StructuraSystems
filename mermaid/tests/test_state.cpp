// State diagrams: syntax, problems and layout.
#include "Helpers.h"
#include "mermaid/GraphDiagramLayout.h"

#include <cmath>
#include <fstream>
#include <sstream>

using namespace Testing;

namespace {
    StateParseResult states(const std::string &statements) {
        return parseStateDiagram("stateDiagram-v2\n" + statements);
    }

    std::string describeState(const StateParseResult &result) {
        std::string text;
        for (const Problem &problem : result.Problems) {
            text += std::to_string(problem.Line) + ":" + std::to_string(problem.Column) + " " + problem.Message + "\n";
        }
        return text;
    }

    int find(const StateDiagram &diagram, const std::string &id) {
        for (std::size_t i = 0; i < diagram.States.size(); ++i) {
            if (diagram.States[i].Id == id) return static_cast<int>(i);
        }
        return -1;
    }

    int countKind(const StateDiagram &diagram, StateKind kind) {
        int count = 0;
        for (const State &state : diagram.States) count += state.Kind == kind;
        return count;
    }

    class FixedMeasurer : public TextMeasurer {
    public:
        TextSize measure(std::string_view text, TextRole) const override {
            return {static_cast<double>(text.size()) * 7, 14};
        }
    };

    bool overlap(const Rect &a, const Rect &b) {
        return a.X < b.right() - 0.01 && b.X < a.right() - 0.01 && a.Y < b.bottom() - 0.01 && b.Y < a.bottom() - 0.01;
    }

    bool inside(const Rect &inner, const Rect &outer) {
        return inner.X >= outer.X - 0.01 && inner.Y >= outer.Y - 0.01 && inner.right() <= outer.right() + 0.01
               && inner.bottom() <= outer.bottom() + 0.01;
    }

    std::string data(const std::string &name) {
        std::ifstream file(std::string(MERMAID_TEST_DATA) + "/" + name, std::ios::binary);
        std::ostringstream content;
        content << file.rdbuf();
        return content.str();
    }

    /** Is `state` inside `container`, directly or deeper? */
    bool containedIn(const StateDiagram &diagram, int state, int container) {
        for (int p = diagram.States[static_cast<std::size_t>(state)].Parent; p >= 0;
             p = diagram.States[static_cast<std::size_t>(p)].Parent) {
            if (p == container) return true;
        }
        return false;
    }
}

#define CHECK_STATE_CLEAN(result)                                                              \
    do {                                                                                       \
        if (!(result).Problems.empty()) Testing::fail(__FILE__, __LINE__, describeState(result)); \
    } while (false)

TEST(statesDescriptionsAndTransitions) {
    const StateParseResult result = states("[*] --> A : start\nA: first\nA: second\nstate \"Long name\" as B\n"
                                           "A --> B\nB --> [*]\nx-y --> b-c\n");
    CHECK_STATE_CLEAN(result);
    const StateDiagram &diagram = result.Diagram;
    const int a = find(diagram, "A");
    const int b = find(diagram, "B");
    CHECK(a >= 0 && b >= 0);
    CHECK_EQ(diagram.States[static_cast<std::size_t>(a)].Descriptions.size(), 2u);
    // As in Mermaid, the quoted text is a description of the state; the first one is shown as its name.
    CHECK_EQ(diagram.States[static_cast<std::size_t>(b)].Descriptions.size(), 1u);
    if (!diagram.States[static_cast<std::size_t>(b)].Descriptions.empty()) {
        CHECK_EQ(diagram.States[static_cast<std::size_t>(b)].Descriptions[0], std::string("Long name"));
    }
    CHECK_EQ(countKind(diagram, StateKind::Start), 1);
    CHECK_EQ(countKind(diagram, StateKind::End), 1);
    CHECK_EQ(diagram.Transitions.size(), 4u);
    CHECK_EQ(diagram.Transitions[0].Label, std::string("start"));
}

TEST(compositesRegionsAndPseudoStates) {
    const StateParseResult result = states(
            "direction LR\nstate f <<fork>>\nstate j <<join>>\nstate c [[choice]]\nstate C {\n[*] --> x\nx --> [*]\n--\n"
            "y --> z\nstate D {\ndirection TB\nw\n}\n}\n");
    CHECK_STATE_CLEAN(result);
    const StateDiagram &diagram = result.Diagram;
    CHECK(diagram.Flow == Direction::LeftToRight);
    CHECK_EQ(countKind(diagram, StateKind::Fork), 1);
    CHECK_EQ(countKind(diagram, StateKind::Join), 1);
    CHECK_EQ(countKind(diagram, StateKind::Choice), 1);
    const int outer = find(diagram, "C");
    CHECK(outer >= 0);
    CHECK(diagram.States[static_cast<std::size_t>(outer)].Kind == StateKind::Composite);
    CHECK_EQ(diagram.States[static_cast<std::size_t>(outer)].Regions, 2);
    const int inner = find(diagram, "D");
    CHECK(diagram.States[static_cast<std::size_t>(inner)].Flow == Direction::TopToBottom);
    CHECK(containedIn(diagram, find(diagram, "w"), outer));
}

TEST(notesStylesAndIgnoredStatements) {
    const StateParseResult result = states(
            "A --> B\nnote right of A : hi\nnote left of B\n  two\n  lines\nend note\nclassDef s1 fill:red,color:white;\n"
            "class A,B s1\nA:::s1 --> B\nstyle B stroke:#000\nclick A href \"http://y\" \"tip\"\n"
            "hide empty description\nscale 350 width\naccTitle: T\naccDescr: D\n");
    CHECK_STATE_CLEAN(result);
    CHECK_EQ(result.Diagram.Notes.size(), 2u);
    CHECK(result.Diagram.Notes[1].Side == NoteSide::Left);
    CHECK_EQ(result.Diagram.Notes[1].Text, std::string("two\nlines"));
    CHECK_EQ(result.Diagram.AccDescription, std::string("D"));
}

TEST(problemsHavePlacesAndKeepTheRest) {
    const StateParseResult unclosed = states("state A {\n x --> y\n");
    CHECK(unclosed.hasErrors());
    CHECK(find(unclosed.Diagram, "y") >= 0);

    const StateParseResult broken = states("A --> B\n  -->\nB --> C\n");
    CHECK(broken.hasErrors());
    CHECK_EQ(broken.Problems.size(), 1u);
    CHECK_EQ(broken.Problems[0].Line, 3);
    CHECK_EQ(broken.Diagram.Transitions.size(), 2u);

    const StateParseResult note = states("note right of A\n text\n");
    CHECK(note.hasErrors());

    const StateParseResult unknown = states("A --> B\nclass A nothing\n");
    CHECK(!unknown.hasErrors());
    CHECK_EQ(unknown.Problems.size(), 1u);
}

TEST(examplesFromTheDocumentation) {
    const StateParseResult result = parseStateDiagram(data("states.mmd"));
    CHECK_STATE_CLEAN(result);
    CHECK(result.Diagram.States.size() > 8);
}

TEST(layoutKeepsStatesApartAndInside) {
    const StateParseResult result = parseStateDiagram(data("states.mmd"));
    const FixedMeasurer measurer;
    for (const Direction flow : {Direction::TopToBottom, Direction::BottomToTop, Direction::LeftToRight,
                                 Direction::RightToLeft}) {
        StateDiagram diagram = result.Diagram;
        diagram.Flow = flow;
        const StateLayout layout = layoutStateDiagram(diagram, measurer);
        CHECK_EQ(layout.States.size(), diagram.States.size());
        CHECK_EQ(layout.Notes.size(), diagram.Notes.size());
        const Rect whole{0, 0, layout.Width, layout.Height};
        for (const StateBoxLayout &a : layout.States) {
            CHECK(inside(a.Bounds, whole));
            for (const StateBoxLayout &b : layout.States) {
                if (a.State == b.State) continue;
                if (containedIn(diagram, a.State, b.State)) {
                    CHECK(inside(a.Bounds, b.Bounds));
                } else if (!containedIn(diagram, b.State, a.State)) {
                    CHECK(!overlap(a.Bounds, b.Bounds));
                }
            }
        }
        for (const StateNoteLayout &note : layout.Notes) {
            CHECK(inside(note.Bounds, whole));
            for (const StateBoxLayout &box : layout.States) {
                if (box.Kind != StateKind::Composite) CHECK(!overlap(note.Bounds, box.Bounds));
            }
        }
        for (const TransitionLayout &transition : layout.Transitions) {
            CHECK(transition.Points.size() >= 2);
            for (const Point &point : transition.Points) CHECK(std::isfinite(point.X) && std::isfinite(point.Y));
        }
    }
}

int main(int argc, char **argv) {
    return Testing::runAll(argc > 1 ? argv[1] : nullptr);
}
