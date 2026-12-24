//
// Created by Moritz Herzog on 22.12.26.
//

#include "MarkdownCodeFont.h"

#include <QFontDatabase>
#include <QTextBlock>
#include <QTextDocument>

namespace StructuraSystems::Client {
    MarkdownCodeHighlighter::MarkdownCodeHighlighter(QTextDocument *document, const QString &fontFamily)
            : QSyntaxHighlighter(document), FontFamily(fontFamily),
              CodeFamilies(QFontDatabase::systemFont(QFontDatabase::FixedFont).families()) {
        CodeFamilies.append(QStringLiteral("monospace"));
    }

    void MarkdownCodeHighlighter::setFontFamily(const QString &fontFamily) {
        if (FontFamily == fontFamily)
            return;
        FontFamily = fontFamily;
        rehighlight();
    }

    void MarkdownCodeHighlighter::highlightBlock(const QString &) {
        if (FontFamily.isEmpty())
            return;
        QTextCharFormat codeFont;
        codeFont.setFontFamilies({FontFamily});
        const QTextBlock block = currentBlock();
        // The importer marks fenced and indented blocks; this does not depend on the platform having a fixed font.
        const bool codeBlock = block.blockFormat().hasProperty(QTextFormat::BlockCodeLanguage);
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment fragment = it.fragment();
            if (codeBlock || isCode(fragment.charFormat()))
                setFormat(fragment.position() - block.position(), fragment.length(), codeFont);
        }
    }

    bool MarkdownCodeHighlighter::isCode(const QTextCharFormat &format) const {
        // Inline code is marked as fixed pitch, HTML blocks such as <pre> only have the family.
        if (format.fontFixedPitch())
            return true;
        const QStringList families = format.fontFamilies().toStringList();
        for (const QString &family : families) {
            if (CodeFamilies.contains(family))
                return true;
        }
        return false;
    }

    MarkdownCodeFont::MarkdownCodeFont(QObject *parent) : QObject(parent) {}

    MarkdownCodeFont::~MarkdownCodeFont() {
        delete Highlighter.data();
    }

    QQuickTextDocument *MarkdownCodeFont::textDocument() const {
        return TextDocument;
    }

    void MarkdownCodeFont::setTextDocument(QQuickTextDocument *textDocument) {
        if (TextDocument == textDocument)
            return;
        delete Highlighter.data();
        TextDocument = textDocument;
        if (TextDocument && TextDocument->textDocument())
            Highlighter = new MarkdownCodeHighlighter(TextDocument->textDocument(), FontFamily);
        emit textDocumentChanged();
    }

    QString MarkdownCodeFont::fontFamily() const {
        return FontFamily;
    }

    void MarkdownCodeFont::setFontFamily(const QString &fontFamily) {
        if (FontFamily == fontFamily)
            return;
        FontFamily = fontFamily;
        if (Highlighter)
            Highlighter->setFontFamily(fontFamily);
        emit fontFamilyChanged();
    }
}
