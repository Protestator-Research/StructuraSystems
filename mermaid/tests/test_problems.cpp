// Errors and warnings, their places and the partial model.
#include "Helpers.h"

using namespace Testing;

namespace {
    bool has(const ParseResult &result, Severity level, int line, int column, const std::string &part) {
        for (const Problem &p : result.Problems) {
            if (p.Level == level && p.Line == line && p.Column == column && p.Message.find(part) != std::string::npos) {
                return true;
            }
        }
        std::cerr << "problems are:\n" << describe(result);
        return false;
    }
}

TEST(missingHeader) {
    auto result = parseSequenceDiagram("A->>B: x\n");
    CHECK(has(result, Severity::Error, 1, 0, "sequenceDiagram"));
    CHECK_EQ(messagesOf(result).size(), 1u);
    result = parseSequenceDiagram("");
    CHECK_EQ(result.Problems.size(), 1u);
    CHECK(result.hasErrors());
    CHECK(has(diagram("sequenceDiagram\n"), Severity::Error, 2, 0, "only allowed once"));
}

TEST(missingHeaderWhenTheFirstStatementDoesNotParse) {
    const auto onlyHeader = [](const std::string &text, int line, int column, int length) {
        const auto result = parseSequenceDiagram(text);
        CHECK_EQ(result.Problems.size(), 1u);
        CHECK(has(result, Severity::Error, line, column, "starts with 'sequenceDiagram'"));
        CHECK_EQ(result.Problems[0].Length, length);
        CHECK(result.Diagram.Participants.empty());
        CHECK(result.Diagram.Events.empty());
        CHECK(result.OtherType);
    };
    CHECK(!parseSequenceDiagram("sequenceDiagram\nA->>B: x\n").OtherType);
    CHECK(!parseSequenceDiagram("A->>B: x\n").OtherType);
    CHECK(!parseSequenceDiagram("graph->>B\n").OtherType);
    onlyHeader("flowchart LR\nA-->B", 1, 0, 9);
    onlyHeader("graph TD;\n  A-->B;\n  B-->C\n  subgraph x\n  end\n  end\n", 1, 0, 5);
    onlyHeader("---\ntitle: t\n---\n%% c\n  classDiagram\n  class A {\n    +x()\n  }\n", 5, 2, 12);
    onlyHeader("stateDiagram-v2\n[*] --> S", 1, 0, 15);
    for (const char *type : {"erDiagram", "gantt", "journey", "gitGraph", "mindmap", "timeline", "quadrantChart",
                             "requirementDiagram", "C4Context", "sankey-beta", "xychart-beta", "block-beta"}) {
        onlyHeader(std::string(type) + "\n  something (else)\n  end\n", 1, 0, static_cast<int>(std::string(type).size()));
    }
    onlyHeader("pie title Pets\n\"Dogs\" : 3\n", 1, 0, 3);
}

TEST(forgottenHeaderKeepsThePartialModel) {
    // A first statement that parses.
    auto result = parseSequenceDiagram("  Alice->>Bob: hi\nBob-->>Alice: ho\n");
    CHECK_EQ(result.Problems.size(), 1u);
    CHECK(has(result, Severity::Error, 1, 2, "starts with 'sequenceDiagram'"));
    CHECK_EQ(result.Problems[0].Length, 5);
    CHECK_EQ(messagesOf(result).size(), 2u);
    // A first statement that does not parse: the header comes first, the rest is still read and checked.
    result = parseSequenceDiagram("Alice->>Bob\nBob-->>Alice: ho\ndeactivate Bob\n");
    CHECK_EQ(result.Problems.size(), 3u);
    CHECK_EQ(result.Problems[0].Line, 1);
    CHECK_EQ(result.Problems[0].Column, 0);
    CHECK(result.Problems[0].Message.find("sequenceDiagram") != std::string::npos);
    CHECK_EQ(messagesOf(result).size(), 1u);
    // A misspelled header.
    result = parseSequenceDiagram("sequenceDiagramm\nA->>B: x\n");
    CHECK(result.Problems[0].Message.find("sequenceDiagram") != std::string::npos);
    CHECK_EQ(result.Problems[0].Line, 1);
    CHECK_EQ(messagesOf(result).size(), 1u);
    // A broken first message of a participant called like a diagram type is no other diagram.
    result = parseSequenceDiagram("graph ->> x\nx->>graph: y\n");
    CHECK_EQ(messagesOf(result).size(), 1u);
    CHECK_EQ(result.Problems.size(), 2u);
    // Participants may be called like other diagram types.
    result = parseSequenceDiagram("pie ->> graph: x\ngraph-->>pie: y\n");
    CHECK_EQ(result.Problems.size(), 1u);
    CHECK_EQ(messagesOf(result).size(), 2u);
}

TEST(syntaxErrorsKeepTheRest) {
    const auto result = diagram("A->>B: one\nA->>B\n  ???\nA->>B: two\nparticipant\nB->>: x\n");
    CHECK(has(result, Severity::Error, 3, 5, "': text'"));
    CHECK(has(result, Severity::Error, 4, 5, "statement"));
    CHECK(has(result, Severity::Error, 6, 11, "not complete"));
    CHECK_EQ(result.Problems.size() >= 4u, true);
    CHECK_EQ(messagesOf(result).size(), 2u);
}

TEST(columnsCountCodePoints) {
    // Two, three and four byte characters before the fault.
    const auto result = diagram("\xC3\xA4\xE2\x82\xAC\xF0\x9F\x98\x80->>B: x; deactivate B\n");
    CHECK_EQ(result.Problems.size(), 1u);
    CHECK(has(result, Severity::Error, 2, 23, "not active"));
    CHECK_EQ(result.Problems[0].Length, 1);
}

TEST(deactivateInactive) {
    auto result = diagram("participant Alice\n  deactivate Alice\n");
    CHECK(has(result, Severity::Error, 3, 13, "not active"));
    CHECK_EQ(result.Problems[0].Length, 5);
    CHECK(eventsOf(result, EventKind::Deactivate).empty());
    result = diagram("A->>-B: x\n");
    CHECK(has(result, Severity::Error, 2, 4, "not active"));
    CHECK_EQ(messagesOf(result).size(), 1u);
}

TEST(createNeedsItsMessage) {
    auto result = diagram("create participant B\nA->>C: other\n");
    CHECK(has(result, Severity::Error, 2, 19, "needs a following message"));
    CHECK(!result.Diagram.Participants[0].Created);
    result = diagram("create participant B\n");
    CHECK(has(result, Severity::Error, 2, 19, "needs a following message"));
    result = diagram("create participant B\nB->>A: from it\n");
    CHECK(has(result, Severity::Error, 2, 19, "needs a following message"));
    result = diagram("participant B\ncreate participant B\n");
    CHECK(has(result, Severity::Error, 3, 19, "exists already"));
}

TEST(destroyRules) {
    auto result = diagram("destroy B\nA->>C: other\n");
    CHECK(has(result, Severity::Error, 2, 8, "needs a following message"));
    CHECK(!result.Diagram.Participants[0].Destroyed);
    result = diagram("destroy B\nA->>B: x\nA->>B: after\n");
    CHECK(has(result, Severity::Warning, 4, 4, "after it was destroyed"));
    CHECK(!result.hasErrors());
    result = diagram("destroy B\nA->>B: x\ndestroy B\n");
    CHECK(has(result, Severity::Error, 4, 8, "already destroyed"));
}

TEST(blockStructure) {
    auto result = diagram("end\n");
    CHECK(has(result, Severity::Error, 2, 0, "without an open block"));
    result = diagram("A->>B: x\n  loop forever\n    alt a\n");
    CHECK(has(result, Severity::Error, 3, 2, "'loop' has no matching 'end'"));
    CHECK(has(result, Severity::Error, 4, 4, "'alt' has no matching 'end'"));
    CHECK_EQ(eventsOf(result, EventKind::BlockEnd).size(), 2u);
    result = diagram("else x\nloop\nand\nend\nopt\noption\nend\n");
    CHECK(has(result, Severity::Error, 2, 0, "'else'"));
    CHECK(has(result, Severity::Error, 4, 0, "'and'"));
    CHECK(has(result, Severity::Error, 7, 0, "'option'"));
    CHECK(eventsOf(result, EventKind::BlockSection).empty());
}

TEST(boxRules) {
    auto result = diagram("box One\nparticipant A\nA->>B: x\nbox Two\nend\nend\nbox\nparticipant A\nend\n");
    CHECK(has(result, Severity::Error, 4, 0, "Only participants"));
    CHECK(has(result, Severity::Error, 5, 0, "nested"));
    CHECK(has(result, Severity::Error, 9, 12, "one box"));
    CHECK_EQ(result.Diagram.Participants[0].Box, 0);
    result = diagram("box Open\nparticipant A\n");
    CHECK(has(result, Severity::Error, 2, 0, "'box' has no matching 'end'"));
}

TEST(warnings) {
    auto result = diagram("rect nothing\nend\nparticipant A@{ \"type\": \"robot\" }\nlinks A: nonsense\nlink A: no url\n");
    CHECK(has(result, Severity::Warning, 2, 0, "color"));
    CHECK(has(result, Severity::Warning, 4, 13, "robot"));
    CHECK(has(result, Severity::Warning, 5, 7, "JSON"));
    CHECK(has(result, Severity::Warning, 6, 6, "label @ url"));
    CHECK(!result.hasErrors());
}

TEST(unclosedSpecialForms) {
    CHECK(diagram("accDescr {\nnever closed\n").hasErrors());
    CHECK(diagram("participant A@{ \"type\": \n").hasErrors());
    CHECK(diagram("participant A@{ }} x\n").hasErrors());
    CHECK(diagram("participant A<B>\n").hasErrors());
}

TEST(nestingLimit) {
    std::string text;
    for (int i = 0; i < 100; ++i) text += "loop\n";
    text += "A->>B: deep\n";
    for (int i = 0; i < 100; ++i) text += "end\n";
    const auto result = diagram(text);
    CHECK_EQ(result.Problems.size(), 1u);
    CHECK(has(result, Severity::Error, 2 + MaximumBlockDepth, 0, "too deeply"));
    CHECK_EQ(eventsOf(result, EventKind::BlockStart).size(), static_cast<std::size_t>(MaximumBlockDepth));
    CHECK_EQ(eventsOf(result, EventKind::BlockEnd).size(), static_cast<std::size_t>(MaximumBlockDepth));
    CHECK_EQ(messagesOf(result).size(), 1u);
}

TEST(problemsAreOrdered) {
    const auto result = diagram("loop\nend\nloop\ndeactivate X\n");
    CHECK_EQ(result.Problems.size(), 2u);
    CHECK_EQ(result.Problems[0].Line, 4);
    CHECK_EQ(result.Problems[1].Line, 5);
}

int main() { return Testing::runAll(); }
