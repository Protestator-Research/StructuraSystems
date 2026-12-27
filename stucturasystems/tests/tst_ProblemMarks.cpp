// The places of errors and warnings in a code card: which range is marked for a line and column of the parser, the wavy
// underline in a TextEdit, and how the marks follow the text while it is edited.

#include <QtTest>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickTextDocument>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>

#include <memory>

#include "../src/ViewModels/ProblemMarks.h"
#include "../src/ViewModels/SysMLHighlighter.h"

using namespace StructuraSystems::Client;

namespace {
    Problem problem(int line, int column, int severity = 3, const QString &message = QStringLiteral("wrong")) {
        Problem result;
        result.Line = line;
        result.Column = column;
        result.Severity = severity;
        result.Message = message;
        return result;
    }

    QVariantMap mark(int start, int length, int severity = 3, const QString &message = QStringLiteral("wrong")) {
        return {{"start", start}, {"length", length}, {"severity", severity}, {"message", message}};
    }

    /** The text with a wavy underline of the given colour, in the order of the document. */
    QString underlined(const QTextDocument &document, const QColor &color) {
        QString result;
        for (QTextBlock block = document.begin(); block.isValid(); block = block.next()) {
            const auto formats = block.layout()->formats();
            for (int i = 0; i < block.text().size(); i++) {
                for (const auto &range : formats) {
                    if (i >= range.start && i < range.start + range.length &&
                        range.format.underlineStyle() == QTextCharFormat::WaveUnderline && range.format.underlineColor() == color) {
                        result += block.text().at(i);
                        break;
                    }
                }
            }
        }
        return result;
    }

    const QColor ErrorColor(Qt::red);
    const QColor WarningColor(Qt::yellow);
}

class ProblemMarksTest : public QObject {
    Q_OBJECT

    QQmlEngine engine;

    /** A TextEdit with a highlighter, as on the element cards. */
    std::unique_ptr<QObject> createEdit(const QString &text) {
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import Test
            TextEdit {
                id: edit
                textFormat: TextEdit.PlainText
                property alias highlighter: highlighter
                SysMLHighlighter { id: highlighter; textDocument: edit.textDocument; errorColor: "red"; warningColor: "yellow" }
            })", QUrl());
        std::unique_ptr<QObject> edit(component.create());
        if (!edit)
            qWarning() << component.errorString();
        else
            edit->setProperty("text", text);
        return edit;
    }

    static SysMLHighlighter *highlighterOf(const QObject &edit) {
        return edit.property("highlighter").value<SysMLHighlighter *>();
    }

    static const QTextDocument &documentOf(const QObject &edit) {
        return *edit.property("textDocument").value<QQuickTextDocument *>()->textDocument();
    }

    static void insert(QObject &edit, int position, const QString &text) {
        QVERIFY(QMetaObject::invokeMethod(&edit, "insert", Q_ARG(int, position), Q_ARG(QString, text)));
    }

    static void remove(QObject &edit, int start, int end) {
        QVERIFY(QMetaObject::invokeMethod(&edit, "remove", Q_ARG(int, start), Q_ARG(int, end)));
    }

private slots:
    void initTestCase() {
        qmlRegisterType<SysMLHighlighter>("Test", 1, 0, "SysMLHighlighter");
    }

    void ranges_data() {
        QTest::addColumn<QString>("body");
        QTest::addColumn<int>("line");
        QTest::addColumn<int>("column");
        QTest::addColumn<QString>("marked");   // empty: no mark

        const char32_t face = 0x1F600;
        const QString emoji = QString::fromUcs4(&face, 1);
        const QString umlauts = QString::fromUtf8("Gr\xc3\xb6\xc3\x9f" "e");
        QTest::newRow("word") << "part def Foo_1;" << 1 << 9 << "Foo_1";
        QTest::newRow("second line") << "a;\nbb cc;" << 2 << 3 << "cc";
        QTest::newRow("unrestricted name") << "part 'a \\' b' x" << 1 << 5 << "'a \\' b'";
        QTest::newRow("string") << "x = \"a b\";" << 1 << 4 << "\"a b\"";
        QTest::newRow("unterminated string") << "x = \"ab  \ny" << 1 << 4 << "\"ab";
        QTest::newRow("symbol") << "a :> b" << 1 << 2 << ":";
        QTest::newRow("emoji itself") << "a " + emoji << 1 << 2 << emoji;
        QTest::newRow("whitespace") << "part   x" << 1 << 5 << "t";
        QTest::newRow("end of text") << "part def A {" << 1 << 12 << "{";
        QTest::newRow("end after newline") << "part def A {\n\n" << 3 << 0 << "{";
        QTest::newRow("empty text") << "" << 1 << 0 << "";
        QTest::newRow("only whitespace") << "  \n " << 2 << 1 << "";
        QTest::newRow("CRLF") << "a;\r\nbb cc;\r\n" << 2 << 3 << "cc";
        QTest::newRow("CRLF line end") << "ab\r\ncd" << 1 << 3 << "b";
        QTest::newRow("lone CR is no line break") << "ab\rcd ef" << 1 << 6 << "ef";
        QTest::newRow("umlauts before") << QString::fromUtf8("\xc3\xa4\xc3\xb6 ") + umlauts << 1 << 3 << umlauts;
        QTest::newRow("emoji before") << "/*" + emoji + emoji + "*/ name" << 1 << 7 << "name";
        QTest::newRow("line unknown") << "abc" << -1 << 0 << "";
        QTest::newRow("column unknown") << "abc" << 1 << -1 << "";
        QTest::newRow("line too large") << "abc" << 2 << 0 << "";
        QTest::newRow("column too large") << "abc\ndef" << 1 << 4 << "";
    }

    void ranges() {
        QFETCH(QString, body);
        QFETCH(int, line);
        QFETCH(int, column);
        QFETCH(QString, marked);

        const QVariantList marks = computeProblemMarks(body, {problem(line, column)});
        if (marked.isEmpty()) {
            QVERIFY(marks.isEmpty());
            return;
        }
        QCOMPARE(marks.size(), qsizetype(1));
        const auto entry = marks.first().toMap();
        QString text = body;
        text.replace("\r\n", "\n").replace('\r', '\n');
        const int start = entry.value("start").toInt();
        QCOMPARE(text.mid(start, entry.value("length").toInt()), marked);
        QCOMPARE(entry.value("line").toInt(), int(text.left(start).count('\n')) + 1);
    }

    void severityAndMessage() {
        const auto marks = computeProblemMarks("ab", {problem(1, 0, 1), problem(1, 0, 2, "first\\nsecond\\r\\n")});
        QCOMPARE(marks.size(), qsizetype(1));
        QCOMPARE(marks.first().toMap().value("severity").toInt(), 2);
        QCOMPARE(marks.first().toMap().value("message").toString(), QString("first\nsecond"));
    }

    void underlinesWithColours() {
        const auto edit = createEdit("part def Foo;\nbar");
        QVERIFY(edit);
        auto *highlighter = highlighterOf(*edit);
        // The error wins where both overlap.
        highlighter->setProblemMarks({mark(9, 3, 3, "error"), mark(5, 7, 2, "warning"), mark(14, 3, 2)});
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("Foo"));
        QCOMPARE(underlined(documentOf(*edit), WarningColor), QString("def bar"));
        QCOMPARE(highlighter->problemLines(), (QVariantMap{{"0", 3}, {"1", 2}}));
        QCOMPARE(highlighter->problemAt(9), QString("error\nwarning"));
        QCOMPARE(highlighter->problemAt(5), QString("warning"));
        QCOMPARE(highlighter->problemAt(12), QString());

        highlighter->setProblemMarks({});
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString());
        QCOMPARE(underlined(documentOf(*edit), WarningColor), QString());
        QVERIFY(highlighter->problemLines().isEmpty());
    }

    // The marks refer to the normalized body; the TextEdit must count the line breaks the same way.
    void positionsInTextsWithCarriageReturns() {
        const QString body = QStringLiteral("a;\r\nb;\rcc dd");
        const auto edit = createEdit(body);
        QVERIFY(edit);
        highlighterOf(*edit)->setProblemMarks(computeProblemMarks(body, {problem(2, 6)}));
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("dd"));
    }

    void keepsSearchHitAndSyntax() {
        const auto edit = createEdit("part x");
        QVERIFY(edit);
        auto *highlighter = highlighterOf(*edit);
        highlighter->setSearchRanges({QVariantMap{{"start", 0}, {"length", 4}}});
        highlighter->setProblemMarks({mark(0, 4)});
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("part"));
        const auto formats = documentOf(*edit).firstBlock().layout()->formats();
        QVERIFY(!formats.isEmpty());
        QVERIFY(formats.first().format.hasProperty(QTextFormat::BackgroundBrush));
        QVERIFY(formats.first().format.hasProperty(QTextFormat::ForegroundBrush));
    }

    void followsTyping() {
        const auto edit = createEdit("aa bb\ncc");
        QVERIFY(edit);
        auto *highlighter = highlighterOf(*edit);
        const QVariantList marks{mark(3, 2), mark(6, 2, 2)};
        highlighter->setProblemMarks(marks);
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("bb"));

        // Before the marks, also a character equal to the following one: the marks move.
        insert(*edit, 0, "a\n");
        QCOMPARE(highlighter->problemLines(), (QVariantMap{{"1", 3}, {"2", 2}}));
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("bb"));
        QCOMPARE(underlined(documentOf(*edit), WarningColor), QString("cc"));
        QCOMPARE(highlighter->problemAt(5), QString("wrong"));

        // Inside a mark: it is dropped, the others stay.
        insert(*edit, 6, "x");
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString());
        QCOMPARE(underlined(documentOf(*edit), WarningColor), QString("cc"));

        remove(*edit, 0, 2);
        QCOMPARE(highlighter->problemLines(), (QVariantMap{{"1", 2}}));
        QTRY_COMPARE(underlined(documentOf(*edit), WarningColor), QString("cc"));

        // Setting the same marks again restores them for the original text.
        edit->setProperty("text", "aa bb\ncc");
        highlighter->setProblemMarks(marks);
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("bb"));
        QCOMPARE(underlined(documentOf(*edit), WarningColor), QString("cc"));
    }

    void replacedTextLosesMarks() {
        const auto edit = createEdit("one two");
        QVERIFY(edit);
        auto *highlighter = highlighterOf(*edit);
        highlighter->setProblemMarks({mark(4, 3)});
        QTRY_COMPARE(underlined(documentOf(*edit), ErrorColor), QString("two"));
        edit->setProperty("text", "something else entirely");
        QTRY_VERIFY(highlighter->problemLines().isEmpty());
        QCOMPARE(underlined(documentOf(*edit), ErrorColor), QString());
    }
};

QTEST_MAIN(ProblemMarksTest)
#include "tst_ProblemMarks.moc"
