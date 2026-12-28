// Class diagrams: syntax, problems and layout.
#include "Helpers.h"
#include "mermaid/GraphDiagramLayout.h"

#include <cmath>
#include <fstream>
#include <sstream>

using namespace Testing;

namespace {
    ClassParseResult classes(const std::string &statements) {
        return parseClassDiagram("classDiagram\n" + statements);
    }

    std::string describeClass(const ClassParseResult &result) {
        std::string text;
        for (const Problem &problem : result.Problems) {
            text += std::to_string(problem.Line) + ":" + std::to_string(problem.Column) + " " + problem.Message + "\n";
        }
        return text;
    }

    const ClassNode *find(const ClassDiagram &diagram, const std::string &id) {
        for (const ClassNode &node : diagram.Classes) {
            if (node.Id == id) return &node;
        }
        return nullptr;
    }

    /** Sizes without fonts, so that layouts can be checked without Qt. */
    class FixedMeasurer : public TextMeasurer {
    public:
        TextSize measure(std::string_view text, TextRole) const override {
            return {static_cast<double>(text.size()) * 7, 14};
        }
    };

    bool overlap(const Rect &a, const Rect &b) {
        return a.X < b.right() - 0.01 && b.X < a.right() - 0.01 && a.Y < b.bottom() - 0.01 && b.Y < a.bottom() - 0.01;
    }

    bool within(const Rect &rect, double width, double height) {
        return rect.X >= -0.01 && rect.Y >= -0.01 && rect.right() <= width + 0.01 && rect.bottom() <= height + 0.01;
    }

    std::string data(const std::string &name) {
        std::ifstream file(std::string(MERMAID_TEST_DATA) + "/" + name, std::ios::binary);
        std::ostringstream content;
        content << file.rdbuf();
        return content.str();
    }
}

#define CHECK_CLASS_CLEAN(result)                                                              \
    do {                                                                                       \
        if (!(result).Problems.empty()) Testing::fail(__FILE__, __LINE__, describeClass(result)); \
    } while (false)

TEST(membersGenericsAndAnnotations) {
    const ClassParseResult result = classes(
            "class Square~Shape~[\"A square\"] {\n<<interface>>\nint id\nList~List~int~~ position\n"
            "+setPoints(List~int~ points)*\n#String staticField$\n}\nColor : RED\n<<enumeration>> Color\n");
    CHECK_CLASS_CLEAN(result);
    const ClassNode *square = find(result.Diagram, "Square");
    CHECK(square != nullptr);
    if (square == nullptr) return;
    CHECK_EQ(square->Label, std::string("A square"));
    CHECK_EQ(square->Annotations.size(), 1u);
    CHECK_EQ(square->Attributes.size(), 3u);
    CHECK_EQ(square->Methods.size(), 1u);
    CHECK_EQ(square->Attributes[1].Text, std::string("List<List<int>> position"));
    CHECK(square->Methods[0].Abstract);
    CHECK_EQ(square->Methods[0].Visibility, '+');
    CHECK(square->Attributes[2].Static);
    const ClassNode *color = find(result.Diagram, "Color");
    CHECK(color != nullptr && color->Attributes.size() == 1 && color->Annotations.size() == 1);
}

TEST(allRelations) {
    const struct {
        const char *Text;
        RelationLine Line;
        RelationEnd From;
        RelationEnd To;
    } cases[] = {
        {"<|--", RelationLine::Solid, RelationEnd::Inheritance, RelationEnd::None},
        {"--|>", RelationLine::Solid, RelationEnd::None, RelationEnd::Inheritance},
        {"*--", RelationLine::Solid, RelationEnd::Composition, RelationEnd::None},
        {"o--", RelationLine::Solid, RelationEnd::Aggregation, RelationEnd::None},
        {"--o", RelationLine::Solid, RelationEnd::None, RelationEnd::Aggregation},
        {"-->", RelationLine::Solid, RelationEnd::None, RelationEnd::Arrow},
        {"<--", RelationLine::Solid, RelationEnd::Arrow, RelationEnd::None},
        {"--", RelationLine::Solid, RelationEnd::None, RelationEnd::None},
        {"..>", RelationLine::Dashed, RelationEnd::None, RelationEnd::Arrow},
        {"..|>", RelationLine::Dashed, RelationEnd::None, RelationEnd::Inheritance},
        {"..", RelationLine::Dashed, RelationEnd::None, RelationEnd::None},
        {"<|--|>", RelationLine::Solid, RelationEnd::Inheritance, RelationEnd::Inheritance},
        {"*..o", RelationLine::Dashed, RelationEnd::Composition, RelationEnd::Aggregation},
    };
    for (const auto &one : cases) {
        const ClassParseResult result = classes(std::string("A \"1\" ") + one.Text + " \"0..*\" B : uses : it\n");
        CHECK_CLASS_CLEAN(result);
        CHECK_EQ(result.Diagram.Relations.size(), 1u);
        if (result.Diagram.Relations.size() != 1) continue;
        const ClassRelation &relation = result.Diagram.Relations[0];
        if (relation.Line != one.Line || relation.HeadAtFrom != one.From || relation.HeadAtTo != one.To) {
            Testing::fail(__FILE__, __LINE__, std::string("wrong relation ") + one.Text);
        }
        CHECK_EQ(relation.FromMultiplicity, std::string("1"));
        CHECK_EQ(relation.ToMultiplicity, std::string("0..*"));
        CHECK_EQ(relation.Label, std::string("uses : it"));
    }
}

TEST(lollipopMakesAnInterface) {
    const ClassParseResult result = classes("bar ()-- foo\nClass01 --() x\n");
    CHECK_CLASS_CLEAN(result);
    CHECK_EQ(result.Diagram.Relations.size(), 2u);
    int interfaces = 0;
    for (const ClassNode &node : result.Diagram.Classes) interfaces += node.Interface;
    CHECK_EQ(interfaces, 2);
}

TEST(namespacesNotesAndStyles) {
    const ClassParseResult result = classes(
            "direction LR\nnamespace Company.Eng[\"Engineering\"] {\nclass Dev\nnamespace Inner { class Q }\n}\n"
            "note \"general\"\nnote for Dev \"x<br>y\"\nclassDef hot fill:#f00,stroke:#333;\nclass Dev:::hot\n"
            "style Q fill:#0f0\ncssClass \"Q\" hot\nclick Dev call cb(1) \"tip\"\nlink Q \"http://x\" \"t\" _blank\n"
            "accTitle: T\naccDescr {\nmulti\nline\n}\n");
    CHECK_CLASS_CLEAN(result);
    const ClassDiagram &diagram = result.Diagram;
    CHECK(diagram.Flow == Direction::LeftToRight);
    CHECK_EQ(diagram.Namespaces.size(), 3u);
    CHECK_EQ(diagram.Notes.size(), 2u);
    CHECK_EQ(diagram.AccTitle, std::string("T"));
    const ClassNode *dev = find(diagram, "Dev");
    CHECK(dev != nullptr && dev->Namespace >= 0 && !dev->StyleClasses.empty() && !dev->Callback.empty());
    const ClassNode *q = find(diagram, "Q");
    CHECK(q != nullptr && !q->Styles.empty() && !q->Link.empty());
}

TEST(backtickNamesAndTitle) {
    const ClassParseResult result = parseClassDiagram(
            "---\ntitle: Zoo\n---\nclassDiagram-v2\n%% comment\nclass `Animal Class!`\n`Animal Class!` --> `Car`\n");
    CHECK_CLASS_CLEAN(result);
    CHECK_EQ(result.Diagram.Title, std::string("Zoo"));
    CHECK(find(result.Diagram, "Animal Class!") != nullptr);
}

TEST(problemsHavePlacesAndKeepTheRest) {
    const ClassParseResult unclosed = classes("class A {\n+x\n");
    CHECK(unclosed.hasErrors());
    CHECK(find(unclosed.Diagram, "A") != nullptr);

    const ClassParseResult broken = classes("A <|-- B\n  }\nC --> D\n");
    CHECK(broken.hasErrors());
    CHECK_EQ(broken.Problems.size(), 1u);
    CHECK_EQ(broken.Problems[0].Line, 3);
    CHECK_EQ(broken.Problems[0].Column, 2);
    CHECK_EQ(broken.Diagram.Relations.size(), 2u);

    const ClassParseResult emoji = classes("class A[\"\xF0\x9F\x98\x80\"]\nA <|-- \n");
    CHECK(emoji.hasErrors());
    CHECK_EQ(emoji.Problems[0].Line, 3);

    const ClassParseResult unknown = classes("class A:::nothing\n");
    CHECK(!unknown.hasErrors());
    CHECK_EQ(unknown.Problems.size(), 1u);
}

TEST(examplesFromTheDocumentation) {
    const ClassParseResult result = parseClassDiagram(data("classes.mmd"));
    CHECK_CLASS_CLEAN(result);
    CHECK(result.Diagram.Classes.size() > 8);
}

TEST(otherTypesAndBrokenHeaders) {
    CHECK(parseDiagram("gantt\ntitle x\n").Type == DiagramType::Other);
    CHECK(parseDiagram("erDiagram\n").Problems.empty());
    for (const char *header : {"venn-beta", "wardley-beta", "railroad-ebnf-beta", "railroad-abnf", "railroad-peg-beta",
                               "yaml", "treeView-beta", "C4Context", "swimlane-beta"}) {
        const AnyDiagram other = parseDiagram(std::string(header) + "\n  x\n");
        CHECK(other.Type == DiagramType::Other);
        CHECK(other.Problems.empty());
    }
    const AnyDiagram misspelled = parseDiagram("classDiagramm\nclass A\n");
    CHECK(misspelled.Type == DiagramType::Class);
    CHECK(misspelled.hasErrors());
    CHECK(misspelled.HasContent);
}

TEST(layoutKeepsBoxesApart) {
    const ClassParseResult result = parseClassDiagram(data("classes.mmd"));
    const FixedMeasurer measurer;
    for (const Direction flow : {Direction::TopToBottom, Direction::BottomToTop, Direction::LeftToRight,
                                 Direction::RightToLeft}) {
        ClassDiagram diagram = result.Diagram;
        diagram.Flow = flow;
        const ClassLayout layout = layoutClassDiagram(diagram, measurer);
        CHECK_EQ(layout.Classes.size(), diagram.Classes.size());
        CHECK_EQ(layout.Relations.size(), diagram.Relations.size());
        CHECK_EQ(layout.Notes.size(), diagram.Notes.size());
        std::vector<Rect> boxes;
        for (const ClassBoxLayout &box : layout.Classes) boxes.push_back(box.Bounds);
        for (const NoteLayout &note : layout.Notes) boxes.push_back(note.Bounds);
        for (std::size_t i = 0; i < boxes.size(); ++i) {
            CHECK(within(boxes[i], layout.Width, layout.Height));
            for (std::size_t j = i + 1; j < boxes.size(); ++j) CHECK(!overlap(boxes[i], boxes[j]));
        }
        for (const ClassBoxLayout &box : layout.Classes) {
            for (const MemberLayout &member : box.Members) CHECK(within(member.Bounds, box.Bounds.right(), box.Bounds.bottom()));
        }
        for (const RelationLayout &relation : layout.Relations) {
            CHECK(relation.Points.size() >= 2);
            for (const Point &point : relation.Points) CHECK(std::isfinite(point.X) && std::isfinite(point.Y));
        }
    }
}

TEST(superclassIsAbove) {
    const FixedMeasurer measurer;
    const ClassLayout layout = layoutClassDiagram(classes("Animal <|-- Duck\n").Diagram, measurer);
    CHECK(layout.Classes[0].Bounds.bottom() < layout.Classes[1].Bounds.Y);
}

TEST(cssDeclarations) {
    BoxStyle style;
    applyStyle(style, "fill:rgb(1,2,3),stroke: #333 !important; stroke-width:4px,color:white,stroke-dasharray: 5 5");
    CHECK_EQ(style.Fill, std::string("rgb(1,2,3)"));
    CHECK_EQ(style.Stroke, std::string("#333"));
    CHECK_EQ(style.Text, std::string("white"));
    CHECK_EQ(style.StrokeWidth, 4.0);
    CHECK(style.Dashed);
}

int main(int argc, char **argv) {
    return Testing::runAll(argc > 1 ? argv[1] : nullptr);
}
