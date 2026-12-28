// Flowcharts: syntax, problems and layout.
#include "Helpers.h"
#include "mermaid/GraphDiagramLayout.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <random>
#include <sstream>

using namespace Testing;

namespace {
    FlowParseResult flow(const std::string &statements, const std::string &header = "flowchart TD") {
        return parseFlowchart(header + "\n" + statements);
    }

    std::string describe(const FlowParseResult &result) {
        std::string text;
        for (const Problem &problem : result.Problems) {
            text += std::to_string(problem.Line) + ":" + std::to_string(problem.Column) + " " + problem.Message + "\n";
        }
        return text;
    }

    const FlowNode *find(const FlowDiagram &diagram, const std::string &id) {
        for (const FlowNode &node : diagram.Nodes) {
            if (node.Id == id) return &node;
        }
        return nullptr;
    }

    std::string labelOf(const FlowDiagram &diagram, const std::string &id) {
        const FlowNode *node = find(diagram, id);
        return node == nullptr ? "<none>" : node->Label;
    }

    int shapeOf(const FlowDiagram &diagram, const std::string &id) {
        const FlowNode *node = find(diagram, id);
        return node == nullptr ? -1 : static_cast<int>(node->Shape);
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

    double distanceTo(const std::vector<Point> &polygon, const Point &p) {
        double best = 1e18;
        for (std::size_t i = 0; i < polygon.size(); ++i) {
            const Point &a = polygon[i];
            const Point &b = polygon[(i + 1) % polygon.size()];
            const double x = b.X - a.X;
            const double y = b.Y - a.Y;
            const double squared = x * x + y * y;
            const double t = squared > 0 ? std::clamp(((p.X - a.X) * x + (p.Y - a.Y) * y) / squared, 0.0, 1.0) : 0.0;
            best = std::min(best, std::hypot(a.X + t * x - p.X, a.Y + t * y - p.Y));
        }
        return best;
    }

    std::vector<Point> corners(const Rect &r) {
        return {{r.X, r.Y}, {r.right(), r.Y}, {r.right(), r.bottom()}, {r.X, r.bottom()}};
    }

    /** Does the segment pass through the inside of the rectangle? */
    bool crosses(const Point &a, const Point &b, const Rect &rect) {
        for (int i = 1; i < 64; ++i) {
            const double t = i / 64.0;
            const double x = a.X + (b.X - a.X) * t;
            const double y = a.Y + (b.Y - a.Y) * t;
            if (x > rect.X + 1.5 && x < rect.right() - 1.5 && y > rect.Y + 1.5 && y < rect.bottom() - 1.5) return true;
        }
        return false;
    }

    bool within(const FlowDiagram &diagram, int subgraph, int ancestor) {
        while (subgraph >= 0 && subgraph != ancestor) subgraph = diagram.Subgraphs[static_cast<std::size_t>(subgraph)].Parent;
        return subgraph == ancestor;
    }

    /** What every picture must satisfy. @return the first violation, empty without. */
    std::string violation(const FlowDiagram &diagram, const FlowLayout &layout) {
        const Rect canvas{0, 0, layout.Width, layout.Height};
        if (layout.Nodes.size() != diagram.Nodes.size()) return "a node is missing";
        if (layout.Links.size() != diagram.Links.size()) return "a link is missing";
        for (std::size_t i = 0; i < layout.Nodes.size(); ++i) {
            const FlowNodeLayout &node = layout.Nodes[i];
            if (node.Node != static_cast<int>(i)) return "nodes are out of order";
            if (!inside(node.Bounds, canvas)) return "node outside: " + diagram.Nodes[i].Id;
            for (std::size_t j = 0; j < i; ++j) {
                if (overlap(node.Bounds, layout.Nodes[j].Bounds)) return "nodes overlap: " + diagram.Nodes[i].Id;
            }
            for (const FlowContainerLayout &space : layout.Subgraphs) {
                const bool member = diagram.Nodes[i].Subgraph >= 0
                                    && within(diagram, diagram.Nodes[i].Subgraph, space.Subgraph);
                if (member && !inside(node.Bounds, space.Bounds)) return "node leaves subgraph: " + diagram.Nodes[i].Id;
                if (!member && overlap(node.Bounds, space.Bounds)) return "node in foreign subgraph: " + diagram.Nodes[i].Id;
            }
        }
        for (std::size_t i = 0; i < layout.Subgraphs.size(); ++i) {
            const FlowContainerLayout &space = layout.Subgraphs[i];
            if (!inside(space.Bounds, canvas)) return "subgraph outside";
            for (std::size_t j = 0; j < i; ++j) {
                const FlowContainerLayout &other = layout.Subgraphs[j];
                if (within(diagram, space.Subgraph, other.Subgraph)) {
                    if (!inside(space.Bounds, other.Bounds)) return "subgraph leaves its parent";
                } else if (!within(diagram, other.Subgraph, space.Subgraph) && overlap(space.Bounds, other.Bounds)) {
                    return "subgraphs overlap";
                }
            }
        }
        for (std::size_t l = 0; l < layout.Links.size(); ++l) {
            const FlowLink &link = diagram.Links[l];
            const std::vector<Point> &points = layout.Links[l].Points;
            if (link.Stroke == FlowStroke::Invisible) continue;
            const std::string name = "link " + std::to_string(l);
            if (points.size() < 2) return name + " has no line";
            for (const Point &point : points) {
                if (!std::isfinite(point.X) || !std::isfinite(point.Y) || point.X < -0.01 || point.Y < -0.01
                    || point.X > layout.Width + 0.01 || point.Y > layout.Height + 0.01) {
                    return name + " leaves the picture";
                }
            }
            // A link between a subgraph and something inside it has no border to end at.
            const auto holds = [&](const FlowEnd &outer, const FlowEnd &inner) {
                const int around = inner.Subgraph ? inner.Index
                                                  : diagram.Nodes[static_cast<std::size_t>(inner.Index)].Subgraph;
                return outer.Subgraph && !(outer == inner) && around >= 0 && within(diagram, around, outer.Index);
            };
            const auto endOn = [&](const FlowEnd &end, const FlowEnd &other, const Point &point) {
                if (holds(end, other) || holds(other, end)) return true;
                if (!end.Subgraph) return distanceTo(layout.Nodes[static_cast<std::size_t>(end.Index)].Outline, point) < 0.8;
                for (const FlowContainerLayout &space : layout.Subgraphs) {
                    if (space.Subgraph == end.Index) return distanceTo(corners(space.Bounds), point) < 0.8;
                }
                return false;
            };
            if (!(link.From == link.To)) {
                if (!endOn(link.From, link.To, points.front())) return name + " does not start on its shape";
                if (!endOn(link.To, link.From, points.back())) return name + " does not end on its shape";
            }
            for (std::size_t n = 0; n < layout.Nodes.size(); ++n) {
                const FlowEnd node{static_cast<int>(n), false};
                if (node == link.From || node == link.To || link.From.Subgraph || link.To.Subgraph) continue;
                for (std::size_t p = 1; p < points.size(); ++p) {
                    if (crosses(points[p - 1], points[p], layout.Nodes[n].Bounds)) {
                        return name + " runs through " + diagram.Nodes[n].Id;
                    }
                }
            }
        }
        return {};
    }

    FlowLayout layoutOf(const FlowDiagram &diagram) { return layoutFlowchart(diagram, FixedMeasurer()); }

    std::string data(const std::string &name) {
        std::ifstream file(std::string(MERMAID_TEST_DATA) + "/" + name, std::ios::binary);
        std::ostringstream content;
        content << file.rdbuf();
        return content.str();
    }
}

#define CHECK_FLOW_CLEAN(result)                                                                \
    do {                                                                                        \
        if (!(result).Problems.empty()) Testing::fail(__FILE__, __LINE__, describe(result));    \
    } while (false)

#define CHECK_PICTURE(diagram)                                                                  \
    do {                                                                                        \
        const std::string wrong = violation(diagram, layoutOf(diagram));                        \
        if (!wrong.empty()) Testing::fail(__FILE__, __LINE__, wrong);                           \
    } while (false)

TEST(pipelineWithDatabaseAndLabels) {
    const FlowParseResult result = parseFlowchart(data("flowchart.mmd"));
    CHECK_FLOW_CLEAN(result);
    const FlowDiagram &diagram = result.Diagram;
    CHECK(diagram.Flow == Direction::LeftToRight);
    CHECK_EQ(diagram.Nodes.size(), 7u);
    CHECK_EQ(diagram.Links.size(), 6u);
    CHECK_EQ(shapeOf(diagram, "DB"), static_cast<int>(FlowShape::Cylinder));
    CHECK_EQ(labelOf(diagram, "B"), std::string("Rust: Broker und Hub"));
    CHECK_EQ(labelOf(diagram, "R"), std::string("Rust: REST-API, nur lesend"));
    CHECK_EQ(diagram.Links[1].Label, std::string("update_variable + Ankunftszeit"));
    CHECK_EQ(diagram.Links[2].Label, std::string("\xC3\x84nderungssatz"));
    CHECK_PICTURE(diagram);
    const FlowLayout layout = layoutOf(diagram);
    for (std::size_t i = 1; i < layout.Nodes.size(); ++i) {
        CHECK(layout.Nodes[i].Bounds.X > layout.Nodes[i - 1].Bounds.right());
    }
}

TEST(headersAndDirections) {
    const std::pair<const char *, Direction> headers[] = {
        {"flowchart", Direction::TopToBottom}, {"graph TD", Direction::TopToBottom},
        {"graph TB;", Direction::TopToBottom}, {"flowchart BT", Direction::BottomToTop},
        {"flowchart LR", Direction::LeftToRight}, {"graph RL", Direction::RightToLeft},
        {"graph >", Direction::LeftToRight}, {"graph <", Direction::RightToLeft}, {"graph ^", Direction::BottomToTop},
        {"graph v", Direction::TopToBottom}, {"flowchart-elk LR", Direction::LeftToRight}};
    for (const auto &[header, direction] : headers) {
        const FlowParseResult result = flow("a-->b", header);
        CHECK_FLOW_CLEAN(result);
        CHECK(result.Diagram.Flow == direction);
        CHECK_EQ(result.Diagram.Links.size(), 1u);
    }
    const FlowParseResult oneLine = parseFlowchart("graph LR; A-->B; B-->C;");
    CHECK_FLOW_CLEAN(oneLine);
    CHECK_EQ(oneLine.Diagram.Links.size(), 2u);
    CHECK(parseDiagram("graph TD\na-->b").Type == DiagramType::Flowchart);
    CHECK(parseDiagram("flowchart-elk\na-->b").Type == DiagramType::Flowchart);
    CHECK(parseDiagram("swimlane-beta\n").Type == DiagramType::Other);
    CHECK(parseFlowchart("sequenceDiagram\n").OtherType);
}

TEST(classicShapes) {
    const FlowParseResult result = flow(
        "a[t]\nb(t)\nc([t])\nd[[t]]\ne[(t)]\nf((t))\ng>t]\nh{t}\ni{{t}}\nj[/t/]\nk[\\t\\]\nl[/t\\]\nm[\\t/]\n"
        "n(((t)))\no(-t-)\np\n");
    CHECK_FLOW_CLEAN(result);
    const std::pair<const char *, FlowShape> expected[] = {
        {"a", FlowShape::Rectangle}, {"b", FlowShape::Rounded}, {"c", FlowShape::Stadium},
        {"d", FlowShape::Subroutine}, {"e", FlowShape::Cylinder}, {"f", FlowShape::Circle}, {"g", FlowShape::Odd},
        {"h", FlowShape::Diamond}, {"i", FlowShape::Hexagon}, {"j", FlowShape::LeanRight},
        {"k", FlowShape::LeanLeft}, {"l", FlowShape::Trapezoid}, {"m", FlowShape::InvertedTrapezoid},
        {"n", FlowShape::DoubleCircle}, {"o", FlowShape::Ellipse}, {"p", FlowShape::Rectangle}};
    for (const auto &[id, shape] : expected) {
        CHECK_EQ(shapeOf(result.Diagram, id), static_cast<int>(shape));
        CHECK_EQ(labelOf(result.Diagram, id), std::string(id[0] == 'p' ? "p" : "t"));
    }
}

TEST(shapeDataAndNames) {
    const char *names[] = {
        "rect", "rounded", "stadium", "terminal", "subprocess", "database", "cyl", "circle", "odd", "diamond",
        "decision", "hexagon", "prepare", "lean-r", "lean-l", "trap-b", "priority", "trap-t", "manual", "dbl-circ",
        "text", "notch-rect", "card", "lin-rect", "sm-circ", "start", "fr-circ", "stop", "fork", "join", "hourglass",
        "collate", "brace", "comment", "brace-r", "braces", "bolt", "doc", "delay", "das", "h-cyl", "lin-cyl", "disk",
        "curv-trap", "display", "div-rect", "tri", "extract", "win-pane", "f-circ", "junction", "lin-doc",
        "notch-pent", "flip-tri", "sl-rect", "docs", "st-rect", "flag", "paper-tape", "bow-rect", "stored-data",
        "cross-circ", "summary", "tag-doc", "tag-rect", "cloud", "datastore"};
    std::string text;
    int count = 0;
    for (const char *name : names) {
        CHECK(flowShapeByName(name).has_value());
        text += "n" + std::to_string(count++) + "@{ shape: " + name + ", label: \"L " + name + "\" }\n";
    }
    const FlowParseResult result = flow(text);
    CHECK_FLOW_CLEAN(result);
    CHECK_EQ(labelOf(result.Diagram, "n0"), std::string("L rect"));
    CHECK_PICTURE(result.Diagram);

    const FlowParseResult multiline = flow("a@{\n  shape: cyl\n  label: \"x, y}\"\n}\nb@{ icon: \"fa:user\", "
                                           "label: \"User\" }\nc@{ img: \"https://example.org/a.png\", h: 60 }\n"
                                           "d(old)\nd@{ shape: diam }\n");
    CHECK_FLOW_CLEAN(multiline);
    CHECK_EQ(labelOf(multiline.Diagram, "a"), std::string("x, y}"));
    CHECK_EQ(labelOf(multiline.Diagram, "b"), std::string("User"));
    CHECK_EQ(labelOf(multiline.Diagram, "c"), std::string("c"));
    CHECK_EQ(shapeOf(multiline.Diagram, "d"), static_cast<int>(FlowShape::Diamond));
    CHECK_EQ(labelOf(multiline.Diagram, "d"), std::string("old"));
}

TEST(linkKindsAndLengths) {
    struct Expected {
        const char *Text;
        FlowStroke Stroke;
        FlowHead From;
        FlowHead To;
        int Length;
    };
    const auto none = FlowHead::None;
    const auto arrow = FlowHead::Arrow;
    const auto circle = FlowHead::Circle;
    const auto cross = FlowHead::Cross;
    const Expected expected[] = {
        {"a-->b", FlowStroke::Normal, none, arrow, 1}, {"a --> b", FlowStroke::Normal, none, arrow, 1},
        {"a---b", FlowStroke::Normal, none, none, 1}, {"a--->b", FlowStroke::Normal, none, arrow, 2},
        {"a-----b", FlowStroke::Normal, none, none, 3}, {"a-.->b", FlowStroke::Dotted, none, arrow, 1},
        {"a-.-b", FlowStroke::Dotted, none, none, 1}, {"a-..->b", FlowStroke::Dotted, none, arrow, 2},
        {"a==>b", FlowStroke::Thick, none, arrow, 1}, {"a====>b", FlowStroke::Thick, none, arrow, 3},
        {"a===b", FlowStroke::Thick, none, none, 1}, {"a~~~b", FlowStroke::Invisible, none, none, 1},
        {"a--ob", FlowStroke::Normal, none, circle, 1}, {"a---ob", FlowStroke::Normal, none, circle, 2},
        {"a--xb", FlowStroke::Normal, none, cross, 1}, {"a<-->b", FlowStroke::Normal, arrow, arrow, 1},
        {"a o--o b", FlowStroke::Normal, circle, circle, 1}, {"a x--x b", FlowStroke::Normal, cross, cross, 1},
        {"a<-.->b", FlowStroke::Dotted, arrow, arrow, 1}, {"a<==>b", FlowStroke::Thick, arrow, arrow, 1},
        {"a-- text -->b", FlowStroke::Normal, none, arrow, 1}, {"a-- text --->b", FlowStroke::Normal, none, arrow, 2},
        {"a-- text ---b", FlowStroke::Normal, none, none, 1}, {"a== text ==>b", FlowStroke::Thick, none, arrow, 1},
        {"a-. text .->b", FlowStroke::Dotted, none, arrow, 1}, {"a-. text ..->b", FlowStroke::Dotted, none, arrow, 2},
        {"a<-- text -->b", FlowStroke::Normal, arrow, arrow, 1}, {"a-->|text|b", FlowStroke::Normal, none, arrow, 1},
        {"a---|text|b", FlowStroke::Normal, none, none, 1}};
    for (const Expected &e : expected) {
        const FlowParseResult result = flow(e.Text);
        CHECK_FLOW_CLEAN(result);
        CHECK_EQ(result.Diagram.Links.size(), 1u);
        if (result.Diagram.Links.size() != 1) continue;
        const FlowLink &link = result.Diagram.Links[0];
        if (link.Stroke != e.Stroke || link.HeadAtFrom != e.From || link.HeadAtTo != e.To || link.Length != e.Length) {
            Testing::fail(__FILE__, __LINE__, std::string("wrong link for ") + e.Text);
        }
        CHECK_EQ(link.Label, std::string(std::string(e.Text).find("text") == std::string::npos ? "" : "text"));
    }
    const FlowParseResult ids = flow("e1@-->b\n");
    CHECK(!ids.Problems.empty());
    const FlowParseResult named = flow("a e1@--> b\ne1@{ animate: true }\nclassDef x stroke:red\nclass e1 x\n");
    CHECK_FLOW_CLEAN(named);
    CHECK_EQ(named.Diagram.Links[0].Id, std::string("e1"));
    CHECK_EQ(named.Diagram.Nodes.size(), 2u);
    CHECK_EQ(named.Diagram.Links[0].Styles.size(), 1u);
}

TEST(chainsAndGroups) {
    const FlowParseResult result = flow("a --> b & c --> d\ne & f --- g & h\n");
    CHECK_FLOW_CLEAN(result);
    CHECK_EQ(result.Diagram.Links.size(), 8u);
    CHECK_EQ(result.Diagram.Nodes.size(), 8u);
}

TEST(labels) {
    const FlowParseResult result = flow("a[\"quoted [x] (y) {z} |\"]\nb[\"`**bold** and *italic* snake_case`\"]\n"
                                        "c[two\n   lines]\nd[x<br/>y<br>z]\ne[\"#quot;#35;#9829;\"]\n"
                                        "f[fa:fa-ban forbidden]\ng[a; b]\nh[\"`one\n  two`\"]\n");
    CHECK_FLOW_CLEAN(result);
    CHECK_EQ(labelOf(result.Diagram, "a"), std::string("quoted [x] (y) {z} |"));
    CHECK_EQ(labelOf(result.Diagram, "b"), std::string("bold and italic snake_case"));
    CHECK_EQ(labelOf(result.Diagram, "c"), std::string("two\nlines"));
    CHECK_EQ(labelOf(result.Diagram, "d"), std::string("x\ny\nz"));
    CHECK_EQ(labelOf(result.Diagram, "e"), std::string("\"#\xE2\x99\xA5"));
    CHECK_EQ(labelOf(result.Diagram, "f"), std::string("forbidden"));
    CHECK_EQ(labelOf(result.Diagram, "g"), std::string("a; b"));
    CHECK_EQ(labelOf(result.Diagram, "h"), std::string("one\ntwo"));
}

TEST(idsWithKeywordsAndSpecialCharacters) {
    const char *ids[] = {"endpoint", "graphNode", "styleX", "defaultValue", "classA", "clicked", "subgraphs", "End",
                         "a-b", "a.b", "a_b", "1", "2fa", "über", "flowchartX", "direction", "linkStyles",
                         "interpolate", "o", "x", "v"};
    for (const char *id : ids) {
        const FlowParseResult result = flow(std::string(id) + " --> " + id + "2\nstyle " + id + " fill:#fff\n");
        CHECK_FLOW_CLEAN(result);
        CHECK_EQ(result.Diagram.Nodes.size(), 2u);
        CHECK(find(result.Diagram, id) != nullptr);
    }
    CHECK(flow("a --> end").hasErrors());
    const FlowParseResult heads = flow("A---oB\nC---xD");
    CHECK_FLOW_CLEAN(heads);
    CHECK(find(heads.Diagram, "B") != nullptr && find(heads.Diagram, "D") != nullptr);
}

TEST(subgraphs) {
    const FlowParseResult result = flow(
        "subgraph one [The first]\n direction LR\n a-->b\n subgraph in\n  c\n end\nend\nsubgraph Two words graph end\n d\nend\n"
        "subgraph \"quoted title\"\nend\none-->d\n");
    CHECK_FLOW_CLEAN(result);
    const FlowDiagram &diagram = result.Diagram;
    CHECK_EQ(diagram.Subgraphs.size(), 4u);
    CHECK_EQ(diagram.Subgraphs[0].Id, std::string("one"));
    CHECK_EQ(diagram.Subgraphs[0].Title, std::string("The first"));
    CHECK(diagram.Subgraphs[0].Flow == Direction::LeftToRight);
    CHECK_EQ(diagram.Subgraphs[1].Parent, 0);
    CHECK_EQ(diagram.Subgraphs[2].Title, std::string("Two words graph end"));
    CHECK_EQ(diagram.Subgraphs[3].Title, std::string("quoted title"));
    CHECK_EQ(diagram.Nodes.size(), 4u);
    CHECK_EQ(find(diagram, "c")->Subgraph, 1);
    CHECK_EQ(find(diagram, "a")->Subgraph, 0);
    CHECK(diagram.Links.back().From.Subgraph);
    CHECK_PICTURE(diagram);
}

TEST(subgraphDirections) {
    // Without links from its nodes to the outside a subgraph has its own direction.
    const FlowParseResult own = flow("subgraph s\n direction LR\n a-->b\nend\nc-->s\n");
    const FlowLayout kept = layoutOf(own.Diagram);
    CHECK(kept.Nodes[1].Bounds.X > kept.Nodes[0].Bounds.right());
    CHECK_PICTURE(own.Diagram);
    const FlowParseResult linked = flow("subgraph s\n direction LR\n a-->b\nend\nc-->a\n");
    const FlowLayout ignored = layoutOf(linked.Diagram);
    CHECK(ignored.Nodes[1].Bounds.Y > ignored.Nodes[0].Bounds.bottom());
    CHECK_PICTURE(linked.Diagram);
}

TEST(linksToSubgraphsEndAtTheirBorder) {
    for (const char *header : {"flowchart TB", "flowchart BT", "flowchart LR", "flowchart RL"}) {
        const FlowParseResult result = flow(
            "subgraph a\n a1-->a2\nend\nsubgraph b\n b1\n subgraph c\n  c1-->c2\n end\nend\n"
            "a-->b\nx-->c\nc2-->y\na-->c1\nsubgraph empty\nend\nempty-->a\na-->a1\n", header);
        CHECK_FLOW_CLEAN(result);
        CHECK_PICTURE(result.Diagram);
    }
}

TEST(collapsedSubgraphs) {
    const FlowParseResult result = flow("s@{ view: collapsed }\nsubgraph s [Hidden]\n a-->b\nend\nc-->a\nb-->d\n");
    CHECK_FLOW_CLEAN(result);
    CHECK(result.Diagram.Subgraphs.empty());
    CHECK_EQ(result.Diagram.Nodes.size(), 3u);
    CHECK_EQ(result.Diagram.Links.size(), 2u);
    CHECK_EQ(labelOf(result.Diagram, "s"), std::string("Hidden"));
    CHECK_PICTURE(result.Diagram);
}

TEST(stylesClassesAndClicks) {
    const FlowParseResult result = flow(
        "a-->b-->c\nclassDef default fill:#111\nclassDef hot,warm fill:#f00,stroke-dasharray:5\\,5;\nclass a,b hot\n"
        "c:::warm\nstyle c stroke:#0f0\nlinkStyle 0 stroke:red\nlinkStyle default interpolate basis stroke:blue\n"
        "click a \"https://example.org\" \"tip\" _blank\nclick b callback\nclick c call f(1, 2) \"t\"\n"
        "click a href \"x\"\nclick nobody \"y\"\naccTitle: A title\naccDescr: words\n");
    CHECK_FLOW_CLEAN(result);
    const FlowDiagram &diagram = result.Diagram;
    CHECK_EQ(diagram.AccTitle, std::string("A title"));
    CHECK_EQ(diagram.AccDescription, std::string("words"));
    CHECK_EQ(diagram.Links[0].Styles.size(), 2u);
    CHECK_EQ(diagram.Links[1].Styles.size(), 1u);
    CHECK_EQ(find(diagram, "b")->Callback, std::string("callback"));
    CHECK_EQ(find(diagram, "c")->Callback, std::string("f(1, 2)"));
    CHECK_EQ(find(diagram, "c")->Tooltip, std::string("t"));
    const FlowLayout layout = layoutOf(diagram);
    CHECK_EQ(layout.Nodes[0].Style.Fill, std::string("#f00"));
    CHECK(layout.Nodes[0].Style.Dashed);
    CHECK_EQ(layout.Nodes[2].Style.Stroke, std::string("#0f0"));
    CHECK_EQ(layout.Links[0].Style.Stroke, std::string("red"));
}

TEST(problemsHaveExactPositions) {
    struct Expected {
        const char *Text;
        int Line;
        int Column;
    };
    const Expected expected[] = {
        {"a[open --> b", 2, 12}, {"a -->", 2, 5}, {"a[x] ]", 2, 5}, {"end", 2, 0}, {"  subgraph s\n a", 2, 2},
        {"a@{ shape: nothing }", 2, 1}, {"a-->b\nlinkStyle 3 stroke:red", 3, 10}, {"a[x\"y]", 2, 3},
        {"a b", 2, 2}};
    for (const Expected &e : expected) {
        const FlowParseResult result = flow(e.Text);
        CHECK(result.hasErrors());
        if (result.Problems.empty()) continue;
        if (result.Problems[0].Line != e.Line || result.Problems[0].Column != e.Column) {
            Testing::fail(__FILE__, __LINE__, std::string(e.Text) + " -> " + describe(result));
        }
    }
    // The rest of the diagram is still read.
    const FlowParseResult partial = flow("a-->b\nc[oops\nd-->e\n");
    CHECK_EQ(partial.Problems.size(), 1u);
    CHECK_EQ(partial.Diagram.Links.size(), 2u);
    const FlowParseResult unknownClass = flow("a:::missing");
    CHECK(!unknownClass.hasErrors());
    CHECK_EQ(unknownClass.Problems.size(), 1u);
}

TEST(limits) {
    std::string many;
    for (int i = 0; i < 1100; ++i) many += "n" + std::to_string(i) + "\n";
    const FlowParseResult nodes = flow(many);
    CHECK_EQ(nodes.Diagram.Nodes.size(), static_cast<std::size_t>(MaximumNodes));
    CHECK_EQ(nodes.Problems.size(), 1u);
    std::string group = "a0";
    for (int i = 1; i < 500; ++i) group += " & a" + std::to_string(i);
    const FlowParseResult links = flow(group + " --> " + group);
    CHECK_EQ(links.Diagram.Links.size(), static_cast<std::size_t>(MaximumEdges));
    CHECK_EQ(links.Problems.size(), 1u);
    std::string deep;
    for (int i = 0; i < 200; ++i) deep += "subgraph s" + std::to_string(i) + "\n";
    const FlowParseResult nested = flow(deep + "x\n");
    CHECK(nested.Diagram.Subgraphs.size() <= static_cast<std::size_t>(MaximumBlockDepth));
    CHECK(nested.hasErrors());
    CHECK_PICTURE(nested.Diagram);
}

TEST(randomFlowchartsKeepTheGuarantees) {
    const char *shapes[] = {"rect", "rounded", "stadium", "cyl", "circle", "diam", "hex", "lean-r", "trap-t", "doc",
                            "fork", "tri", "cloud", "st-rect", "odd", "brace", "delay", "h-cyl", "bow-rect", "flag"};
    const char *directions[] = {"TB", "BT", "LR", "RL"};
    const char *arrows[] = {"-->", "---", "-.->", "==>", "--->", "~~~", "<-->", "--o"};
    std::mt19937 random(11);
    int failures = 0;
    for (int run = 0; run < 250 && failures < 3; ++run) {
        const int nodes = 2 + static_cast<int>(random() % 14);
        const int subgraphs = static_cast<int>(random() % 4);
        std::string text = std::string("flowchart ") + directions[random() % 4] + "\n";
        std::vector<std::string> ends;
        for (int i = 0; i < nodes; ++i) {
            ends.push_back("n" + std::to_string(i));
            text += ends.back() + "@{ shape: " + shapes[random() % 20] + ", label: \""
                    + std::string(1 + random() % 14, 'w') + "\" }\n";
        }
        int open = 0;
        int next = 0;
        for (int s = 0; s < subgraphs; ++s) {
            text += "subgraph s" + std::to_string(s) + "\n";
            ends.push_back("s" + std::to_string(s));
            ++open;
            if (random() % 2) text += std::string("direction ") + directions[random() % 4] + "\n";
            for (unsigned k = 0; k < random() % 4 && next < nodes; ++k) text += "n" + std::to_string(next++) + "\n";
            while (open > 0 && random() % 2) {
                text += "end\n";
                --open;
            }
        }
        while (open-- > 0) text += "end\n";
        const int links = static_cast<int>(random() % 18);
        for (int l = 0; l < links; ++l) {
            // Now and then a link of a whole subgraph.
            const auto pick = [&]() {
                return ends[random() % (random() % 6 == 0 ? ends.size() : static_cast<std::size_t>(nodes))];
            };
            const std::string from = pick();
            const std::string to = pick();
            text += from + " " + arrows[random() % 8] + (random() % 3 == 0 ? "|label text| " : " ") + to + "\n";
        }
        const FlowParseResult result = parseFlowchart(text);
        CHECK_FLOW_CLEAN(result);
        const std::string wrong = violation(result.Diagram, layoutOf(result.Diagram));
        if (!wrong.empty()) {
            ++failures;
            Testing::fail(__FILE__, __LINE__, "run " + std::to_string(run) + ": " + wrong + "\n" + text);
        }
    }
}

int main(int argc, char **argv) { return Testing::runAll(argc > 1 ? argv[1] : nullptr); }
