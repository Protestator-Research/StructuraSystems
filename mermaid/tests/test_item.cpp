// The QML item.
#include "Helpers.h"
#include "mermaid/qt/DiagramItem.h"

#include <QGuiApplication>
#include <QImage>
#include <QMetaProperty>
#include <QPainter>
#include <QQmlComponent>
#include <QQmlEngine>

#include <memory>

using namespace Testing;

namespace {
    QImage paint(DiagramItem &item, int width, int height) {
        QImage image(width, height, QImage::Format_ARGB32);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        item.paint(&painter);
        return image;
    }
}

TEST(sourceSetsSizeAndProblems) {
    DiagramItem item;
    int changes = 0;
    QObject::connect(&item, &DiagramItem::sourceChanged, &item, [&]() { ++changes; });
    CHECK_EQ(item.implicitWidth(), 0.0);
    item.setSource("sequenceDiagram\nA->>B: hi\ndeactivate A\n");
    CHECK_EQ(changes, 1);
    CHECK(item.implicitWidth() > 100);
    CHECK(item.implicitHeight() > 100);
    CHECK_EQ(item.problems().size(), 1);
    const QVariantMap problem = item.problems().at(0).toMap();
    CHECK(problem.value("severity").toString() == "error");
    CHECK_EQ(problem.value("line").toInt(), 3);
    CHECK_EQ(problem.value("column").toInt(), 11);
    CHECK(!problem.value("message").toString().isEmpty());
    item.setSource("");
    CHECK_EQ(item.implicitWidth(), 0.0);
    CHECK(item.problems().isEmpty());
    paint(item, 10, 10);
}

TEST(styleProperties) {
    DiagramItem item;
    item.setSource("sequenceDiagram\nA->>B: hi\n");
    const int width = static_cast<int>(item.implicitWidth());
    const int height = static_cast<int>(item.implicitHeight());
    CHECK(paint(item, width, height).pixelColor(1, 1) == DiagramStyle::light().Background);
    item.setDark(true);
    CHECK(item.backgroundColor() == DiagramStyle::dark().Background);
    CHECK(paint(item, width, height).pixelColor(1, 1) == DiagramStyle::dark().Background);
    item.setBackgroundColor(QColor(10, 120, 10));
    CHECK(paint(item, width, height).pixelColor(1, 1) == QColor(10, 120, 10));
    item.setTextColor(Qt::red);
    CHECK(item.textColor() == QColor(Qt::red));
    QFont font = item.font();
    font.setPointSizeF(30);
    item.setFont(font);
    CHECK(item.implicitHeight() > height);
}

TEST(smallItemScalesDown) {
    DiagramItem item;
    item.setSource("sequenceDiagram\nA->>B: hi\n");
    const int half = static_cast<int>(item.implicitWidth() / 2);
    item.setWidth(half);
    item.setHeight(item.implicitHeight());
    const QImage image = paint(item, half * 2, static_cast<int>(item.implicitHeight()));
    CHECK(image.pixelColor(half - 4, 2) == DiagramStyle::light().Background);
    CHECK(image.pixelColor(half + 4, 2) == QColor(Qt::transparent));
}

TEST(usableFromQml) {
    DiagramItem::registerQmlType();
    QQmlEngine engine;
    QQmlComponent component(&engine);
    component.setData("import StructuraSystems.Mermaid 1.0\n"
                      "SequenceDiagram { dark: true; source: \"sequenceDiagram\\nA->>B: from QML\" }\n", QUrl());
    const std::unique_ptr<QObject> object(component.create());
    CHECK(object != nullptr);
    if (object == nullptr) {
        std::cerr << component.errorString().toStdString() << std::endl;
        return;
    }
    CHECK(object->property("implicitWidth").toDouble() > 100);
    CHECK(object->property("problems").toList().isEmpty());
}

namespace {
    struct ColorProperty {
        const char *Name;
        QColor DiagramStyle::*Field;
    };

    const ColorProperty ColorProperties[] = {
        {"backgroundColor", &DiagramStyle::Background}, {"textColor", &DiagramStyle::MessageText},
        {"lineColor", &DiagramStyle::Line}, {"participantColor", &DiagramStyle::ParticipantFill},
        {"participantBorderColor", &DiagramStyle::ParticipantBorder}, {"noteColor", &DiagramStyle::NoteFill}
    };

    QStringList warnings;

    void collectWarnings(QtMsgType type, const QMessageLogContext &, const QString &message) {
        if (type != QtDebugMsg && type != QtInfoMsg) warnings.append(message);
    }

    /** Creates a SequenceDiagram with the given members; the source comes last. */
    std::unique_ptr<QObject> create(QQmlEngine &engine, const QString &members) {
        DiagramItem::registerQmlType();
        QQmlComponent component(&engine);
        component.setData(QString("import StructuraSystems.Mermaid 1.0\nSequenceDiagram {\n%1\n"
                                  "source: \"sequenceDiagram\\nA->>B: x\"\n}\n").arg(members).toUtf8(), QUrl());
        std::unique_ptr<QObject> object(component.create());
        if (object == nullptr) {
            Testing::fail(__FILE__, __LINE__, component.errorString().toStdString());
        }
        return object;
    }

    void checkColor(const QObject &object, const ColorProperty &property, const QColor &expected, const char *when) {
        const auto actual = object.property(property.Name).value<QColor>();
        if (actual != expected) {
            Testing::fail(__FILE__, __LINE__, std::string(property.Name) + " " + when + " is "
                          + actual.name().toStdString() + ", expected " + expected.name().toStdString());
        }
    }

    /** light -> dark -> light with a bound colour, the colour declared before or after `dark`. */
    void checkBindings(bool colorFirst, const ColorProperty &property, const QString &night, const QString &day,
                       const QColor &nightColor, const QColor &dayColor) {
        QQmlEngine engine;
        const QString color = QString("%1: night ? %2 : %3").arg(property.Name, night, day);
        const QString dark = "dark: night";
        const auto object = create(engine, "property bool night: false\n" + (colorFirst ? color + "\n" + dark
                                                                                       : dark + "\n" + color));
        if (object == nullptr) return;
        checkColor(*object, property, dayColor, "at the start");
        object->setProperty("night", true);
        CHECK(object->property("dark").toBool());
        checkColor(*object, property, nightColor, "when dark");
        object->setProperty("night", false);
        CHECK(!object->property("dark").toBool());
        checkColor(*object, property, dayColor, "when light again");
    }
}

TEST(boundColorsSurviveThemeChangesInBothOrders) {
    warnings.clear();
    const auto previous = qInstallMessageHandler(collectWarnings);
    for (const ColorProperty &property : ColorProperties) {
        for (const bool colorFirst : {true, false}) {
            checkBindings(colorFirst, property, "\"#010203\"", "\"#ffeedd\"", QColor("#010203"), QColor("#ffeedd"));
            // The values are the theme defaults of the moment: they are still overrides.
            const QColor light = DiagramStyle::light().*property.Field;
            const QColor dark = DiagramStyle::dark().*property.Field;
            checkBindings(colorFirst, property, '"' + light.name() + '"', '"' + dark.name() + '"', light, dark);
            // `undefined` in one theme gives that theme's default.
            checkBindings(colorFirst, property, "undefined", "\"#ffeedd\"", dark, QColor("#ffeedd"));
            checkBindings(colorFirst, property, "\"#010203\"", "undefined", QColor("#010203"), light);
        }
    }
    qInstallMessageHandler(previous);
    CHECK_EQ(warnings.join("; ").toStdString(), std::string());
}

TEST(fixedColorsStayInBothOrders) {
    for (const ColorProperty &property : ColorProperties) {
        const QColor light = DiagramStyle::light().*property.Field;
        const QString color = QString("%1: \"%2\"").arg(property.Name, light.name());
        for (const QString &members : {color + "\ndark: night", "dark: night\n" + color}) {
            QQmlEngine engine;
            const auto object = create(engine, "property bool night: false\n" + members);
            if (object == nullptr) return;
            for (const bool night : {true, false, true}) {
                object->setProperty("night", night);
                checkColor(*object, property, light, night ? "when dark" : "when light");
            }
        }
    }
}

TEST(resetGoesBackToTheTheme) {
    for (const ColorProperty &property : ColorProperties) {
        DiagramItem item;
        const int index = item.metaObject()->indexOfProperty(property.Name);
        const QMetaProperty meta = item.metaObject()->property(index);
        CHECK(meta.isResettable() && meta.hasNotifySignal());
        item.setProperty(property.Name, QColor("#123456"));
        item.setDark(true);
        checkColor(item, property, QColor("#123456"), "set");
        CHECK(meta.reset(&item));
        checkColor(item, property, DiagramStyle::dark().*property.Field, "after reset");
        item.setDark(false);
        checkColor(item, property, DiagramStyle::light().*property.Field, "after reset and theme change");
        // Invalid colours are ignored.
        item.setProperty(property.Name, QColor());
        checkColor(item, property, DiagramStyle::light().*property.Field, "after an invalid colour");
    }
}

TEST(classAndStateDiagrams) {
    for (const char *source : {"classDiagram\nA <|-- B : extends\nA : +run() int\n",
                               "stateDiagram-v2\n[*] --> Idle\nstate Busy { [*] --> Working }\nIdle --> Busy : go\n"}) {
        DiagramItem item;
        item.setSource(source);
        CHECK(item.problems().isEmpty());
        CHECK(item.implicitWidth() > 50);
        CHECK(item.implicitHeight() > 50);
        const int width = static_cast<int>(item.implicitWidth());
        const int height = static_cast<int>(item.implicitHeight());
        CHECK(paint(item, width, height).pixelColor(1, 1) == DiagramStyle::light().Background);
        item.setDark(true);
        CHECK(paint(item, width, height).pixelColor(1, 1) == DiagramStyle::dark().Background);
        CHECK_EQ(item.implicitWidth(), static_cast<double>(item.implicitWidth()));
        QFont font = item.font();
        font.setPointSizeF(30);
        item.setFont(font);
        CHECK(item.implicitHeight() > height);
    }
}

TEST(changingTheSourceChangesTheKind) {
    DiagramItem item;
    item.setSource("classDiagram\nclass A\n");
    const double classWidth = item.implicitWidth();
    CHECK(classWidth > 0);
    CHECK(item.diagramLayout().Participants.empty());
    item.setSource("sequenceDiagram\nA->>B: hi\n");
    CHECK_EQ(item.diagramLayout().Participants.size(), 2u);
    item.setSource("flowchart LR\nA --> B\n");
    CHECK(item.implicitWidth() > item.implicitHeight());
    CHECK(item.problems().isEmpty());
    CHECK(item.diagramLayout().Participants.empty());
    paint(item, 100, 50);
    item.setSource("flowchart LR\nA[open --> B\n");
    CHECK_EQ(item.problems().size(), 1);
    item.setSource("erDiagram\ndirection LR\nA ||--o{ B : has\n");
    CHECK(item.implicitWidth() > item.implicitHeight());
    CHECK(item.problems().isEmpty());
    paint(item, 100, 50);
    item.setSource("erDiagram\nA ||--o{ B\n");
    CHECK_EQ(item.problems().size(), 1);
    item.setSource("gantt\ntitle x\n");
    CHECK_EQ(item.implicitWidth(), 0.0);
    CHECK(item.problems().isEmpty());
    paint(item, 10, 10);
}

TEST(hugeDiagramsAreLimited) {
    std::string source = "classDiagram\n";
    for (int i = 0; i < 300; ++i) source += "C" + std::to_string(i) + " <|-- C" + std::to_string(i + 1) + "\n";
    DiagramItem item;
    item.setSource(QString::fromStdString(source));
    CHECK(item.implicitHeight() <= DiagramItem::MaximumSide + 0.5);
    CHECK(item.implicitWidth() <= DiagramItem::MaximumSide + 0.5);
    CHECK(item.implicitHeight() > 1000);
}

TEST(resetColorsArePainted) {
    DiagramItem item;
    item.setSource("sequenceDiagram\nA->>B: hi\n");
    const int width = static_cast<int>(item.implicitWidth());
    const int height = static_cast<int>(item.implicitHeight());
    item.setBackgroundColor(QColor(10, 120, 10));
    item.setDark(true);
    CHECK(paint(item, width, height).pixelColor(1, 1) == QColor(10, 120, 10));
    item.resetBackgroundColor();
    CHECK(paint(item, width, height).pixelColor(1, 1) == DiagramStyle::dark().Background);
}

int main(int argc, char **argv) {
    QGuiApplication application(argc, argv);
    return Testing::runAll();
}
