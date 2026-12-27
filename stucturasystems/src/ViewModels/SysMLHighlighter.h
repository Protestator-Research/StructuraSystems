//
// Created by Moritz Herzog on 07.10.26.
//

#ifndef STRUCTURASYSTEMS_SYSMLHIGHLIGHTER_H
#define STRUCTURASYSTEMS_SYSMLHIGHLIGHTER_H

#include <QColor>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <QQuickTextDocument>
#include <QSyntaxHighlighter>
#include <QtQml/qqmlregistration.h>

namespace StructuraSystems::Client {
    /**
     * QML facing syntax highlighter for SysMLv2 and KerML text. Attach it to the textDocument of a TextEdit/TextArea.
     * It also marks the hits of a search (a background colour on top of the syntax colours), see searchRanges, and underlines
     * the places of errors and warnings, see problemMarks.
     */
    class SysMLHighlighter : public QObject {
        Q_OBJECT
        QML_ELEMENT
        Q_PROPERTY(QQuickTextDocument *textDocument READ textDocument WRITE setTextDocument NOTIFY textDocumentChanged)
        Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY darkThemeChanged)
        Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
        /** False: only the hits of the search are marked, the text gets no syntax colours (text that is not code). */
        Q_PROPERTY(bool highlightSyntax READ highlightSyntax WRITE setHighlightSyntax NOTIFY highlightSyntaxChanged)
        /** The hits of a search as list of {start, length}, positions in the text document. */
        Q_PROPERTY(QVariantList searchRanges READ searchRanges WRITE setSearchRanges NOTIFY searchRangesChanged)
        /** Start of the hit in searchRanges that is the current one (marked stronger), -1 for none. */
        Q_PROPERTY(int currentSearchStart READ currentSearchStart WRITE setCurrentSearchStart NOTIFY currentSearchStartChanged)
        /** Background of the hits, of the current hit, and the text colour of the current hit. */
        Q_PROPERTY(QColor searchColor READ searchColor WRITE setSearchColor NOTIFY searchColorsChanged)
        Q_PROPERTY(QColor currentSearchColor READ currentSearchColor WRITE setCurrentSearchColor NOTIFY searchColorsChanged)
        Q_PROPERTY(QColor currentSearchTextColor READ currentSearchTextColor WRITE setCurrentSearchTextColor NOTIFY searchColorsChanged)
        /**
         * Errors and warnings as list of {start, length, severity, message}, positions in the text document. While the text is
         * edited the marks behind a change move with their text and the marks that are touched are dropped; setting the property
         * (also to the same value) restores them.
         */
        Q_PROPERTY(QVariantList problemMarks READ problemMarks WRITE setProblemMarks NOTIFY problemMarksChanged)
        /** Colours of the underlines of errors (severity 3) and warnings (severity 2). */
        Q_PROPERTY(QColor errorColor READ errorColor WRITE setErrorColor NOTIFY problemColorsChanged)
        Q_PROPERTY(QColor warningColor READ warningColor WRITE setWarningColor NOTIFY problemColorsChanged)
        /** The lines that are marked right now: line index (from 0) to the highest severity in it. */
        Q_PROPERTY(QVariantMap problemLines READ problemLines NOTIFY problemLinesChanged)
    public:
        explicit SysMLHighlighter(QObject *parent = nullptr);
        ~SysMLHighlighter() override;

        [[nodiscard]] QQuickTextDocument *textDocument() const;
        void setTextDocument(QQuickTextDocument *textDocument);

        [[nodiscard]] bool darkTheme() const;
        void setDarkTheme(bool darkTheme);

        [[nodiscard]] QString language() const;
        void setLanguage(const QString &language);

        [[nodiscard]] bool highlightSyntax() const;
        void setHighlightSyntax(bool highlightSyntax);

        [[nodiscard]] QVariantList searchRanges() const;
        void setSearchRanges(const QVariantList &searchRanges);

        [[nodiscard]] int currentSearchStart() const;
        void setCurrentSearchStart(int currentSearchStart);

        [[nodiscard]] QColor searchColor() const;
        void setSearchColor(const QColor &color);
        [[nodiscard]] QColor currentSearchColor() const;
        void setCurrentSearchColor(const QColor &color);
        [[nodiscard]] QColor currentSearchTextColor() const;
        void setCurrentSearchTextColor(const QColor &color);

        [[nodiscard]] QVariantList problemMarks() const;
        void setProblemMarks(const QVariantList &problemMarks);
        [[nodiscard]] QColor errorColor() const;
        void setErrorColor(const QColor &color);
        [[nodiscard]] QColor warningColor() const;
        void setWarningColor(const QColor &color);
        [[nodiscard]] QVariantMap problemLines() const;
        /** The messages of the marks at the character @p position (errors first), empty if there is none. */
        Q_INVOKABLE [[nodiscard]] QString problemAt(int position) const;

    signals:
        void textDocumentChanged();
        void darkThemeChanged();
        void languageChanged();
        void highlightSyntaxChanged();
        void searchRangesChanged();
        void currentSearchStartChanged();
        void searchColorsChanged();
        void problemMarksChanged();
        void problemColorsChanged();
        void problemLinesChanged();

    private:
        /** Passes the search state to the highlighter of the text document. */
        void applySearch();
        /**
         * Passes the search state on once the current round of property changes is done: the ranges and the current start usually
         * change together, and every change of the highlighter formats the whole text again.
         */
        void scheduleApplySearch();
        /** Passes the marks and their colours to the highlighter of the text document. */
        void applyProblems();
        /** Like scheduleApplySearch; a text that is set together with the marks is in the document by then. */
        void scheduleApplyProblems();
        void applyProblemColors();

        QPointer<QQuickTextDocument> TextDocument;
        QPointer<QSyntaxHighlighter> Highlighter;
        bool DarkTheme = false;
        QString Language;
        bool HighlightSyntax = true;
        bool ApplySearchPending = false;
        QVariantList SearchRanges;
        int CurrentSearchStart = -1;
        QColor SearchColor = QColor(255, 222, 170);
        QColor CurrentSearchColor = QColor(255, 183, 77);
        QColor CurrentSearchTextColor;
        bool ApplyProblemsPending = false;
        QVariantList ProblemMarks;
        QColor ErrorColor = QColor(186, 26, 26);
        QColor WarningColor = QColor(224, 168, 0);
    };
}

#endif //STRUCTURASYSTEMS_SYSMLHIGHLIGHTER_H
