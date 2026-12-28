// Entity relationship diagrams: syntax, problems and layout.
#include "Helpers.h"
#include "mermaid/GraphDiagramLayout.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <random>
#include <sstream>

using namespace Testing;

namespace {
    ErParseResult er(const std::string &statements) { return parseErDiagram("erDiagram\n" + statements); }

    std::string describe(const std::vector<Problem> &problems) {
        std::string text;
        for (const Problem &problem : problems) {
            text += std::to_string(problem.Line) + ":" + std::to_string(problem.Column) + " " + problem.Message + "\n";
        }
        return text;
    }

    /** "name[alias]" of all entities, separated by blanks. */
    std::string names(const ErDiagram &diagram) {
        std::string text;
        for (const ErEntity &entity : diagram.Entities) {
            text += (text.empty() ? "" : " ") + entity.Id;
            if (entity.Label != entity.Id) text += "[" + entity.Label + "]";
        }
        return text;
    }

    std::string attributes(const ErEntity &entity) {
        std::string text;
        for (const ErAttribute &a : entity.Attributes) {
            text += a.Type + "|" + a.Name + "|" + a.Keys + "|" + a.Comment + ";";
        }
        return text;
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

    bool onBorder(const Rect &r, const Point &p) {
        const bool within = p.X >= r.X - 0.5 && p.X <= r.right() + 0.5 && p.Y >= r.Y - 0.5 && p.Y <= r.bottom() + 0.5;
        return within && (std::abs(p.X - r.X) < 0.5 || std::abs(p.X - r.right()) < 0.5 || std::abs(p.Y - r.Y) < 0.5
                          || std::abs(p.Y - r.bottom()) < 0.5);
    }

    /** The area of the marks of a cardinality at the first point of the line. */
    Rect markArea(const Point &end, const Point &next) {
        const double length = std::hypot(next.X - end.X, next.Y - end.Y);
        const double x = length > 0 ? (next.X - end.X) / length : 0;
        const double y = length > 0 ? (next.Y - end.Y) / length : 1;
        const Point far{end.X + x * ErMarkerLength, end.Y + y * ErMarkerLength};
        const double wide = 6;
        return {std::min(end.X, far.X) - std::abs(y) * wide, std::min(end.Y, far.Y) - std::abs(x) * wide,
                std::abs(far.X - end.X) + 2 * std::abs(y) * wide, std::abs(far.Y - end.Y) + 2 * std::abs(x) * wide};
    }

    /** What every picture without subgraphs must satisfy. @return the first violation, empty without. */
    std::string violation(const ErDiagram &diagram, const ErLayout &layout) {
        const Rect canvas{0, 0, layout.Width, layout.Height};
        if (layout.Entities.size() != diagram.Entities.size()) return "an entity is missing";
        if (layout.Relationships.size() != diagram.Relationships.size()) return "a relationship is missing";
        for (std::size_t i = 0; i < layout.Entities.size(); ++i) {
            const ErEntityLayout &entity = layout.Entities[i];
            const std::string &id = diagram.Entities[i].Id;
            if (entity.Entity != static_cast<int>(i)) return "entities are out of order";
            if (!inside(entity.Bounds, canvas)) return "entity outside: " + id;
            if (!inside(entity.Name.Bounds, entity.Bounds)) return "name outside: " + id;
            for (std::size_t j = 0; j < i; ++j) {
                if (overlap(entity.Bounds, layout.Entities[j].Bounds)) return "entities overlap: " + id;
            }
            if (entity.Rows.size() != diagram.Entities[i].Attributes.size()) return "rows are missing: " + id;
            for (std::size_t r = 0; r < entity.Rows.size(); ++r) {
                const ErRowLayout &row = entity.Rows[r];
                if (!inside(row.Bounds, entity.Bounds)) return "row outside: " + id;
                if (r > 0 && overlap(row.Bounds, entity.Rows[r - 1].Bounds)) return "rows overlap: " + id;
                const TextBlock *before = nullptr;
                for (const TextBlock &cell : row.Cells) {
                    if (cell.Lines.empty()) continue;
                    if (!inside(cell.Bounds, row.Bounds)) return "cell outside its row: " + id;
                    if (before != nullptr && overlap(before->Bounds, cell.Bounds)) return "cells overlap: " + id;
                    before = &cell;
                }
            }
        }
        for (std::size_t i = 0; i < layout.Relationships.size(); ++i) {
            const ErRelationshipLayout &line = layout.Relationships[i];
            const ErRelationship &source = diagram.Relationships[i];
            if (line.Points.size() < 2) return "relationship without line: " + source.Label;
            for (const Point &p : line.Points) {
                if (p.X < -0.5 || p.Y < -0.5 || p.X > layout.Width + 0.5 || p.Y > layout.Height + 0.5) {
                    return "line outside: " + source.Label;
                }
            }
            if (source.From.Subgraph || source.To.Subgraph) continue;
            const std::size_t n = line.Points.size();
            if (!onBorder(layout.Entities[static_cast<std::size_t>(source.From.Index)].Bounds, line.Points.front())
                || !onBorder(layout.Entities[static_cast<std::size_t>(source.To.Index)].Bounds, line.Points.back())) {
                return "line does not end at its entities: " + source.Label;
            }
            if (!line.Label.Lines.empty()) {
                if (!inside(line.Label.Bounds, canvas)) return "label outside: " + source.Label;
                if (overlap(line.Label.Bounds, markArea(line.Points[0], line.Points[1]))
                    || overlap(line.Label.Bounds, markArea(line.Points[n - 1], line.Points[n - 2]))) {
                    return "label on the marks: " + source.Label;
                }
            }
        }
        return {};
    }

    void checkLayout(const std::string &statements) {
        const ErParseResult result = er(statements);
        CHECK_EQ(describe(result.Problems), std::string());
        const FixedMeasurer measurer;
        const std::string found = violation(result.Diagram, layoutErDiagram(result.Diagram, measurer));
        if (!found.empty()) fail(__FILE__, __LINE__, found + " in: " + statements);
    }
}

TEST(entitiesAndNames) {
    const ErParseResult result = er("A B \"with blanks\" \xC3\x9C"
                                    "ber x-y a.b *s 42 u\n"
                                    "p[Person] q[\"A name\"] r:::red\n"
                                    "ORDER-ITEM one-way toString manyThings classRoom endUser styleGuide\n"
                                    "p[Other] A; B;\n");
    CHECK_EQ(describe(result.Problems), std::string());
    CHECK_EQ(names(result.Diagram), std::string("A B with blanks \xC3\x9C"
                                                "ber x-y a.b *s 42 u p[Person] q[A name] r ORDER-ITEM one-way "
                                                "toString manyThings classRoom endUser styleGuide"));
    CHECK_EQ(result.Diagram.Entities[11].StyleClasses.size(), 1u);
}

TEST(keywordsIgnoreTheCase) {
    const ErParseResult result = parseErDiagram("ERDIAGRAM\nDIRECTION lr\nSubGraph s\nA ONE OR MORE TO Zero Or One B : x\n"
                                                "END\nCLASSDEF red fill:#f00\nClass A red\nStyle B fill:#0f0\n");
    CHECK_EQ(describe(result.Problems), std::string());
    CHECK(result.Diagram.Flow == Direction::LeftToRight);
    CHECK(!result.Diagram.Subgraphs.at(0).Flow.has_value());
    CHECK_EQ(result.Diagram.Relationships.size(), 1u);
}

TEST(attributes) {
    const ErParseResult result = er("CAR {\n"
                                    "  string registration PK, FK \"the plate\"\n"
                                    "  string? make\n"
                                    "  varchar(255) *id uk\n"
                                    "  string[] parts\n"
                                    "  type~T~ generic\n"
                                    "  List~List~int~~ nested\n"
                                    "  `a b` `c d` \"\"\n"
                                    "}\n"
                                    "CAR { int more }\n"
                                    "EMPTY { }\n");
    CHECK_EQ(describe(result.Problems), std::string());
    CHECK_EQ(result.Diagram.Entities.size(), 2u);
    CHECK_EQ(attributes(result.Diagram.Entities[0]),
             std::string("string|registration|PK,FK|the plate;string?|make||;varchar(255)|*id|UK|;string[]|parts||;"
                         "type<T>|generic||;List<List<int>>|nested||;a b|c d||;int|more||;"));
}

TEST(symbolCardinalities) {
    const std::pair<const char *, ErCardinality> left[] = {
        {"|o", ErCardinality::ZeroOrOne}, {"o|", ErCardinality::ZeroOrOne}, {"||", ErCardinality::ExactlyOne},
        {"}o", ErCardinality::ZeroOrMore}, {"o{", ErCardinality::ZeroOrMore}, {"}|", ErCardinality::OneOrMore},
        {"|{", ErCardinality::OneOrMore}
    };
    for (const auto &[first, a] : left) {
        for (const auto &[second, b] : left) {
            for (const char *line : {"--", "..", ".-", "-."}) {
                const std::string text = std::string("A ") + first + line + second + " B : x\n";
                const ErParseResult result = er(text);
                CHECK_EQ(describe(result.Problems), std::string());
                if (result.Diagram.Relationships.size() != 1) {
                    fail(__FILE__, __LINE__, text);
                    continue;
                }
                const ErRelationship &relationship = result.Diagram.Relationships[0];
                CHECK(relationship.FromCardinality == a);
                CHECK(relationship.ToCardinality == b);
                CHECK_EQ(relationship.Identifying, std::string(line) == "--");
            }
        }
    }
}

TEST(wordCardinalities) {
    const std::pair<const char *, ErCardinality> words[] = {
        {"one or zero", ErCardinality::ZeroOrOne}, {"zero or one", ErCardinality::ZeroOrOne},
        {"one or more", ErCardinality::OneOrMore}, {"one or many", ErCardinality::OneOrMore},
        {"1+", ErCardinality::OneOrMore}, {"many(1)", ErCardinality::OneOrMore},
        {"zero or more", ErCardinality::ZeroOrMore}, {"zero or many", ErCardinality::ZeroOrMore},
        {"0+", ErCardinality::ZeroOrMore}, {"many(0)", ErCardinality::ZeroOrMore},
        {"many", ErCardinality::ZeroOrMore}, {"only one", ErCardinality::ExactlyOne},
        {"one", ErCardinality::ExactlyOne}, {"1", ErCardinality::ExactlyOne}
    };
    for (const auto &[word, cardinality] : words) {
        for (const char *line : {"to", "optionally to", "--"}) {
            // In front of a blank and a line, `1` is the name of an entity, as in Mermaid.
            if (std::string(word) == "1" && std::string(line) == "--") continue;
            const std::string text = std::string("A ") + word + " " + line + " " + word + " B : x\n";
            const ErParseResult result = er(text);
            CHECK_EQ(describe(result.Problems), std::string());
            if (result.Diagram.Relationships.size() != 1) {
                fail(__FILE__, __LINE__, text);
                continue;
            }
            CHECK(result.Diagram.Relationships[0].FromCardinality == cardinality);
            CHECK(result.Diagram.Relationships[0].ToCardinality == cardinality);
            CHECK_EQ(result.Diagram.Relationships[0].Identifying, std::string(line) != "optionally to");
        }
    }
    // Without blanks in front of the line.
    for (const char *text : {"A one--one B : x\n", "A many..many B : x\n", "A 1--1 B : x\n"}) {
        const ErParseResult result = er(text);
        CHECK_EQ(describe(result.Problems), std::string());
        CHECK_EQ(names(result.Diagram), std::string("A B"));
    }
    const ErParseResult parent = er("PERSON u--|| NAMED : is\n");
    CHECK_EQ(describe(parent.Problems), std::string());
    CHECK(parent.Diagram.Relationships.at(0).FromCardinality == ErCardinality::Parent);
}

TEST(labels) {
    const ErParseResult result = er("A ||--|| B : places\n"
                                    "A ||--|| B : \"two words\"\n"
                                    "A ||--|| B : \"\"\n"
                                    "A ||--|| B : \"first<br />second\"\n");
    CHECK_EQ(describe(result.Problems), std::string());
    CHECK_EQ(result.Diagram.Relationships.at(0).Label, std::string("places"));
    CHECK_EQ(result.Diagram.Relationships.at(1).Label, std::string("two words"));
    CHECK_EQ(result.Diagram.Relationships.at(2).Label, std::string());
    CHECK_EQ(result.Diagram.Relationships.at(3).Label, std::string("first\nsecond"));
    CHECK_EQ(names(er("\"This **is** _Markdown_\"\n").Diagram),
             std::string("This **is** _Markdown_[This is Markdown]"));
}

TEST(titlesStylesAndSubgraphs) {
    const ErParseResult result = parseErDiagram(
        "---\ntitle: Shop\n---\n%%{init: {}}%%\nerDiagram\n%% comment\naccTitle: Read me\naccDescr {\n two\n}\n"
        "subgraph one_[Outer title]\n  direction LR\n  A\n  subgraph \"Inner part\"\n    B\n  end\nend\n"
        "one_ ||--o{ C : has\nclassDef default fill:#eee\nclassDef x,y stroke:#333;\nclass A,B x,y\nstyle one_ fill:#f9f\n");
    CHECK_EQ(describe(result.Problems), std::string());
    const ErDiagram &d = result.Diagram;
    CHECK_EQ(d.Title, std::string("Shop"));
    CHECK_EQ(d.AccTitle, std::string("Read me"));
    CHECK_EQ(d.AccDescription, std::string("two"));
    CHECK_EQ(d.Subgraphs.size(), 2u);
    CHECK_EQ(d.Subgraphs.at(0).Title, std::string("Outer title"));
    CHECK(d.Subgraphs.at(0).Flow == Direction::LeftToRight);
    CHECK_EQ(d.Subgraphs.at(1).Parent, 0);
    CHECK_EQ(d.Subgraphs.at(0).Styles.size(), 1u);
    CHECK_EQ(names(d), std::string("A B C"));
    CHECK(d.Relationships.at(0).From.Subgraph);
    CHECK_EQ(d.Entities.at(0).StyleClasses.size(), 2u);
    CHECK_EQ(d.Entities.at(1).Subgraph, 1);
}

TEST(problemsAreLocatedAndTheRestIsRead) {
    const ErParseResult result = er("A ||--o{ B : ok\n"
                                    "C ||--o{ D\n"
                                    "E {\n"
                                    "  string name\n"
                                    "F ||--|| G : after\n"
                                    "end\n"
                                    "subgraph s\n"
                                    "H\n");
    CHECK_EQ(result.Problems.size(), 4u);
    std::string lines;
    for (const Problem &problem : result.Problems) lines += std::to_string(problem.Line) + " ";
    CHECK_EQ(lines, std::string("3 5 7 8 "));
    CHECK_EQ(names(result.Diagram), std::string("A B F G H"));
    const ErParseResult column = er("A ||--o{ B : \n");
    CHECK_EQ(column.Problems.size(), 1u);
    CHECK_EQ(column.Problems.at(0).Line, 2);
}

TEST(headersAndOtherTypes) {
    CHECK(parseErDiagram("erDiagram").Problems.empty());
    CHECK(parseErDiagram("erDiagram A B").Problems.empty());
    CHECK(parseErDiagram("gantt\n").OtherType);
    CHECK(parseErDiagram("A ||--|| B : x\n").hasErrors());
    const AnyDiagram any = parseDiagram("erDiagram\nA\n");
    CHECK(any.Type == DiagramType::Er);
    CHECK(any.HasContent);
    CHECK(!parseDiagram("erDiagram\n").HasContent);
}

TEST(theExampleFileIsClean) {
    std::ifstream file(MERMAID_TEST_DATA "/er.mmd");
    std::stringstream text;
    text << file.rdbuf();
    const ErParseResult result = parseErDiagram(text.str());
    CHECK_EQ(describe(result.Problems), std::string());
    CHECK(result.Diagram.Entities.size() > 3);
    const FixedMeasurer measurer;
    CHECK_EQ(violation(result.Diagram, layoutErDiagram(result.Diagram, measurer)), std::string());
}

TEST(layoutInAllDirections) {
    for (const char *direction : {"TB", "BT", "LR", "RL"}) {
        checkLayout(std::string("direction ") + direction + "\n"
                    "A |o--o| B : \"zero or one\"\n"
                    "A ||..|| B : \"exactly one\"\n"
                    "A }o--o{ C : \"zero or more\"\n"
                    "B }|--|{ C : \"one or more\"\n"
                    "C u--|| D : parent\n"
                    "D ||--o{ D : self\n"
                    "A {\n int id PK \"a comment that is long enough to be wrapped over more than one line of the cell\"\n"
                    " string name\n }\n");
    }
}

TEST(severalSelfRelationshipsStayApart) {
    const ErParseResult result = er("A ||--o{ A : one\nA }|..|{ A : two\nA |o--o| A : three\n");
    const FixedMeasurer measurer;
    const ErLayout layout = layoutErDiagram(result.Diagram, measurer);
    CHECK_EQ(violation(result.Diagram, layout), std::string());
    std::vector<double> ends;
    for (const ErRelationshipLayout &line : layout.Relationships) {
        ends.push_back(line.Points.front().Y);
        ends.push_back(line.Points.back().Y);
    }
    std::sort(ends.begin(), ends.end());
    for (std::size_t i = 1; i < ends.size(); ++i) CHECK(ends[i] - ends[i - 1] >= 15);
}

TEST(subgraphsHoldTheirEntities) {
    const ErParseResult result = er("subgraph a\n direction LR\n A ||--o{ B : in\nend\nsubgraph b\n C\n subgraph c\n  D\n"
                                    " end\nend\nB ||--|| C : across\na ||--o{ b : groups\n");
    CHECK_EQ(describe(result.Problems), std::string());
    const FixedMeasurer measurer;
    const ErLayout layout = layoutErDiagram(result.Diagram, measurer);
    CHECK_EQ(layout.Subgraphs.size(), 3u);
    CHECK_EQ(layout.Entities.size(), 4u);
    for (const ErEntityLayout &entity : layout.Entities) {
        const int owner = result.Diagram.Entities[static_cast<std::size_t>(entity.Entity)].Subgraph;
        CHECK(owner >= 0);
        for (const FlowContainerLayout &space : layout.Subgraphs) {
            if (space.Subgraph == owner) CHECK(inside(entity.Bounds, space.Bounds));
        }
    }
    for (const ErRelationshipLayout &line : layout.Relationships) CHECK(line.Points.size() >= 2);
}

TEST(randomDiagramsKeepTheInvariants) {
    const char *marks[] = {"||", "|o", "}o", "}|"};
    const char *others[] = {"||", "o|", "o{", "|{"};
    std::mt19937 random(5);
    for (int round = 0; round < 60; ++round) {
        std::string text = std::string("direction ") + std::vector<const char *>{"TB", "BT", "LR", "RL"}[random() % 4]
                           + "\n";
        const unsigned entities = 2 + random() % 7;
        for (unsigned i = 0; i < entities; ++i) {
            text += "E" + std::to_string(i);
            const unsigned rows = random() % 4;
            if (rows > 0) {
                text += " {\n";
                for (unsigned r = 0; r < rows; ++r) {
                    text += std::string("string a") + std::to_string(r) + (random() % 2 ? " PK" : "")
                            + (random() % 3 ? "" : " \"some words\"") + "\n";
                }
                text += "}";
            }
            text += "\n";
        }
        for (unsigned i = random() % 9; i > 0; --i) {
            text += "E" + std::to_string(random() % entities) + " " + marks[random() % 4] + (random() % 2 ? "--" : "..")
                    + others[random() % 4] + " E" + std::to_string(random() % entities) + " : r" + std::to_string(i)
                    + "\n";
        }
        checkLayout(text);
    }
}

int main(int argc, char **argv) { return Testing::runAll(argc > 1 ? argv[1] : nullptr); }
