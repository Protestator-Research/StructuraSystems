/**
 * Renders a sequence diagram file to a PNG: mermaid-render in.mmd out.png [--dark]
 * Exit code 0 without errors, 2 if the diagram has errors (the image is still written), 1 if nothing could be done.
 */

#include "mermaid/Parser.h"
#include "mermaid/qt/QtTextMeasurer.h"
#include "mermaid/qt/SequencePainter.h"

#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QPainter>

#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace StructuraSystems::Mermaid;

int main(int argc, char **argv) {
    // Painting into an image needs no window system.
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
    QGuiApplication application(argc, argv);
    QStringList arguments = application.arguments().mid(1);
    const bool dark = arguments.removeAll(QStringLiteral("--dark")) > 0;
    if (arguments.size() != 2) {
        std::fprintf(stderr, "Usage: mermaid-render <in.mmd> <out.png> [--dark]\n");
        return 1;
    }
    QFile file(arguments[0]);
    if (!file.open(QIODevice::ReadOnly)) {
        std::fprintf(stderr, "Cannot read %s\n", qPrintable(arguments[0]));
        return 1;
    }
    const QByteArray content = file.readAll();
    const std::string_view text(content.constData(), static_cast<std::size_t>(content.size()));
    const std::string type = detectDiagramType(text);
    if (!type.empty() && type != "sequenceDiagram") {
        std::fprintf(stderr, "Only sequence diagrams are supported, this is '%s'\n", type.c_str());
        return 1;
    }
    const ParseResult result = parseSequenceDiagram(text);
    for (const Problem &problem : result.Problems) {
        std::fprintf(stderr, "%s:%d:%d: %s: %s\n", qPrintable(arguments[0]), problem.Line, problem.Column,
                     problem.Level == Severity::Error ? "error" : "warning", problem.Message.c_str());
    }

    const DiagramStyle style = dark ? DiagramStyle::dark() : DiagramStyle::light();
    const Layout layout = layoutSequenceDiagram(result.Diagram, QtTextMeasurer(style.Font));
    // Very large diagrams are scaled down to a size QImage can hold.
    constexpr double largestSide = 16000;
    const double scale = std::min(1.0, largestSide / std::max({layout.Width, layout.Height, 1.0}));
    QImage image(std::max(1, static_cast<int>(std::ceil(layout.Width * scale))),
                 std::max(1, static_cast<int>(std::ceil(layout.Height * scale))), QImage::Format_ARGB32_Premultiplied);
    if (image.isNull()) {
        std::fprintf(stderr, "The image is too large\n");
        return 1;
    }
    image.fill(style.Background);
    {
        QPainter painter(&image);
        painter.scale(scale, scale);
        SequencePainter::paint(painter, layout, style);
    }
    if (!image.save(arguments[1], "PNG")) {
        std::fprintf(stderr, "Cannot write %s\n", qPrintable(arguments[1]));
        return 1;
    }
    return result.hasErrors() ? 2 : 0;
}
