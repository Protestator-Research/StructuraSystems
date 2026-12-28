/**
 * Renders a sequence, class, state or entity relationship diagram or flowchart file to a PNG: mermaid-render in.mmd out.png [--dark]
 * Exit code 0 without errors, 2 if the diagram has errors (the image is still written), 1 if nothing could be done.
 */

#include "mermaid/Parser.h"
#include "mermaid/qt/GraphDiagramPainter.h"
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

namespace {
    /** Writes the layout to a PNG file. */
    template <class AnyLayout, class Painter>
    bool render(const AnyLayout &layout, const DiagramStyle &style, const QString &path, Painter paint) {
        // Very large diagrams are scaled down to a size QImage can hold.
        constexpr double largestSide = 16000;
        const double scale = std::min(1.0, largestSide / std::max({layout.Width, layout.Height, 1.0}));
        QImage image(std::max(1, static_cast<int>(std::ceil(layout.Width * scale))),
                     std::max(1, static_cast<int>(std::ceil(layout.Height * scale))),
                     QImage::Format_ARGB32_Premultiplied);
        if (image.isNull()) {
            std::fprintf(stderr, "The image is too large\n");
            return false;
        }
        image.fill(style.Background);
        {
            QPainter painter(&image);
            painter.scale(scale, scale);
            paint(painter, layout, style);
        }
        if (!image.save(path, "PNG")) {
            std::fprintf(stderr, "Cannot write %s\n", qPrintable(path));
            return false;
        }
        return true;
    }
}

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
    const AnyDiagram result =
            parseDiagram(std::string_view(content.constData(), static_cast<std::size_t>(content.size())));
    for (const Problem &problem : result.Problems) {
        std::fprintf(stderr, "%s:%d:%d: %s: %s\n", qPrintable(arguments[0]), problem.Line, problem.Column,
                     problem.Level == Severity::Error ? "error" : "warning", problem.Message.c_str());
    }

    const DiagramStyle style = dark ? DiagramStyle::dark() : DiagramStyle::light();
    const QtTextMeasurer measurer(style.Font);
    const auto graph = [](QPainter &painter, const auto &layout, const DiagramStyle &with) {
        GraphDiagramPainter::paint(painter, layout, with);
    };
    bool written = false;
    if (const Diagram *sequence = std::get_if<Diagram>(&result.Model)) {
        written = render(layoutSequenceDiagram(*sequence, measurer), style, arguments[1],
                         [](QPainter &painter, const Layout &layout, const DiagramStyle &with) {
                             SequencePainter::paint(painter, layout, with);
                         });
    } else if (const ClassDiagram *classes = std::get_if<ClassDiagram>(&result.Model)) {
        written = render(layoutClassDiagram(*classes, measurer), style, arguments[1], graph);
    } else if (const StateDiagram *states = std::get_if<StateDiagram>(&result.Model)) {
        written = render(layoutStateDiagram(*states, measurer), style, arguments[1], graph);
    } else if (const FlowDiagram *flowchart = std::get_if<FlowDiagram>(&result.Model)) {
        written = render(layoutFlowchart(*flowchart, measurer), style, arguments[1], graph);
    } else if (const ErDiagram *entities = std::get_if<ErDiagram>(&result.Model)) {
        written = render(layoutErDiagram(*entities, measurer), style, arguments[1], graph);
    } else {
        std::fprintf(stderr, "This type of diagram is not drawn: '%s'\n",
                     detectDiagramType(std::string_view(content.constData(),
                                                        static_cast<std::size_t>(content.size()))).c_str());
    }
    if (!written) return 1;
    return result.hasErrors() ? 2 : 0;
}
