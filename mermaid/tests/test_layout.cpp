// Invariants of the layout, with a measurer that needs no fonts.
#include "Helpers.h"
#include "mermaid/Layout.h"

#include <cmath>
#include <iterator>
#include <limits>
#include <random>

using namespace Testing;

namespace {
    class FakeMeasurer : public TextMeasurer {
    public:
        TextSize measure(std::string_view line, TextRole) const override {
            std::size_t characters = 0;
            for (const char c : line) characters += (static_cast<unsigned char>(c) & 0xC0) != 0x80;
            return {7.0 * static_cast<double>(characters), 16};
        }
    };

    class BrokenMeasurer : public TextMeasurer {
    public:
        TextSize measure(std::string_view, TextRole) const override {
            return {std::nan(""), -std::numeric_limits<double>::infinity()};
        }
    };

    constexpr double Tolerance = 0.01;

    Layout layoutOf(const ParseResult &result, const LayoutOptions &options = LayoutOptions()) {
        return layoutSequenceDiagram(result.Diagram, FakeMeasurer(), options);
    }

    Layout layoutOf(const std::string &statements) { return layoutOf(diagram(statements)); }

    bool inside(const Layout &layout, const Rect &r) {
        return std::isfinite(r.X) && std::isfinite(r.Y) && r.Width >= 0 && r.Height >= 0 && r.X >= -Tolerance
               && r.Y >= -Tolerance && r.right() <= layout.Width + Tolerance && r.bottom() <= layout.Height + Tolerance;
    }

    bool overlap(const Rect &a, const Rect &b) {
        return a.X < b.right() - Tolerance && b.X < a.right() - Tolerance && a.Y < b.bottom() - Tolerance
               && b.Y < a.bottom() - Tolerance;
    }

    bool contains(const Rect &outer, const Rect &inner) {
        return inner.X >= outer.X - Tolerance && inner.right() <= outer.right() + Tolerance
               && inner.Y >= outer.Y - Tolerance && inner.bottom() <= outer.bottom() + Tolerance;
    }

    /** Everything that must hold for every diagram. */
    void checkInvariants(const Layout &layout) {
        CHECK(std::isfinite(layout.Width) && std::isfinite(layout.Height) && layout.Width >= 0 && layout.Height >= 0);
        std::vector<Rect> shapes;
        const auto check = [&](const Rect &rect) {
            if (!inside(layout, rect)) {
                std::ostringstream text;
                text << "outside: " << rect.X << "," << rect.Y << " " << rect.Width << "x" << rect.Height << " in "
                     << layout.Width << "x" << layout.Height;
                Testing::fail(__FILE__, __LINE__, text.str());
            }
        };
        check(layout.Title.Bounds);
        double previousLifeline = -1;
        for (const ParticipantLayout &p : layout.Participants) {
            CHECK(p.LifelineX > previousLifeline);
            previousLifeline = p.LifelineX;
            CHECK(p.LifelineEnd >= p.LifelineStart - Tolerance);
            for (const ParticipantShape *shape : {&p.Top, p.HasBottom ? &p.Bottom : nullptr}) {
                if (shape == nullptr) continue;
                check(shape->Bounds);
                check(shape->Label.Bounds);
                CHECK(contains(shape->Bounds, shape->Label.Bounds));
                shapes.push_back(shape->Bounds);
            }
        }
        for (std::size_t i = 0; i < shapes.size(); ++i) {
            for (std::size_t j = i + 1; j < shapes.size(); ++j) CHECK(!overlap(shapes[i], shapes[j]));
        }
        double previous = 0;
        for (const MessageLayout &m : layout.Messages) {
            CHECK(m.Start.Y > previous);
            previous = m.End.Y;
            check(m.Text.Bounds);
            check(m.NumberBounds);
            check({m.Start.X, m.Start.Y, 0, 0});
            check({m.End.X, m.End.Y, 0, 0});
            if (m.Self) check({m.LoopRight, m.Start.Y, 0, 0});
        }
        for (const NoteLayout &note : layout.Notes) {
            check(note.Bounds);
            CHECK(contains(note.Bounds, note.Text.Bounds));
            for (const NoteLayout &other : layout.Notes) {
                if (&other != &note) CHECK(!overlap(note.Bounds, other.Bounds));
            }
        }
        for (const ActivationLayout &bar : layout.Activations) {
            check(bar.Bounds);
            CHECK(bar.Bounds.Height > 0);
        }
        for (const FragmentLayout &fragment : layout.Fragments) {
            check(fragment.Bounds);
            CHECK(contains(fragment.Bounds, fragment.Tab));
            CHECK(contains(fragment.Bounds, fragment.Condition.Bounds));
            double y = fragment.Bounds.Y;
            for (const SectionLayout &section : fragment.Sections) {
                CHECK(section.Y > y && section.Y < fragment.Bounds.bottom());
                y = section.Y;
                CHECK(contains(fragment.Bounds, section.Label.Bounds));
            }
        }
        for (const BackgroundLayout &background : layout.Backgrounds) check(background.Bounds);
        for (const BoxLayout &box : layout.Boxes) {
            check(box.Bounds);
            CHECK(contains(box.Bounds, box.Label.Bounds));
            for (const BoxLayout &other : layout.Boxes) {
                if (&other != &box) CHECK(!overlap(box.Bounds, other.Bounds));
            }
        }
    }
}

TEST(emptyDiagrams) {
    const Layout empty = layoutSequenceDiagram(Diagram(), FakeMeasurer());
    checkInvariants(empty);
    CHECK(empty.Participants.empty());
    CHECK(empty.Width > 0 && empty.Height > 0);
    checkInvariants(layoutOf("loop\nend\nrect red\nend\n"));
    checkInvariants(layoutOf("title Only a title that is wide\n"));
}

TEST(everythingIsInside) {
    const Layout layout = layoutOf(
            "title A very long title that is much wider than the diagram below it, really much wider indeed\n"
            "box A box with a long label that needs space\nparticipant A\nend\nbox red B\nactor B\nparticipant C\nend\n"
            "autonumber\nNote left of A: far to the left with a long text\nA->>+B: a\nB->>B: a long self message text\n"
            "Note right of C: far to the right<br/>in two lines\nC->>C: self at the right edge of the diagram\n"
            "rect red\nalt a condition that is far longer than the frame would otherwise be\nB-->>-A: b\n"
            "else another very long condition of the second section here\nA-)C: c\nend\nend\n"
            "create participant D\nC->>D: make\ndestroy D\nD->>C: gone\nNote over A,C: over\n");
    checkInvariants(layout);
    CHECK_EQ(layout.Participants.size(), 4u);
    CHECK_EQ(layout.Messages.size(), 7u);
    CHECK_EQ(layout.Boxes.size(), 2u);
    CHECK(layout.Title.Bounds.Width <= layout.Width);
}

TEST(columnsGrowWithTexts) {
    const auto distance = [](const std::string &statements) {
        const Layout layout = layoutOf("participant A\nparticipant B\n" + statements);
        checkInvariants(layout);
        return layout.Participants[1].LifelineX - layout.Participants[0].LifelineX;
    };
    const std::string text(80, 'x');
    CHECK(distance("A->>B: short\n") < 200);
    CHECK(distance("A->>B: " + text + "\n") >= 80 * 7);
    CHECK(distance("B->>A: " + text + "\n") >= 80 * 7);
    CHECK(distance("A->>A: " + text + "\n") >= 80 * 7);
    CHECK(distance("Note over A: " + text + "\n") >= 80 * 7 / 2.0);
    CHECK(distance("Note right of A: " + text + "\n") >= 80 * 7);
    CHECK(distance("Note left of B: " + text + "\n") >= 80 * 7);
    CHECK(distance("Note over A,B: " + text + "\n") >= 80 * 7 - 60);
}

TEST(messageTextsStayBetweenTheirLifelines) {
    const Layout layout = layoutOf("autonumber\nA->>B: some text here\nB->>C: and more text than before, much more\n"
                                   "C->>A: the way back\ncreate participant D\nA->>D: creating D now\n");
    checkInvariants(layout);
    for (const MessageLayout &m : layout.Messages) {
        CHECK(m.Text.Bounds.X >= std::min(m.Start.X, m.End.X));
        CHECK(m.Text.Bounds.right() <= std::max(m.Start.X, m.End.X));
    }
}

TEST(createdAndDestroyed) {
    const Layout layout = layoutOf("participant A\ncreate participant B\nA->>B: new\nB->>A: x\ndestroy B\nA->>B: end\nA->>A: y\n");
    checkInvariants(layout);
    const ParticipantLayout &a = layout.Participants[0];
    const ParticipantLayout &b = layout.Participants[1];
    CHECK(std::abs(b.Top.Bounds.centerY() - layout.Messages[0].Start.Y) < Tolerance);
    CHECK(b.Top.Bounds.Y > a.Top.Bounds.bottom() - Tolerance);
    CHECK(std::abs(layout.Messages[0].End.X - b.Top.Bounds.X) < Tolerance);
    CHECK(b.Destroyed && !b.HasBottom && a.HasBottom);
    CHECK(std::abs(b.LifelineEnd - layout.Messages[2].End.Y) < Tolerance);
    CHECK(b.LifelineEnd < a.LifelineEnd);
    CHECK(layout.Messages[2].End.X < b.LifelineX);
}

TEST(activationBars) {
    const Layout layout = layoutOf("A->>+B: a\nA->>+B: b\nB-->>-A: c\nB-->>-A: d\nactivate A\ndeactivate A\nactivate B\n");
    checkInvariants(layout);
    CHECK_EQ(layout.Activations.size(), 4u);
    CHECK_EQ(layout.Activations[1].Depth, 1);
    CHECK(layout.Activations[1].Bounds.X > layout.Activations[0].Bounds.X);
    CHECK(layout.Activations[1].Bounds.Y > layout.Activations[0].Bounds.Y);
    CHECK(layout.Activations[1].Bounds.bottom() < layout.Activations[0].Bounds.bottom());
    CHECK(std::abs(layout.Messages[0].End.X - layout.Activations[0].Bounds.X) < Tolerance);
    // A line leaving to the left starts at the left edge of the outermost bar.
    CHECK(std::abs(layout.Messages[2].Start.X - layout.Activations[0].Bounds.X) < Tolerance);
    // Still open at the end: up to the end of the lifeline.
    CHECK(std::abs(layout.Activations[3].Bounds.bottom() - layout.Participants[1].LifelineEnd) < Tolerance);
}

TEST(rowsFollowTheText) {
    const Layout layout = layoutOf("A->>B: 1\nNote over A: 2\nloop 3\nA->>B: 4\nend\nNote over B: 5\nA->>B: 6\n");
    checkInvariants(layout);
    CHECK(layout.Messages[0].Start.Y < layout.Notes[0].Bounds.Y);
    CHECK(layout.Notes[0].Bounds.bottom() < layout.Fragments[0].Bounds.Y);
    CHECK(layout.Fragments[0].Bounds.Y < layout.Messages[1].Start.Y);
    CHECK(layout.Messages[1].Start.Y < layout.Fragments[0].Bounds.bottom());
    CHECK(layout.Fragments[0].Bounds.bottom() < layout.Notes[1].Bounds.Y);
    CHECK(layout.Notes[1].Bounds.bottom() < layout.Messages[2].Start.Y);
}

TEST(nestedFrames) {
    const Layout layout = layoutOf("loop a\nalt b\nrect red\nA->>B: x\nend\nelse c\nB->>C: y\nend\nend\n");
    checkInvariants(layout);
    CHECK_EQ(layout.Fragments.size(), 2u);
    CHECK(contains(layout.Fragments[0].Bounds, layout.Fragments[1].Bounds));
    CHECK(contains(layout.Fragments[1].Bounds, layout.Backgrounds[0].Bounds));
    CHECK(contains(layout.Backgrounds[0].Bounds, layout.Messages[0].Text.Bounds));
}

TEST(boxMembersAreNeighbours) {
    const Layout layout = layoutOf("participant A\nparticipant B\nbox X\nparticipant C\nparticipant A\nend\n");
    checkInvariants(layout);
    CHECK_EQ(layout.Participants[0].Participant, 0);
    CHECK_EQ(layout.Participants[1].Participant, 2);
    CHECK_EQ(layout.Participants[2].Participant, 1);
    CHECK(layout.Boxes[0].Bounds.right() < layout.Participants[2].Top.Bounds.X);
}

TEST(wrapping) {
    const Layout layout = layoutOf("A->>B: wrap: one two three four five six seven eight nine ten eleven twelve "
                                   "thirteen fourteen fifteen sixteen\nNote over A: wrap: " + std::string(100, 'y') + "\n");
    checkInvariants(layout);
    CHECK(layout.Messages[0].Text.Lines.size() > 1);
    CHECK(layout.Messages[0].Text.Bounds.Width <= LayoutOptions().WrapWidth + Tolerance);
    CHECK(layout.Notes[0].Text.Lines.size() > 1);
    CHECK(layout.Notes[0].Text.Bounds.Width <= LayoutOptions().WrapWidth + Tolerance);
}

TEST(optionsAndBrokenInput) {
    LayoutOptions options;
    options.MirrorParticipants = false;
    const Layout layout = layoutOf(diagram("A->>B: x\n"), options);
    checkInvariants(layout);
    CHECK(!layout.Participants[0].HasBottom);
    checkInvariants(layoutSequenceDiagram(diagram("title t\nA->>B: x\nNote over A: y\n").Diagram, BrokenMeasurer()));
    // Indices that do not exist and unmatched blocks in a hand made model.
    Diagram broken = diagram("A->>B: x\nactivate A\n").Diagram;
    broken.Events[0].Message.To = 17;
    broken.Events[1].Participant = -3;
    Event event;
    event.Kind = EventKind::BlockEnd;
    broken.Events.push_back(event);
    event.Kind = EventKind::BlockSection;
    broken.Events.push_back(event);
    event.Kind = EventKind::BlockStart;
    broken.Events.push_back(event);
    broken.Participants[1].Box = 5;
    broken.Participants[0].Created = true;
    checkInvariants(layoutSequenceDiagram(broken, FakeMeasurer()));
}

TEST(randomDiagrams) {
    const char *statements[] = {
        "A->>B: hello", "B-->>+C: a somewhat longer message text", "C-->>-B: r", "D->>D: self", "Note over A,C: n",
        "Note left of A: left", "Note right of D: right", "activate A", "deactivate A", "loop l", "alt a", "else e",
        "rect blue", "end", "end", "autonumber", "A()->>()B: central", "participant E as Extra long label of E",
        "actor F", "F->>A: from F", "create participant N", "A->>N: make", "destroy B", "A-xB: kill",
        "D->>+D: self activate", "D->>-D: self deactivate"
    };
    std::mt19937 random(3);
    for (int i = 0; i < 300; ++i) {
        std::string text;
        const auto length = 1 + random() % 25;
        for (unsigned j = 0; j < length; ++j) text += std::string(statements[random() % std::size(statements)]) + "\n";
        const int before = Testing::failures();
        checkInvariants(layoutOf(text));
        if (Testing::failures() != before) {
            std::cerr << "diagram:\n" << text;
            break;
        }
    }
}

int main() { return Testing::runAll(); }
