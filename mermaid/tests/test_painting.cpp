// Painting to images (QT_QPA_PLATFORM=offscreen).
#include "Helpers.h"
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

int main(int argc, char **argv) {
    QGuiApplication application(argc, argv);
    return Testing::runAll();
}
