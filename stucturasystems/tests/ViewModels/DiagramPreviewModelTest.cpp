//
// DiagramPreviewModel: read-only diagram of one text block.
//

#include "../TestFramework.h"
#include "QtPrinting.h"

#include <DiagramPreviewModel.h>

#include <Diagram/Conversion/GeneratedBlockGuard.h>

using namespace StructuraSystems::Client;
using namespace StructuraSystems::Diagram;

TEST_CASE("Preview: shows the parts of a block including calculations") {
    DiagramPreviewModel preview;
    preview.setSource("part def ENGINE_LOAD {\n    #measurable attribute VariableA : Integer;\n"
                      "    function decodeEngineLoad { in feature varA : Integer; }\n}\n");
    preview.rebuild();
    CHECK_EQ(preview.elementCount(), 4); // part def, attribute, function and its parameter
    CHECK_EQ(preview.controller()->nodes()->count(), 1);
    CHECK_EQ(preview.hiddenCount(), 0);
    CHECK_EQ(DiagramNodeModel::entryCount(preview.controller()->nodes()->nodes().front(), "calcs"), 1);
}

TEST_CASE("Preview: the marker line of a generated block is not counted") {
    DiagramPreviewModel preview;
    preview.setSource(QString::fromStdString(GeneratedBlockGuard::wrap("part a;\npart b;\nconnect a to b;\n")));
    preview.rebuild();
    CHECK_EQ(preview.controller()->nodes()->count(), 2);
    CHECK_EQ(preview.controller()->edges()->count(), 1);
    CHECK_EQ(preview.hiddenCount(), 0);
}

TEST_CASE("Preview: KerML blocks and updates of the text") {
    DiagramPreviewModel preview;
    preview.setLanguage("KerML");
    preview.setSource("class Point { feature x : Real; }");
    preview.rebuild();
    CHECK_EQ(preview.controller()->nodes()->count(), 1);
    preview.setSource("class Point; class Line;");
    preview.rebuild();
    CHECK_EQ(preview.controller()->nodes()->count(), 2);
}

TEST_CASE("Preview: a block of the diagram editor shows the nodes where they were placed") {
    DiagramPreviewModel preview;
    preview.setSource(QString::fromStdString(
            GeneratedBlockGuard::wrap("part a;\npart b;\n", R"({"s":{"a":[400,300],"b":[40,500]}})")));
    preview.rebuild();
    CHECK(preview.controller()->nodeRect(preview.controller()->nodeAt(410, 310)).topLeft() == QPointF(400, 300));
    CHECK(preview.controller()->nodeRect(preview.controller()->nodeAt(50, 510)).topLeft() == QPointF(40, 500));
}

#include <QDir>
#include <QImage>
#include <QTemporaryDir>

TEST_CASE("Preview: the picture is kept as PNG and shown while the text is unchanged") {
    QTemporaryDir folder;
    CHECK(folder.isValid());
    DiagramPreviewModel preview;
    preview.setSource("part a;\npart b;\nconnect a to b;\n");
    preview.rebuild();
    preview.setImageFile(folder.filePath("model.sysml.diagram-2.png"));
    CHECK(!preview.imageCurrent("light")); // nothing stored yet
    QImage picture(40, 30, QImage::Format_ARGB32);
    picture.fill(Qt::white);
    CHECK(preview.saveImage(picture, "light"));
    CHECK(preview.imageCurrent("light"));
    CHECK(!preview.imageCurrent("dark")); // other colours: made again
    CHECK_EQ(preview.imageInfo().value("elementCount").toInt(), preview.elementCount());
    CHECK(preview.imageUrl() == QUrl::fromLocalFile(preview.imageFile()));
    // opened again: the text is not imported, the picture is shown
    DiagramPreviewModel reopened;
    reopened.setLive(false);
    reopened.setSource("part a;\npart b;\nconnect a to b;\n");
    reopened.setImageFile(preview.imageFile());
    CHECK(reopened.imageCurrent("light"));
    CHECK_EQ(reopened.elementCount(), 0);
    // the text changed (in the editor or by hand): the picture is out of date until it is made again
    reopened.setSource("part a;\npart b;\npart c;\n");
    CHECK(!reopened.imageCurrent("light"));
    CHECK(!reopened.saveImage(picture, "light")); // not imported yet: nothing to store
    reopened.setLive(true);
    reopened.rebuild();
    CHECK(reopened.saveImage(picture, "light"));
    CHECK(reopened.imageCurrent("light"));
}
