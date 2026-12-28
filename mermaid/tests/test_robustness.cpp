// Hostile input: no crash, sane problem positions, bounded depth, roughly linear time.
#include "Helpers.h"
#include "mermaid/GraphDiagramLayout.h"

#include <chrono>
#include <cmath>
#include <iterator>
#include <random>
#include <vector>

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

namespace {
    /** Sizes without fonts. */
    class FixedMeasurer : public TextMeasurer {
    public:
        TextSize measure(std::string_view text, TextRole) const override {
            return {static_cast<double>(text.size()) * 7, 14};
        }
    };

    /** Reads and lays out a text of any kind; the positions of the problems must make sense. */
    void checkAny(const std::string &text) {
        const AnyDiagram result = parseDiagram(text);
        for (const Problem &p : result.Problems) {
            CHECK(p.Line >= 1 && p.Column >= 0 && p.Length >= 0);
            if (p.Message.find("cannot be read") != std::string::npos) {
                Testing::fail(__FILE__, __LINE__, p.Message + " for: " + text);
            }
        }
        const FixedMeasurer measurer;
        if (const auto *classes = std::get_if<ClassDiagram>(&result.Model)) {
            const ClassLayout layout = layoutClassDiagram(*classes, measurer);
            CHECK(std::isfinite(layout.Width) && std::isfinite(layout.Height));
        } else if (const auto *states = std::get_if<StateDiagram>(&result.Model)) {
            const StateLayout layout = layoutStateDiagram(*states, measurer);
            CHECK(std::isfinite(layout.Width) && std::isfinite(layout.Height));
        } else if (const auto *flowchart = std::get_if<FlowDiagram>(&result.Model)) {
            const FlowLayout layout = layoutFlowchart(*flowchart, measurer);
            CHECK(std::isfinite(layout.Width) && std::isfinite(layout.Height));
        } else if (const auto *entities = std::get_if<ErDiagram>(&result.Model)) {
            const ErLayout layout = layoutErDiagram(*entities, measurer);
            CHECK(std::isfinite(layout.Width) && std::isfinite(layout.Height));
        }
    }

    double secondsForAny(const std::string &text) {
        const auto start = std::chrono::steady_clock::now();
        checkAny(text);
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    }

    void randomFragmentsOf(const std::string &header, const std::vector<std::string> &parts, unsigned seed) {
        std::mt19937 random(seed);
        for (int i = 0; i < 1500; ++i) {
            std::string text = header;
            const auto length = random() % 60;
            for (unsigned j = 0; j < length; ++j) text += parts[random() % parts.size()];
            checkAny(text);
        }
    }
}

TEST(classRandomFragments) {
    randomFragmentsOf("classDiagram\n",
                      {"class ", "A", "B", " ", "\n", "{", "}", "<|--", "*..o", "()--", " : ", "+f() ", "~T~", "~", "\"1\"",
                       "[", "]", "namespace ", "<<i>>", "note ", "for ", "style ", "classDef ", ":::", "`", "direction LR",
                       "click ", "href ", "%%", "\xF0\x9F\x98\x80", "\r", "accDescr {", "---", "."}, 3);
}

TEST(stateRandomFragments) {
    randomFragmentsOf("stateDiagram-v2\n",
                      {"state ", "A", "B", " ", "\n", "{", "}", "-->", "[*]", " : ", "--", "as ", "\"", "<<fork>>",
                       "[[join]]", "note ", "left of ", "right of ", "end note", "classDef ", "class ", ":::", ",", ";",
                       "direction LR", "%%", "\xF0\x9F\x98\x80", "\r", "accDescr {", "hide empty description"}, 4);
}

TEST(randomBytesOfClassAndState) {
    std::mt19937 random(5);
    for (int i = 0; i < 600; ++i) {
        std::string text = i % 2 ? "classDiagram\n" : "stateDiagram\n";
        const auto length = random() % 120;
        for (unsigned j = 0; j < length; ++j) text += static_cast<char>(random() % 256);
        checkAny(text);
    }
}

TEST(deeplyNestedStatesAndNamespaces) {
    CHECK(secondsForAny("stateDiagram-v2\n" + repeated("state A {\n", 20000)) < 30);
    CHECK(secondsForAny("classDiagram\n" + repeated("namespace N {\n", 20000)) < 30);
    std::string nested = "stateDiagram-v2\n";
    for (int i = 0; i < 80; ++i) nested += "state S" + std::to_string(i) + " {\n";
    CHECK(secondsForAny(nested + "x --> y\n" + repeated("}\n", 80)) < 30);
}

TEST(hugeClassDiagram) {
    std::string text = "classDiagram\n";
    for (int i = 0; i < 5000; ++i) {
        text += "C" + std::to_string(i % 1500) + " --> C" + std::to_string((i * 7 + 1) % 1500) + " : l\n";
    }
    CHECK(secondsForAny(text) < 60);
}

TEST(hugeStateDiagram) {
    std::string text = "stateDiagram-v2\n";
    for (int i = 0; i < 5000; ++i) {
        text += "s" + std::to_string(i % 1500) + " --> s" + std::to_string((i * 11 + 1) % 1500) + "\n";
    }
    CHECK(secondsForAny(text) < 60);
}

TEST(longLinesOfClassAndState) {
    CHECK(secondsForAny("classDiagram\nclass " + std::string(100000, 'a') + "\n") < 20);
    CHECK(secondsForAny("classDiagram\nA : " + std::string(100000, '~') + "\n") < 20);
    CHECK(secondsForAny("stateDiagram\nA --> B : " + std::string(100000, 'x') + "\n") < 20);
    CHECK(secondsForAny("stateDiagram\n" + std::string(50000, '-') + "\n") < 20);
}

TEST(flowchartRandomFragments) {
    randomFragmentsOf("flowchart TD\n",
                      {"a", "b", "s", " ", " ", "\n", "-->", "---", "-.->", "==>", "~~~", "--", "==", "-.", "|", "[", "]",
                       "(", ")", "{", "}", "[/", "/]", "\\]", ">", "(-", "-)", "[(", "((", "@{", "@", "e1@", "shape: ",
                       "cyl", "view: collapsed", "label: ", "\"", "`", "&", ";", ":::", ",", "subgraph ", "end",
                       "direction LR", "style ", "classDef ", "class ", "linkStyle ", "click ", "default", "0",
                       "accDescr {", "%%", "\xF0\x9F\x98\x80", "\r", "o", "x", "<", "."}, 6);
}

TEST(randomBytesOfFlowcharts) {
    std::mt19937 random(7);
    for (int i = 0; i < 600; ++i) {
        std::string text = "flowchart LR\n";
        const auto length = random() % 120;
        for (unsigned j = 0; j < length; ++j) text += static_cast<char>(random() % 256);
        checkAny(text);
    }
}

TEST(hugeFlowchart) {
    std::string text = "flowchart TD\n";
    for (int i = 0; i < 5000; ++i) {
        text += "n" + std::to_string(i % 1500) + " -->|l| n" + std::to_string((i * 7 + 1) % 1500) + "\n";
    }
    CHECK(secondsForAny(text) < 60);
}

TEST(manySubgraphsAndLinksToThem) {
    std::string text = "flowchart LR\n";
    for (int i = 0; i < 400; ++i) text += "subgraph s" + std::to_string(i) + "\nn" + std::to_string(i) + "\nend\n";
    for (int i = 0; i < 399; ++i) text += "s" + std::to_string(i) + " --> s" + std::to_string(i + 1) + "\n";
    CHECK(secondsForAny(text) < 60);
    CHECK(secondsForAny("flowchart\n" + repeated("subgraph a\n", 20000)) < 30);
    CHECK(secondsForAny("flowchart\n" + repeated("end\n", 20000)) < 30);
}

TEST(longLinesOfFlowcharts) {
    CHECK(secondsForAny("flowchart\n" + std::string(100000, 'a') + "\n") < 20);
    CHECK(secondsForAny("flowchart\na" + std::string(50000, '-') + "\n") < 20);
    CHECK(secondsForAny("flowchart\na[" + std::string(100000, 'x') + "]\n") < 20);
    CHECK(secondsForAny("flowchart\na" + repeated("[\n", 20000)) < 30);
    CHECK(secondsForAny("flowchart\na[" + repeated("\n", 50000) + "x]\n") < 30);
    CHECK(secondsForAny("flowchart\na" + repeated(" --> a", 20000) + "\n") < 30);
    CHECK(secondsForAny("flowchart\nsubgraph " + repeated("w ", 20000) + "\nend\n") < 30);
}

TEST(erRandomFragments) {
    randomFragmentsOf("erDiagram\n",
                      {"A", "B", "\"c d\"", "||", "|o", "o{", "}|", "--", "..", "u", "1", "one", "many", " to ", " : ",
                       ":::", "{", "}", "[", "]", "string", "name", "PK", ",", "?", "\"", "~", "`", "(", ")", "subgraph ",
                       "end", "direction LR", "style ", "classDef ", "class ", "fill:#f00", "accTitle:", "accDescr {",
                       ";", "#", "%%", "\n", "\n", "\n", " ", " ", " ", "\xC3\xA4", "<br/>", "-", "."},
                      11);
}

TEST(randomBytesOfEr) {
    std::mt19937 random(12);
    for (int i = 0; i < 400; ++i) {
        std::string text = "erDiagram\n";
        const auto length = random() % 100;
        for (unsigned j = 0; j < length; ++j) text += static_cast<char>(random() % 256);
        checkAny(text);
    }
}

TEST(hugeErDiagram) {
    std::string text = "erDiagram\n";
    for (int i = 0; i < 3000; ++i) {
        text += "e" + std::to_string(i % 1500) + " ||--o{ e" + std::to_string((i * 7 + 1) % 1500) + " : r\n";
    }
    text += "big {\n" + repeated("string name PK\n", 5000) + "}\n";
    CHECK(secondsForAny(text) < 60);
}

TEST(manySubgraphsOfEr) {
    std::string text = "erDiagram\n";
    for (int i = 0; i < 400; ++i) text += "subgraph s" + std::to_string(i) + "\nn" + std::to_string(i) + "\nend\n";
    for (int i = 0; i < 399; ++i) text += "s" + std::to_string(i) + " ||--|| s" + std::to_string(i + 1) + " : x\n";
    CHECK(secondsForAny(text) < 60);
    CHECK(secondsForAny("erDiagram\n" + repeated("subgraph a\n", 20000)) < 30);
    CHECK(secondsForAny("erDiagram\n" + repeated("end\n", 20000)) < 30);
}

TEST(longLinesOfEr) {
    CHECK(secondsForAny("erDiagram\n" + std::string(100000, 'a') + "\n") < 20);
    CHECK(secondsForAny("erDiagram\n" + repeated("a ", 20000) + "\n") < 30);
    CHECK(secondsForAny("erDiagram\na" + std::string(50000, '-') + "\n") < 20);
    CHECK(secondsForAny("erDiagram\na {" + std::string(100000, '~') + "}\n") < 30);
    CHECK(secondsForAny("erDiagram\na {\n" + repeated("x y\n", 50000)) < 30);
    CHECK(secondsForAny("erDiagram\n" + repeated("a {\n", 20000)) < 30);
    CHECK(secondsForAny("erDiagram\n\"" + std::string(100000, '*') + "\"\n") < 20);
    CHECK(secondsForAny("erDiagram\n\"" + repeated("**a ", 20000) + "\"\n") < 20);
}

// An argument selects one case; CTest runs every case as its own entry (see CMakeLists.txt).
int main(int argc, char **argv) { return Testing::runAll(argc > 1 ? argv[1] : nullptr); }
