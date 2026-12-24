//
// Created by Moritz Herzog on 22.12.26.
//

#ifndef STRUCTURASYSTEMS_MARKDOWNCODEFONT_H
#define STRUCTURASYSTEMS_MARKDOWNCODEFONT_H

#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QQuickTextDocument>
#include <QSyntaxHighlighter>
#include <QtQml/qqmlregistration.h>

namespace StructuraSystems::Client {
    /**
     * Gives the code of a rendered Markdown document (inline code and code blocks) the given font family. Qt's Markdown
     * importer uses the fixed font of the system for them. Only the family of the layout changes, not the document
     * (content and undo history stay untouched).
     */
    class MarkdownCodeHighlighter : public QSyntaxHighlighter {
    public:
        MarkdownCodeHighlighter(QTextDocument *document, const QString &fontFamily);

        void setFontFamily(const QString &fontFamily);

    protected:
        void highlightBlock(const QString &text) override;

    private:
        [[nodiscard]] bool isCode(const QTextCharFormat &format) const;

        QString FontFamily;
        /** The families the Markdown and HTML importers give to code. */
        QStringList CodeFamilies;
    };

    /** QML facing wrapper of MarkdownCodeHighlighter. Attach it to the textDocument of a TextEdit showing Markdown. */
    class MarkdownCodeFont : public QObject {
        Q_OBJECT
        QML_ELEMENT
        Q_PROPERTY(QQuickTextDocument *textDocument READ textDocument WRITE setTextDocument NOTIFY textDocumentChanged)
        Q_PROPERTY(QString fontFamily READ fontFamily WRITE setFontFamily NOTIFY fontFamilyChanged)
    public:
        explicit MarkdownCodeFont(QObject *parent = nullptr);
        ~MarkdownCodeFont() override;

        [[nodiscard]] QQuickTextDocument *textDocument() const;
        void setTextDocument(QQuickTextDocument *textDocument);

        [[nodiscard]] QString fontFamily() const;
        void setFontFamily(const QString &fontFamily);

    signals:
        void textDocumentChanged();
        void fontFamilyChanged();

    private:
        QPointer<QQuickTextDocument> TextDocument;
        QPointer<MarkdownCodeHighlighter> Highlighter;
        QString FontFamily;
    };
}

#endif //STRUCTURASYSTEMS_MARKDOWNCODEFONT_H
