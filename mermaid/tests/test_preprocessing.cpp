// Front matter, directives, comments, line ends and encodings keep the original positions.
#include "Helpers.h"

using namespace Testing;

namespace {
    /** The text has exactly one fault, `deactivate X`: it must be found at the given place. */
    void checkPosition(const std::string &text, int line, int column) {
        const auto result = parseSequenceDiagram(text);
        CHECK_EQ(result.Problems.size(), 1u);
        if (result.Problems.size() == 1) {
            CHECK_EQ(result.Problems[0].Line, line);
            CHECK_EQ(result.Problems[0].Column, column);
        } else {
            std::cerr << describe(result);
        }
    }
}

TEST(frontMatter) {
    const std::string text = "---\ntitle: \"From YAML\"\nconfig:\n  theme: x\n---\nsequenceDiagram\ndeactivate X\n";
    checkPosition(text, 7, 11);
    CHECK_EQ(parseSequenceDiagram(text).Diagram.Title, "From YAML");
    CHECK_EQ(parseSequenceDiagram("---\ntitle: a\n---\nsequenceDiagram\ntitle b\n").Diagram.Title, "b");
    CHECK(parseSequenceDiagram("---\ntitle: a\nsequenceDiagram\n").hasErrors());
}

TEST(directives) {
    checkPosition("%%{init: {'theme': 'dark'}}%%\nsequenceDiagram\ndeactivate X\n", 3, 11);
    checkPosition("sequenceDiagram\n%%{init: {\n  \"a\": 1\n}}%%\n  deactivate X\n", 5, 13);
    checkPosition("sequenceDiagram\n%%{ x }%% deactivate X\n", 2, 21);
    CHECK(parseSequenceDiagram("sequenceDiagram\n%%{init: {\nA->>B: x\n").hasErrors());
    const auto wrapped = parseSequenceDiagram("%%{wrap}%%\nsequenceDiagram\nA->>B: x\nA->>B:nowrap: y\n");
    CHECK(messagesOf(wrapped)[0].Wrap);
    CHECK(!messagesOf(wrapped)[1].Wrap);
}

TEST(commentLines) {
    checkPosition("%% first\nsequenceDiagram\n   %% A->>B: x ; end\n%%\n  deactivate X %% trailing\n", 5, 13);
}

TEST(lineEnds) {
    checkPosition("sequenceDiagram\r\nparticipant A\r\n\r\ndeactivate X\r\n", 4, 11);
    checkPosition("sequenceDiagram\rdeactivate X\r", 2, 11);
    const auto result = parseSequenceDiagram("sequenceDiagram\r\nA->>B: text\r\nloop label\r\nend\r\n");
    CHECK_CLEAN(result);
    CHECK_EQ(messagesOf(result)[0].Text, "text");
    CHECK_EQ(eventsOf(result, EventKind::BlockStart)[0].Label, "label");
}

TEST(byteOrderMark) {
    checkPosition("\xEF\xBB\xBFsequenceDiagram; deactivate X\n", 1, 28);
}

TEST(invalidUtf8) {
    // Lone continuation byte, overlong form, surrogate and a cut sequence: each byte becomes one character.
    const auto result = parseSequenceDiagram("sequenceDiagram\nA->>B: \x80 \xC0\xAF \xED\xA0\x80 \xE2\x82\n");
    CHECK_EQ(messagesOf(result).size(), 1u);
    CHECK(!result.hasErrors());
    CHECK_EQ(result.Problems.size(), 8u);
    CHECK_EQ(result.Problems[0].Line, 2);
    CHECK_EQ(result.Problems[0].Column, 7);
    CHECK_EQ(result.Problems[1].Column, 9);
    CHECK(result.Problems[0].Level == Severity::Warning);
}

TEST(noTrailingLineBreak) {
    const auto result = parseSequenceDiagram("sequenceDiagram\nautonumber 5\nA->>B: x\nautonumber 10");
    CHECK_CLEAN(result);
    CHECK_EQ(messagesOf(result)[0].Number, "5");
}

int main() { return Testing::runAll(); }
