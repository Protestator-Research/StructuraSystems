// Hostile input: no crash, sane problem positions, bounded depth, roughly linear time.
#include "Helpers.h"

#include <chrono>
#include <iterator>
#include <random>

using namespace Testing;

namespace {
    void checkSane(const std::string &text) {
        const auto result = parseSequenceDiagram(text);
        detectDiagramType(text);
        const auto count = static_cast<int>(result.Diagram.Participants.size());
        for (const Problem &p : result.Problems) {
            if (p.Line < 1 || p.Column < 0 || p.Length < 0) {
                CHECK(false);
            }
            if (p.Message.find("cannot be read") != std::string::npos) {
                Testing::fail(__FILE__, __LINE__, p.Message + " for: " + text);
            }
        }
        int depth = 0;
        for (const Event &event : result.Diagram.Events) {
            if (event.Kind == EventKind::Message) {
                CHECK(event.Message.From >= 0 && event.Message.From < count);
                CHECK(event.Message.To >= 0 && event.Message.To < count);
            }
            depth += event.Kind == EventKind::BlockStart ? 1 : event.Kind == EventKind::BlockEnd ? -1 : 0;
            CHECK(depth >= 0 && depth <= MaximumBlockDepth);
        }
        CHECK_EQ(depth, 0);
    }

    double secondsFor(const std::string &text) {
        const auto start = std::chrono::steady_clock::now();
        parseSequenceDiagram(text);
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    }

    std::string repeated(const std::string &part, int count) {
        std::string text;
        text.reserve(part.size() * static_cast<std::size_t>(count));
        for (int i = 0; i < count; ++i) text += part;
        return text;
    }
}

TEST(randomBytes) {
    std::mt19937 random(1);
    for (int i = 0; i < 300; ++i) {
        std::string text = i % 2 ? "sequenceDiagram\n" : "";
        const auto length = random() % 120;
        for (unsigned j = 0; j < length; ++j) text += static_cast<char>(random() % 256);
        checkSane(text);
    }
}

TEST(randomFragments) {
    const char *parts[] = {
        "sequenceDiagram", "participant", "actor", "create", "destroy", "as", "loop", "alt", "else", "par", "and",
        "rect", "box", "end", "note", "over", "left of", "right of", "activate", "deactivate", "autonumber", "off",
        "title", "accTitle:", "accDescr", "{", "}", "links", "link", "@{", "->>", "-->>", "-x", "-|\\", "/|-", "()",
        "+", "-", ":", ",", ";", "#", "#lt;", "%%", "%%{", "}%%", "---", "\n", "\n", "\n", " ", " ", " ", "A", "B",
        "wrap:", "<br/>", "\"", "10", "1.5", ".", "<", ">", "|", "/", "\\", "\xC3\xA4", "\t", "\r"
    };
    std::mt19937 random(2);
    for (int i = 0; i < 1500; ++i) {
        std::string text = i % 3 ? "sequenceDiagram\n" : "";
        const auto length = random() % 40;
        for (unsigned j = 0; j < length; ++j) text += parts[random() % std::size(parts)];
        checkSane(text);
    }
}

TEST(deepUnclosedLoops) {
    checkSane("sequenceDiagram\n" + repeated("loop\n", 100000));
}

TEST(deepMixedBlocks) {
    checkSane("sequenceDiagram\n" + repeated("loop\nalt\nrect red\n", 20000) + repeated("end\n", 60000));
}

TEST(manyBoxes) {
    checkSane("sequenceDiagram\n" + repeated("box\n", 50000));
}

TEST(longLines) {
    checkSane("sequenceDiagram\n" + std::string(20000, 'a') + "->>B: x\n");
    checkSane("sequenceDiagram\nA->>B: " + std::string(100000, 'x') + "\n");
    checkSane("sequenceDiagram\nA" + std::string(20000, '-') + "\n");
    checkSane("sequenceDiagram\n" + repeated("end ", 20000) + "\n");
    checkSane("sequenceDiagram\n" + repeated("%%{", 30000) + "\n");
    checkSane("sequenceDiagram\nparticipant " + std::string(20000, ' ') + "x\n");
}

TEST(manyUnclosedDirectiveLines) {
    const std::string text = "sequenceDiagram\n" + repeated("%%{\n", 100000);
    CHECK(secondsFor(text) < 10);
    const auto result = parseSequenceDiagram(text);
    CHECK_EQ(result.Problems.size(), 1u);
    CHECK_EQ(result.Problems[0].Line, 2);
}

TEST(manyProblemsAreCapped) {
    const auto result = parseSequenceDiagram("sequenceDiagram\n" + repeated("?\n", 5000));
    CHECK(result.Problems.size() <= 1001);
}

TEST(roughlyLinearTime) {
    const std::string lines = "participant P\nA->>+B: hello world\nB-->>-A: ok\nnote over A,B: n\nloop x\nend\n";
    secondsFor("sequenceDiagram\n" + lines);  // fills the caches of ANTLR
    const double small = secondsFor("sequenceDiagram\n" + repeated(lines, 250));
    const double large = secondsFor("sequenceDiagram\n" + repeated(lines, 2000));
    std::cout << "1500 lines: " << small << " s, 12000 lines: " << large << " s" << std::endl;
    CHECK(large < 8 * small * 3 + 0.5);
    CHECK(large < 30);
    // Quadratic handling of one long token would take far longer than this.
    CHECK(secondsFor("sequenceDiagram\n" + std::string(50000, 'a') + "->>B: x\n") < 20);
}

// An argument selects one case; CTest runs every case as its own entry (see CMakeLists.txt).
int main(int argc, char **argv) { return Testing::runAll(argc > 1 ? argv[1] : nullptr); }
