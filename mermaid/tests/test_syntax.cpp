// Every syntax element of a sequence diagram.
#include "Helpers.h"
#include "mermaid/Color.h"

using namespace Testing;

TEST(participantsAndAliases) {
    const auto result = diagram("participant A\nactor B as Bob Smith\nparticipant John Smith\nPARTICIPANT c AS wrap: C<br/>D\n");
    CHECK_CLEAN(result);
    const auto &p = result.Diagram.Participants;
    CHECK_EQ(p.size(), 4u);
    CHECK_EQ(p[0].Id, "A");
    CHECK_EQ(p[0].Label, "A");
    CHECK(p[0].Type == ParticipantType::Participant);
    CHECK_EQ(p[1].Id, "B");
    CHECK_EQ(p[1].Label, "Bob Smith");
    CHECK(p[1].Type == ParticipantType::Actor);
    CHECK_EQ(p[2].Id, "John Smith");
    CHECK_EQ(p[3].Label, "C\nD");
    CHECK(p[3].Wrap);
}

TEST(participantTypesFromConfig) {
    const auto result = diagram(
            "participant a@{ \"type\": \"boundary\" }\nparticipant b@{ \"type\": \"control\" }\n"
            "participant c@{ \"type\": \"entity\" }\nparticipant d@{ \"type\": \"database\" } as The data\n"
            "participant e @{ \"type\" : \"collections\" }\nactor f@{ \"type\": \"queue\", \"alias\": \"Jobs\" }\n"
            "participant g@{\n  \"type\": \"actor\"\n}\n");
    CHECK_CLEAN(result);
    const auto &p = result.Diagram.Participants;
    CHECK_EQ(p.size(), 7u);
    CHECK(p[0].Type == ParticipantType::Boundary);
    CHECK(p[1].Type == ParticipantType::Control);
    CHECK(p[2].Type == ParticipantType::Entity);
    CHECK(p[3].Type == ParticipantType::Database);
    CHECK_EQ(p[3].Label, "The data");
    CHECK(p[4].Type == ParticipantType::Collections);
    CHECK_EQ(p[4].Id, "e");
    CHECK(p[5].Type == ParticipantType::Queue);
    CHECK_EQ(p[5].Label, "Jobs");
    CHECK(p[6].Type == ParticipantType::Actor);
}

TEST(allArrows) {
    struct Arrow {
        const char *Text;
        LineStyle Style;
        ArrowHead Target;
        ArrowHead Source;
    };
    using L = LineStyle;
    using H = ArrowHead;
    const Arrow arrows[] = {
        {"->", L::Solid, H::None, H::None}, {"-->", L::Dotted, H::None, H::None},
        {"->>", L::Solid, H::Filled, H::None}, {"-->>", L::Dotted, H::Filled, H::None},
        {"<<->>", L::Solid, H::Filled, H::Filled}, {"<<-->>", L::Dotted, H::Filled, H::Filled},
        {"-x", L::Solid, H::Cross, H::None}, {"-X", L::Solid, H::Cross, H::None},
        {"--x", L::Dotted, H::Cross, H::None}, {"-)", L::Solid, H::Async, H::None},
        {"--)", L::Dotted, H::Async, H::None},
        {"-|\\", L::Solid, H::HalfTop, H::None}, {"-|/", L::Solid, H::HalfBottom, H::None},
        {"-\\\\", L::Solid, H::StickTop, H::None}, {"-//", L::Solid, H::StickBottom, H::None},
        {"/|-", L::Solid, H::None, H::HalfTop}, {"\\|-", L::Solid, H::None, H::HalfBottom},
        {"//-", L::Solid, H::None, H::StickTop}, {"\\\\-", L::Solid, H::None, H::StickBottom},
        {"--|\\", L::Dotted, H::HalfTop, H::None}, {"--|/", L::Dotted, H::HalfBottom, H::None},
        {"--\\\\", L::Dotted, H::StickTop, H::None}, {"--//", L::Dotted, H::StickBottom, H::None},
        {"/|--", L::Dotted, H::None, H::HalfTop}, {"\\|--", L::Dotted, H::None, H::HalfBottom},
        {"//--", L::Dotted, H::None, H::StickTop}, {"\\\\--", L::Dotted, H::None, H::StickBottom}
    };
    for (const Arrow &arrow : arrows) {
        for (const std::string &space : {std::string(), std::string(" ")}) {
            const auto result = diagram("Alice" + space + arrow.Text + space + "Bob: Hi\n");
            CHECK_CLEAN(result);
            const auto messages = messagesOf(result);
            CHECK_EQ(messages.size(), 1u);
            if (messages.size() != 1) {
                std::cerr << "  arrow " << arrow.Text << std::endl;
                continue;
            }
            CHECK_EQ(route(result, messages[0]), "Alice>Bob");
            CHECK(messages[0].Style == arrow.Style);
            CHECK(messages[0].HeadAtTarget == arrow.Target);
            CHECK(messages[0].HeadAtSource == arrow.Source);
            CHECK_EQ(messages[0].Text, "Hi");
        }
    }
}

TEST(centralConnections) {
    const auto result = diagram("A->>()B: target\nA()->>B: source\nA()->>()B: both\n");
    CHECK_CLEAN(result);
    const auto m = messagesOf(result);
    CHECK_EQ(m.size(), 3u);
    CHECK(!m[0].CentralAtSource && m[0].CentralAtTarget);
    CHECK(m[1].CentralAtSource && !m[1].CentralAtTarget);
    CHECK(m[2].CentralAtSource && m[2].CentralAtTarget);
    CHECK_EQ(result.Diagram.Participants.size(), 2u);
}

TEST(namesThatLookLikeKeywords) {
    for (const std::string name : {"Endpoint", "Alice", "box1", "notebook", "order", "A-B", "John Smith", "android",
                                   "optional", "looping", "parent", "elsewhere", "offline", "titles", "links",
                                   "activated", "A-B-C", "foo(bar)", "x%y", "Bob2", "1st", "right", "autonumbering"}) {
        const auto result = diagram(name + "->>Zed: hi\nZed-->>" + name + ": ho\n");
        CHECK_CLEAN(result);
        CHECK_EQ(result.Diagram.Participants.size(), 2u);
        CHECK_EQ(result.Diagram.Participants.front().Id, name);
    }
}

TEST(titleAsName) {
    // As in the reference grammar, `title: x` is a title even right after an arrow; before an arrow it is a name.
    const auto result = diagram("title->>Zed: hi\n");
    CHECK_CLEAN(result);
    CHECK_EQ(result.Diagram.Participants.front().Id, "title");
}

TEST(namesEndAtDoubleDashAndHalfArrowStarts) {
    // As in the reference grammar `--`, `-\` and `-/` end a participant id.
    CHECK(diagram("A--B->>C: x\n").hasErrors());
    CHECK(diagram("A-/B->>C: x\n").hasErrors());
}

TEST(namesNextToArrows) {
    const auto result = diagram("A-B-xC: one\nA-xB: two\nA-B--xC-D: three\nX-->>-xA: nope\n");
    const auto m = messagesOf(result);
    CHECK_EQ(route(result, m[0]), "A-B>C");
    CHECK(m[0].HeadAtTarget == ArrowHead::Cross);
    CHECK_EQ(route(result, m[1]), "A>B");
    CHECK_EQ(route(result, m[2]), "A-B>C-D");
    // `-` after an arrow deactivates, so the receiver is `xA` (and X was never active).
    CHECK_EQ(route(result, m[3]), "X>xA");
    CHECK_EQ(result.Problems.size(), 1u);
}

TEST(messageTextMayContainKeywordsAndArrows) {
    const auto result = diagram("A->>B: loop alt end ->> note over C: x %% y\nB->>A:\n");
    CHECK_CLEAN(result);
    const auto m = messagesOf(result);
    CHECK_EQ(m[0].Text, "loop alt end ->> note over C: x %% y");
    CHECK_EQ(m[1].Text, "");
    CHECK_EQ(result.Diagram.Participants.size(), 2u);
}

TEST(lineBreaksEntitiesAndWrap) {
    const auto result = diagram("A->>B: a<br>b<BR/>c<br />d\nA->>B: #lt;x#gt; #35; #9829; #quot;\n"
                                "A->>B: #unknown; #lt;br#gt;\nA->>B: wrap: w\nA->>B:nowrap: n\nA->>B::wrap: v\n");
    CHECK_CLEAN(result);
    const auto m = messagesOf(result);
    CHECK_EQ(m[0].Text, "a\nb\nc\nd");
    CHECK_EQ(m[1].Text, "<x> # \xE2\x99\xA5 \"");
    CHECK_EQ(m[2].Text, "#unknown; <br>");
    CHECK(m[3].Wrap);
    CHECK_EQ(m[3].Text, "w");
    CHECK(!m[4].Wrap);
    CHECK_EQ(m[4].Text, "n");
    CHECK(m[5].Wrap);
}

TEST(separatorsCommentsAndCase) {
    const auto result = diagram("A->>B: one; B->>A: two ; # a comment -> x\n  # another\nPARTICIPANT C # c\n"
                                "NOTE OVER A: n\nLoOp x\nEnD\n");
    CHECK(result.Problems.empty() || result.Diagram.Participants.size() >= 2);
    CHECK_EQ(messagesOf(result).size(), 2u);
    CHECK_EQ(messagesOf(result)[1].Text, "two");
    CHECK_EQ(eventsOf(result, EventKind::Note).size(), 1u);
    CHECK_EQ(eventsOf(result, EventKind::BlockStart).size(), 1u);
    CHECK_EQ(eventsOf(result, EventKind::BlockEnd).size(), 1u);
}

TEST(commentAfterParticipantId) {
    const auto result = diagram("participant A # note: important\nactivate A # why, though\n");
    CHECK_CLEAN(result);
    CHECK_EQ(result.Diagram.Participants.size(), 1u);
    CHECK_EQ(result.Diagram.Participants[0].Id, "A");
}

TEST(activations) {
    const auto result = diagram("A->>+B: a\nactivate B\nB-->>-A: b\ndeactivate B\n");
    CHECK_CLEAN(result);
    const auto &events = result.Diagram.Events;
    CHECK_EQ(events.size(), 6u);
    CHECK(events[1].Kind == EventKind::Activate && events[1].Participant == 1);
    CHECK(events[2].Kind == EventKind::Activate);
    CHECK(events[4].Kind == EventKind::Deactivate && events[4].Participant == 1);
    CHECK(events[5].Kind == EventKind::Deactivate);
}

TEST(notes) {
    const auto result = diagram("Note left of A: l\nnote right of B: r\nNote over A: o\nNote over A,B: two<br/>lines\n");
    CHECK_CLEAN(result);
    const auto notes = eventsOf(result, EventKind::Note);
    CHECK_EQ(notes.size(), 4u);
    CHECK(notes[0].Note.Position == NotePosition::LeftOf);
    CHECK(notes[1].Note.Position == NotePosition::RightOf);
    CHECK_EQ(notes[1].Note.First, 1);
    CHECK_EQ(notes[2].Note.Second, -1);
    CHECK_EQ(notes[3].Note.Second, 1);
    CHECK_EQ(notes[3].Note.Text, "two\nlines");
}

TEST(autonumber) {
    const auto result = diagram("A->>B: 0\nautonumber\nA->>B: 2\nautonumber off\nA->>B: x\nautonumber 10 5\n"
                                "A->>B: a\nA->>B: b\nautonumber 1.5 0.25\nA->>B: c\nA->>B: d\nautonumber 7\nA->>B: e\n");
    CHECK_CLEAN(result);
    const auto m = messagesOf(result);
    const std::vector<std::string> expected = {"", "2", "", "10", "15", "1.5", "1.75", "7"};
    CHECK_EQ(m.size(), expected.size());
    for (std::size_t i = 0; i < std::min(m.size(), expected.size()); ++i) {
        CHECK_EQ(m[i].Number, expected[i]);
    }
}

TEST(blocks) {
    const auto result = diagram(
            "loop l\nopt o\nbreak b\nalt a\nA->>B: x\nelse e\nelse\nend\npar p\nand q\nend\npar_over r\nand s\nend\n"
            "critical c\noption d\nend\nend\nend\nend\n");
    CHECK_CLEAN(result);
    const auto starts = eventsOf(result, EventKind::BlockStart);
    const BlockKind kinds[] = {BlockKind::Loop, BlockKind::Opt, BlockKind::Break, BlockKind::Alt, BlockKind::Par,
                               BlockKind::ParOver, BlockKind::Critical};
    CHECK_EQ(starts.size(), 7u);
    for (std::size_t i = 0; i < starts.size() && i < 7; ++i) {
        CHECK(starts[i].Block == kinds[i]);
    }
    CHECK_EQ(starts[0].Label, "l");
    CHECK_EQ(eventsOf(result, EventKind::BlockSection).size(), 5u);
    CHECK_EQ(eventsOf(result, EventKind::BlockEnd).size(), 7u);
}

TEST(rectAndBoxColors) {
    const auto result = diagram(
            "box rgb(1, 2, 3) First\nparticipant A\nend\nbox Aqua\nparticipant B\nend\nbox Just a label\n"
            "participant C\nend\nbox transparent Aqua\nparticipant D\nend\nbox #123456 Hex\nparticipant E\nend\n"
            "box\nparticipant F\nend\nrect rgba(0,0,255,0.5)\nend\nrect #ff0000\nend\n");
    CHECK_CLEAN(result);
    const auto &boxes = result.Diagram.Boxes;
    CHECK_EQ(boxes.size(), 6u);
    CHECK_EQ(boxes[0].Color, "rgb(1, 2, 3)");
    CHECK_EQ(boxes[0].Label, "First");
    CHECK_EQ(boxes[1].Color, "Aqua");
    CHECK_EQ(boxes[1].Label, "");
    CHECK_EQ(boxes[2].Color, "");
    CHECK_EQ(boxes[2].Label, "Just a label");
    CHECK_EQ(boxes[3].Color, "transparent");
    CHECK_EQ(boxes[3].Label, "Aqua");
    CHECK_EQ(boxes[4].Color, "#123456");
    CHECK_EQ(boxes[4].Label, "Hex");
    for (int i = 0; i < 6; ++i) CHECK_EQ(result.Diagram.Participants[i].Box, i);
    const auto rects = eventsOf(result, EventKind::BlockStart);
    CHECK_EQ(rects[0].Color, "rgba(0,0,255,0.5)");
    CHECK_EQ(rects[1].Color, "#ff0000");
}

TEST(cssColors) {
    const auto color = [](const char *text) {
        const auto c = parseCssColor(text);
        return c ? std::to_string(c->Red) + "," + std::to_string(c->Green) + "," + std::to_string(c->Blue) + ","
                   + std::to_string(c->Alpha) : std::string("-");
    };
    CHECK_EQ(color("red"), "255,0,0,255");
    CHECK_EQ(color(" RebeccaPurple "), "102,51,153,255");
    CHECK_EQ(color("yellowgreen"), "154,205,50,255");
    CHECK_EQ(color("aliceblue"), "240,248,255,255");
    CHECK_EQ(color("#abc"), "170,187,204,255");
    CHECK_EQ(color("#abcd"), "170,187,204,221");
    CHECK_EQ(color("#01020304"), "1,2,3,4");
    CHECK_EQ(color("rgb(10, 20, 30)"), "10,20,30,255");
    CHECK_EQ(color("rgb(100% 0% 0% / 50%)"), "255,0,0,128");
    CHECK_EQ(color("rgba(300,0,0,2)"), "255,0,0,255");
    for (const char *bad : {"", "nocolor", "#12", "#ggg", "rgb(1,2)", "rgb(a,b,c)", "rgb(1,2,3,4,5)", "url(x)",
                            "rgb(1,2,3", "hsl(1,2%,3%)"}) {
        CHECK_EQ(color(bad), "-");
    }
}

TEST(titlesAndAccessibility) {
    auto result = diagram("title My #lt;Title#gt;\naccTitle: Short\naccDescr: One line\n");
    CHECK_CLEAN(result);
    CHECK_EQ(result.Diagram.Title, "My <Title>");
    CHECK_EQ(result.Diagram.AccTitle, "Short");
    CHECK_EQ(result.Diagram.AccDescription, "One line");
    result = diagram("title: Old form\naccDescr {\n   first\n   second ; # not a comment\n}\nA->>B: x\n");
    CHECK_CLEAN(result);
    CHECK_EQ(result.Diagram.Title, "Old form");
    CHECK_EQ(result.Diagram.AccDescription, "first\nsecond ; # not a comment");
    CHECK_EQ(messagesOf(result).size(), 1u);
}

TEST(createAndDestroy) {
    const auto result = diagram("participant A\ncreate participant B as Bee\nA->>B: make\ncreate actor C\nB->>C: again\n"
                                "destroy C\nA-xC: stop\ndestroy B\nB->>A: bye\n");
    CHECK_CLEAN(result);
    const auto &p = result.Diagram.Participants;
    CHECK(p[1].Created && p[1].Destroyed);
    CHECK_EQ(p[1].Label, "Bee");
    CHECK(p[2].Created && p[2].Destroyed && p[2].Type == ParticipantType::Actor);
    const auto m = messagesOf(result);
    CHECK(m[0].Creates && m[1].Creates && !m[2].Creates);
    CHECK_EQ(m[2].Destroys.size(), 1u);
    CHECK_EQ(m[3].Destroys.size(), 1u);
}

TEST(menus) {
    const auto result = diagram("participant A\nlink A: Dashboard @ https://example.org/a\n"
                                "links A: {\"Wiki\": \"https://w\", \"Repo\": \"https://r\"}\n"
                                "properties A: {\"class\": \"internal\"}\ndetails A: element-1\n");
    CHECK_CLEAN(result);
    const Participant &a = result.Diagram.Participants[0];
    CHECK_EQ(a.Links.size(), 3u);
    CHECK_EQ(a.Links[0].Label, "Dashboard");
    CHECK_EQ(a.Links[0].Url, "https://example.org/a");
    CHECK_EQ(a.Properties.at("class"), "internal");
    CHECK_EQ(a.Details, "element-1");
}

TEST(diagramType) {
    CHECK_EQ(detectDiagramType("sequenceDiagram\n A->>B: x"), "sequenceDiagram");
    CHECK_EQ(detectDiagramType("\xEF\xBB\xBF\n  SequenceDiagram"), "sequenceDiagram");
    CHECK_EQ(detectDiagramType("---\ntitle: flowchart\n---\n%% graph\n%%{init: {\n}}%%\n sequenceDiagram"),
             "sequenceDiagram");
    CHECK_EQ(detectDiagramType("flowchart TD\n A-->B"), "flowchart");
    CHECK_EQ(detectDiagramType("stateDiagram-v2"), "stateDiagram-v2");
    CHECK_EQ(detectDiagramType("sequenceDiagrams"), "sequenceDiagrams");
    CHECK_EQ(detectDiagramType(""), "");
    CHECK_EQ(detectDiagramType("%%{ never closed"), "");
    CHECK_EQ(detectDiagramType("---\nnever closed"), "");
}

int main() { return Testing::runAll(); }
