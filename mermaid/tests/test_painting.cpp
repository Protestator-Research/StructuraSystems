// Painting to images (QT_QPA_PLATFORM=offscreen).
#include "Helpers.h"
#include "mermaid/qt/GraphDiagramPainter.h"
#include "mermaid/qt/QtTextMeasurer.h"
#include "mermaid/qt/SequencePainter.h"

#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QPainter>

#include <cmath>

using namespace Testing;

namespace {
    QImage render(const Layout &layout, const DiagramStyle &style) {
        QImage image(static_cast<int>(std::ceil(layout.Width)) + 20, static_cast<int>(std::ceil(layout.Height)) + 20,
                     QImage::Format_ARGB32);
        image.fill(QColor(255, 0, 255));
        QPainter painter(&image);
        SequencePainter::paint(painter, layout, style);
        return image;
    }

    Layout layoutOf(const std::string &statements, const DiagramStyle &style) {
        return layoutSequenceDiagram(diagram(statements).Diagram, QtTextMeasurer(style.Font));
    }

    int countColor(const QImage &image, const QColor &color) {
        int count = 0;
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) count += image.pixelColor(x, y) == color;
        }
        return count;
    }

    QByteArray sample(const char *name) {
        QFile file(QStringLiteral(MERMAID_TEST_DATA "/") + name);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    }
}

TEST(measurer) {
    const QtTextMeasurer measurer{QFont()};
    const TextSize small = measurer.measure("iii", TextRole::Message);
    const TextSize large = measurer.measure("iii iii iii", TextRole::Message);
    CHECK(small.Width > 0 && small.Height > 0 && large.Width > small.Width);
    CHECK(measurer.measure("Title", TextRole::Title).Height > measurer.measure("Title", TextRole::Message).Height);
}

TEST(backgroundAndColors) {
    const DiagramStyle style = DiagramStyle::light();
    const Layout layout = layoutOf("participant A\nnote over A: n\nA->>B: hi\n", style);
    const QImage image = render(layout, style);
    CHECK(image.pixelColor(1, 1) == style.Background);
    // Nothing is painted outside the size of the layout.
    CHECK(image.pixelColor(image.width() - 1, image.height() - 1) == QColor(255, 0, 255));
    CHECK(countColor(image, style.ParticipantFill) > 500);
    CHECK(countColor(image, style.NoteFill) > 100);
}

TEST(lightAndDarkDiffer) {
    const DiagramStyle light = DiagramStyle::light();
    const DiagramStyle dark = DiagramStyle::dark();
    const Layout layout = layoutOf("A->>B: hi\n", light);
    CHECK(render(layout, light) != render(layout, dark));
    CHECK(render(layout, dark).pixelColor(1, 1) == dark.Background);
}

TEST(colorsFromTheText) {
    const DiagramStyle style = DiagramStyle::light();
    const QImage image = render(layoutOf("rect rgb(10,200,30)\nA->>B: x\nend\n", style), style);
    CHECK(countColor(image, style.Background) > 0);
    // A valid colour is used, an invalid one falls back.
    const QImage valid = render(layoutOf("rect rgb(200,240,200)\nA->>B: x\nend\n", style), style);
    CHECK(countColor(valid, QColor(200, 240, 200)) > 500);
    const QImage invalid = render(layoutOf("rect url(evil)\nA->>B: x\nend\n", style), style);
    CHECK_EQ(countColor(invalid, QColor(200, 240, 200)), 0);
}

TEST(lightBoxInDarkThemeStaysReadable) {
    const DiagramStyle style = DiagramStyle::dark();
    const Layout layout = layoutOf("box white\nparticipant A\nend\n", style);
    const QImage image = render(layout, style);
    const Rect &box = layout.Boxes.at(0).Bounds;
    const QColor inside = image.pixelColor(static_cast<int>(box.X) + 3, static_cast<int>(box.Y) + 3);
    CHECK(inside.lightnessF() < 0.45);
}

TEST(everySampleRenders) {
    for (const char *name : {"simple.mmd", "full.mmd", "arrows.mmd", "activations.mmd"}) {
        const QByteArray text = sample(name);
        CHECK(!text.isEmpty());
        const ParseResult result = parseSequenceDiagram(std::string_view(text.constData(), static_cast<std::size_t>(text.size())));
        CHECK_CLEAN(result);
        for (const DiagramStyle &style : {DiagramStyle::light(), DiagramStyle::dark()}) {
            const Layout layout = layoutSequenceDiagram(result.Diagram, QtTextMeasurer(style.Font));
            CHECK(countColor(render(layout, style), style.Line) > 50);
        }
    }
}

TEST(textsFitWithRealFonts) {
    const DiagramStyle style = DiagramStyle::light();
    const QByteArray text = sample("full.mmd");
    const Layout layout = layoutSequenceDiagram(
            parseSequenceDiagram(std::string_view(text.constData(), static_cast<std::size_t>(text.size()))).Diagram,
            QtTextMeasurer(style.Font));
    for (const MessageLayout &m : layout.Messages) {
        if (m.Self) continue;
        CHECK(m.Text.Bounds.X >= std::min(m.Start.X, m.End.X) - 0.01);
        CHECK(m.Text.Bounds.right() <= std::max(m.Start.X, m.End.X) + 0.01);
    }
}

namespace {
    template <class AnyLayout>
    QImage renderGraph(const AnyLayout &layout, const DiagramStyle &style) {
        QImage image(static_cast<int>(std::ceil(layout.Width)) + 20, static_cast<int>(std::ceil(layout.Height)) + 20,
                     QImage::Format_ARGB32);
        image.fill(QColor(255, 0, 255));
        QPainter painter(&image);
        GraphDiagramPainter::paint(painter, layout, style);
        return image;
    }
}

TEST(classAndStateSamplesRender) {
    for (const DiagramStyle &style : {DiagramStyle::light(), DiagramStyle::dark()}) {
        const QtTextMeasurer measurer(style.Font);
        for (const char *name : {"classes.mmd", "states.mmd"}) {
            const QByteArray text = sample(name);
            const AnyDiagram result =
                    parseDiagram(std::string_view(text.constData(), static_cast<std::size_t>(text.size())));
            CHECK(result.Problems.empty());
            QImage image;
            if (const auto *classes = std::get_if<ClassDiagram>(&result.Model)) {
                image = renderGraph(layoutClassDiagram(*classes, measurer), style);
            } else if (const auto *states = std::get_if<StateDiagram>(&result.Model)) {
                image = renderGraph(layoutStateDiagram(*states, measurer), style);
            }
            CHECK(!image.isNull());
            if (image.isNull()) continue;
            CHECK(image.pixelColor(1, 1) == style.Background);
            // Nothing is painted outside the size of the layout.
            CHECK(image.pixelColor(image.width() - 1, image.height() - 1) == QColor(255, 0, 255));
            CHECK(countColor(image, style.Line) > 50);
            CHECK(countColor(image, style.NoteFill) > 100);
        }
    }
}

TEST(entityRelationshipDiagramsRender) {
    const char *text = "erDiagram\n A ||--o{ B : has\n A {\n  int id PK \"key\"\n  string name\n }\n subgraph s\n  C\n end\n"
                       " B }|..|| C : x\n style B fill:#c8f0c8\n";
    for (const DiagramStyle &style : {DiagramStyle::light(), DiagramStyle::dark()}) {
        const QtTextMeasurer measurer(style.Font);
        const ErParseResult result = parseErDiagram(text);
        CHECK(result.Problems.empty());
        const QImage image = renderGraph(layoutErDiagram(result.Diagram, measurer), style);
        CHECK(image.pixelColor(1, 1) == style.Background);
        CHECK(image.pixelColor(image.width() - 1, image.height() - 1) == QColor(255, 0, 255));
        CHECK(countColor(image, style.ParticipantFill) > 500);
    }
}

TEST(everyCardinalityHasItsMarksInAllDirections) {
    const DiagramStyle style = DiagramStyle::light();
    // How far from the entity and how far beside the line there is ink, for each kind of mark.
    struct Expected {
        ErCardinality Kind;
        std::vector<std::pair<double, double>> Ink;
        std::vector<std::pair<double, double>> Empty;
    };
    const std::vector<Expected> expected = {
        {ErCardinality::ZeroOrOne, {{7, 6}, {15, 4.5}}, {{15, 0}, {2, 6}, {12, 6}}},
        {ErCardinality::ExactlyOne, {{7, 6}, {12, 6}}, {{2, 6}, {16.5, 4.5}}},
        {ErCardinality::ZeroOrMore, {{1, 6}, {6, 3}, {16.5, 4.5}}, {{16.5, 0}, {7, 6.5}, {11, 6}}},
        {ErCardinality::OneOrMore, {{1, 6}, {6, 3}, {14, 6}}, {{9, 6}, {18, 4.5}}},
        {ErCardinality::Parent, {}, {}}  // no mark, checked below
    };
    const Point directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (const Expected &mark : expected) {
        for (const Point &away : directions) {
            // A line of 80 from the entity end in the middle, and the mark under test at that end.
            ErLayout layout;
            layout.Width = 200;
            layout.Height = 200;
            ErRelationshipLayout line;
            const Point end{100, 100};
            line.Points = {end, {end.X + away.X * 80, end.Y + away.Y * 80}};
            line.FromCardinality = mark.Kind;
            line.ToCardinality = ErCardinality::ExactlyOne;
            layout.Relationships.push_back(line);
            const QImage image = renderGraph(layout, style);
            const auto ink = [&](double along, double beside) {
                // The darkest pixel next to the place: lines are thin and smoothed.
                int darkest = 255;
                const double x = end.X + away.X * along - away.Y * beside;
                const double y = end.Y + away.Y * along + away.X * beside;
                for (int dx = -1; dx <= 0; ++dx) {
                    for (int dy = -1; dy <= 0; ++dy) {
                        darkest = std::min(darkest, qGray(image.pixel(static_cast<int>(std::lround(x)) + dx,
                                                                      static_cast<int>(std::lround(y)) + dy)));
                    }
                }
                return darkest < 180;
            };
            if (mark.Kind == ErCardinality::Parent) {
                // The line runs to the entity and there is nothing beside it.
                for (double along = 1; along <= ErMarkerLength; along += 1) {
                    CHECK(ink(along, 0));
                    for (double beside = 2.5; beside <= 9; beside += 0.5) {
                        CHECK(!ink(along, beside));
                        CHECK(!ink(along, -beside));
                    }
                }
            }
            for (const auto &[along, beside] : mark.Ink) {
                if (!ink(along, beside) || !ink(along, -beside)) {
                    fail(__FILE__, __LINE__, "no ink of kind " + std::to_string(static_cast<int>(mark.Kind)) + " at "
                                             + std::to_string(along) + " for " + std::to_string(away.X) + ","
                                             + std::to_string(away.Y));
                }
            }
            for (const auto &[along, beside] : mark.Empty) {
                if (beside > 0 && (ink(along, beside) || ink(along, -beside))) {
                    fail(__FILE__, __LINE__, "ink of kind " + std::to_string(static_cast<int>(mark.Kind)) + " at "
                                             + std::to_string(along) + " for " + std::to_string(away.X) + ","
                                             + std::to_string(away.Y));
                }
            }
        }
    }
}

TEST(flowchartsRenderWithShapesAndLinks) {
    const char *text = "flowchart LR\n a[(db)] ==> b{choice} -.-> c((round))\n c --x d --o e\n subgraph s\n  f\n end\n"
                       " e -->|label| s\n style a fill:#c8f0c8\n";
    for (const DiagramStyle &style : {DiagramStyle::light(), DiagramStyle::dark()}) {
        const QtTextMeasurer measurer(style.Font);
        const FlowParseResult result = parseFlowchart(text);
        CHECK(result.Problems.empty());
        const FlowLayout layout = layoutFlowchart(result.Diagram, measurer);
        const QImage image = renderGraph(layout, style);
        CHECK(image.pixelColor(1, 1) == style.Background);
        CHECK(image.pixelColor(image.width() - 1, image.height() - 1) == QColor(255, 0, 255));
        CHECK(countColor(image, style.Line) > 100);
        CHECK(countColor(image, style.ParticipantFill) > 500);
    }
    const DiagramStyle light = DiagramStyle::light();
    const QtTextMeasurer measurer(light.Font);
    const QImage image = renderGraph(layoutFlowchart(parseFlowchart(text).Diagram, measurer), light);
    CHECK(countColor(image, QColor(200, 240, 200)) > 500);
    // An invisible link is not painted.
    const QImage visible = renderGraph(layoutFlowchart(parseFlowchart("graph LR\n a --- b\n").Diagram, measurer), light);
    const QImage unseen = renderGraph(layoutFlowchart(parseFlowchart("graph LR\n a ~~~ b\n").Diagram, measurer), light);
    CHECK(visible.size() == unseen.size());
    // The thin line is anti-aliased: compare what is not background.
    CHECK(countColor(visible, light.Background) < countColor(unseen, light.Background));
}

TEST(classColorsFromTheTextAreValidated) {
    const DiagramStyle style = DiagramStyle::light();
    const QtTextMeasurer measurer(style.Font);
    const auto paintClass = [&](const std::string &declaration) {
        return renderGraph(layoutClassDiagram(
                parseClassDiagram("classDiagram\nclass A\nstyle A " + declaration + "\n").Diagram, measurer), style);
    };
    CHECK(countColor(paintClass("fill:#c8f0c8"), QColor(200, 240, 200)) > 500);
    CHECK_EQ(countColor(paintClass("fill:url(evil)"), QColor(200, 240, 200)), 0);
    CHECK(countColor(paintClass("fill:url(evil)"), style.ParticipantFill) > 500);
}

int main(int argc, char **argv) {
    QGuiApplication application(argc, argv);
    return Testing::runAll();
}
