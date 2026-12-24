// Code in rendered Markdown (inline, fenced, indented, ...) gets the requested code font, prose stays untouched. Checked is the
// requested family of the layout formats: the bundled fonts are not registered in the test.

#include <QtTest>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>

#include <memory>

#include "../src/ViewModels/MarkdownCodeFont.h"

using StructuraSystems::Client::MarkdownCodeFont;
using StructuraSystems::Client::MarkdownCodeHighlighter;

namespace {
    const QString CodeFamily = QStringLiteral("Test Mono");

    /** The text that is shown in the code font, one entry per block that has any. */
    QStringList codeTexts(const QTextDocument &document) {
        QStringList result;
        for (QTextBlock block = document.begin(); block.isValid(); block = block.next()) {
            QString code;
            const auto ranges = block.layout()->formats();
            for (const auto &range : ranges) {
                if (range.format.fontFamilies().toStringList() == QStringList{CodeFamily})
                    code += block.text().mid(range.start, range.length);
            }
            if (!code.isEmpty())
                result += code;
        }
        return result;
    }
}

class MarkdownCodeFontTest : public QObject {
    Q_OBJECT
private slots:
    void codeGetsTheFamily_data() {
        QTest::addColumn<QString>("markdown");
        QTest::addColumn<QStringList>("code");

        QTest::newRow("inline") << "Some `inline` prose" << QStringList{"inline"};
        QTest::newRow("heading") << "# Head `inline`" << QStringList{"inline"};
        QTest::newRow("table") << "| a | `cell` |\n|---|---|\n| 1 | 2 |" << QStringList{"cell"};
        QTest::newRow("fenced") << "Prose\n\n```\nfirst\n\nsecond\n```\n\nProse" << QStringList{"first", "second"};
        QTest::newRow("fenced with language") << "```cpp\nint x;\n```" << QStringList{"int x;"};
        QTest::newRow("indented") << "Prose\n\n    indented\n\nProse" << QStringList{"indented"};
        QTest::newRow("quoted") << "> prose\n>\n>     quoted" << QStringList{"quoted"};
        QTest::newRow("prose only") << "# Head\n\nProse **bold** *italic* [link](http://example.com)" << QStringList{};
    }

    void codeGetsTheFamily() {
        QFETCH(QString, markdown);
        QFETCH(QStringList, code);

        QTextDocument document;
        document.setMarkdown(markdown);
        MarkdownCodeHighlighter highlighter(&document, CodeFamily);
        highlighter.rehighlight();

        QCOMPARE(codeTexts(document), code);
    }

    // In a TextEdit, as on the element cards: a bare QTextDocument does not report the text of a second setMarkdown().
    void followsTheTextEdit() {
        qmlRegisterType<MarkdownCodeFont>("Test", 1, 0, "MarkdownCodeFont");
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import Test
            TextEdit {
                id: edit
                property string family
                property string body: "a `one` b"
                textFormat: TextEdit.MarkdownText
                text: body.length > 0 ? body : "Empty"
                MarkdownCodeFont { textDocument: edit.body.length > 0 ? edit.textDocument : null; fontFamily: edit.family }
            })", QUrl());
        const std::unique_ptr<QObject> edit(component.create());
        QVERIFY2(edit, qPrintable(component.errorString()));
        const QTextDocument &document = *edit->property("textDocument").value<QQuickTextDocument *>()->textDocument();
        QCOMPARE(codeTexts(document), QStringList{});

        edit->setProperty("family", CodeFamily);
        QTRY_COMPARE(codeTexts(document), QStringList{"one"});

        edit->setProperty("body", "```\ntwo\n```");
        QTRY_COMPARE(codeTexts(document), QStringList{"two"});
        // The document keeps the format of the importer.
        QVERIFY(document.begin().begin().fragment().charFormat().fontFamilies().toStringList() != QStringList{CodeFamily});

        edit->setProperty("body", "");
        edit->setProperty("body", "    three");
        QTRY_COMPARE(codeTexts(document), QStringList{"three"});
    }
};

QTEST_MAIN(MarkdownCodeFontTest)

#include "tst_MarkdownCodeFont.moc"
