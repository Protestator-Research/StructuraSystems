//
// Created by Moritz Herzog on 07.10.26.
//

#include "SysMLHighlighter.h"
#include "LanguageKeywords.h"

#include <algorithm>
#include <functional>
#include <utility>

#include <QColor>
#include <QFont>
#include <QList>
#include <QMetaObject>
#include <QSet>
#include <QStringList>
#include <QSyntaxHighlighter>
#include <QTextBlock>
#include <QTextCharFormat>
#include <QTextDocument>

namespace StructuraSystems::Client {
    namespace {
        enum BlockState {
            Normal = 0,
            InComment = 1,
            InDocComment = 2
        };

        bool isIdentifierStart(const QChar c) { return c.isLetter() || c == '_'; }
        bool isIdentifierPart(const QChar c) { return c.isLetterOrNumber() || c == '_'; }
    }

    /**
     * Does the actual work, lives as child of the QTextDocument.
     */
    class SysMLSyntaxHighlighter : public QSyntaxHighlighter {
    public:
        struct ProblemMark {
            int Start = 0;
            int Length = 0;
            int Severity = 0;
            QString Message;

            bool operator==(const ProblemMark &) const = default;
        };

        explicit SysMLSyntaxHighlighter(QTextDocument *document) : QSyntaxHighlighter(document) {
            applyColors();
            // Connected after QSyntaxHighlighter itself: the changed block is already formatted with the old positions when
            // followChange runs, so it is highlighted again afterwards.
            connect(document, &QTextDocument::contentsChange, this,
                    [this](int position, int, int) { followChange(position); });
        }

        /** Called when the marked lines may have changed. */
        void setLinesChangedCallback(std::function<void()> callback) {
            LinesChanged = std::move(callback);
        }

        void setProblems(QList<ProblemMark> marks) {
            const QString text = document()->toPlainText();
            marks.removeIf([&text](const ProblemMark &mark) {
                return mark.Severity < 2 || mark.Start < 0 || mark.Length <= 0 || mark.Start + mark.Length > text.size();
            });
            // Errors last, so their underline wins where marks overlap.
            std::stable_sort(marks.begin(), marks.end(),
                             [](const ProblemMark &a, const ProblemMark &b) { return a.Severity < b.Severity; });
            Snapshot = text;
            if (marks == Marks)
                return;
            Marks = std::move(marks);
            rehighlight();
            notifyLines();
        }

        void setProblemColors(const QColor &error, const QColor &warning) {
            if (ErrorColor == error && WarningColor == warning)
                return;
            ErrorColor = error;
            WarningColor = warning;
            if (!Marks.isEmpty())
                rehighlight();
        }

        [[nodiscard]] QVariantMap problemLines() const {
            QVariantMap lines;
            for (const auto &mark : Marks) {   // sorted by severity: the highest one of a line stays
                const QTextBlock block = document()->findBlock(mark.Start);
                if (block.isValid())
                    lines.insert(QString::number(block.blockNumber()), mark.Severity);
            }
            return lines;
        }

        [[nodiscard]] QString problemAt(int position) const {
            QStringList messages;
            for (auto it = Marks.crbegin(); it != Marks.crend(); ++it) {
                if (position >= it->Start && position < it->Start + it->Length && !messages.contains(it->Message))
                    messages.append(it->Message);
            }
            return messages.join(QLatin1Char('\n'));
        }

        void setDark(bool dark) {
            if (Dark == dark)
                return;
            Dark = dark;
            applyColors();
            rehighlight();
        }

        void setLanguage(const QString &language) {
            const QSet<QString> *keywords = language == "KerML" ? &kermlKeywords() : &sysmlKeywords();
            if (Keywords == keywords)
                return;
            Keywords = keywords;
            rehighlight();
        }

        void setSyntaxEnabled(bool enabled) {
            if (SyntaxEnabled == enabled)
                return;
            SyntaxEnabled = enabled;
            rehighlight();
        }

        /** @param ranges (start, length) in the text document */
        void setSearch(QList<std::pair<int, int>> ranges, int currentStart) {
            std::sort(ranges.begin(), ranges.end());
            if (Ranges == ranges && CurrentStart == currentStart)
                return;
            Ranges = std::move(ranges);
            CurrentStart = currentStart;
            rehighlight();
        }

        void setSearchColors(const QColor &match, const QColor &current, const QColor &currentText) {
            if (MatchColor == match && CurrentColor == current && CurrentTextColor == currentText)
                return;
            MatchColor = match;
            CurrentColor = current;
            CurrentTextColor = currentText;
            if (!Ranges.isEmpty())
                rehighlight();
        }

    protected:
        void highlightBlock(const QString &text) override {
            if (SyntaxEnabled)
                highlightSyntax(text);
            else
                setCurrentBlockState(Normal);
            markSearchHits(text);
            markProblems(text);
        }

    private:
        /** Adds the wavy underlines of errors and warnings to the formats of the block. */
        void markProblems(const QString &text) {
            const int blockStart = currentBlock().position();
            const int blockEnd = blockStart + int(text.length());
            for (const auto &mark : std::as_const(Marks)) {
                const int from = qMax(mark.Start, blockStart);
                const int to = qMin(mark.Start + mark.Length, blockEnd);
                for (int i = from; i < to; ++i) {
                    QTextCharFormat merged = format(i - blockStart);
                    merged.setUnderlineStyle(QTextCharFormat::WaveUnderline);
                    merged.setUnderlineColor(mark.Severity >= 3 ? ErrorColor : WarningColor);
                    setFormat(i - blockStart, 1, merged);
                }
            }
        }

        /**
         * Moves the marks behind a change of the text with it and drops those the change touched. The changed range is taken from
         * the texts themselves: contentsChange is also emitted for changes of formats and may report more than what changed.
         */
        void followChange(int position) {
            if (Marks.isEmpty())
                return;
            const QString text = document()->toPlainText();
            if (text == Snapshot)
                return;
            const int oldLength = int(Snapshot.size());
            const int newLength = int(text.size());
            const int shortest = qMin(oldLength, newLength);
            int prefix = 0;
            while (prefix < shortest && Snapshot.at(prefix) == text.at(prefix))
                ++prefix;
            int suffix = 0;
            while (suffix < shortest && Snapshot.at(oldLength - 1 - suffix) == text.at(newLength - 1 - suffix))
                ++suffix;
            // In a run of equal characters several ranges explain the change: take the one the document reports.
            if (prefix + suffix > shortest) {
                prefix = qBound(shortest - suffix, position, prefix);
                suffix = shortest - prefix;
            }
            const int changedEnd = oldLength - suffix;

            QList<ProblemMark> kept;
            for (ProblemMark mark : std::as_const(Marks)) {
                if (mark.Start + mark.Length > prefix) {
                    if (mark.Start < changedEnd)
                        continue;
                    mark.Start += newLength - oldLength;
                }
                kept.append(std::move(mark));
            }
            Marks = std::move(kept);
            Snapshot = text;
            scheduleRehighlight();
        }

        /** Not from within contentsChange: highlighting changes the layout of the document that is just being edited. */
        void scheduleRehighlight() {
            if (RehighlightPending)
                return;
            RehighlightPending = true;
            QMetaObject::invokeMethod(this, [this] {
                RehighlightPending = false;
                rehighlight();
                notifyLines();
            }, Qt::QueuedConnection);
        }

        void notifyLines() const {
            if (LinesChanged)
                LinesChanged();
        }

        /** Puts the background of the search hits on top of the syntax formats of the block. */
        void markSearchHits(const QString &text) {
            if (Ranges.isEmpty())
                return;
            const int blockStart = currentBlock().position();
            const int blockEnd = blockStart + int(text.length());
            // The ranges are sorted and do not overlap: skip those that end before the block.
            auto it = std::partition_point(Ranges.begin(), Ranges.end(), [blockStart](const std::pair<int, int> &range) {
                return range.first + range.second <= blockStart;
            });
            for (; it != Ranges.end() && it->first < blockEnd; ++it) {
                const int from = qMax(it->first, blockStart);
                const int to = qMin(it->first + it->second, blockEnd);
                const bool current = it->first == CurrentStart;
                for (int i = from; i < to; ++i) {
                    QTextCharFormat merged = format(i - blockStart);
                    merged.setBackground(current ? CurrentColor : MatchColor);
                    if (current && CurrentTextColor.isValid())
                        merged.setForeground(CurrentTextColor);
                    setFormat(i - blockStart, 1, merged);
                }
            }
        }

        void highlightSyntax(const QString &text) {
            int pos = 0;
            const int length = text.length();
            bool lastWasDoc = false;
            int state = previousBlockState();

            if (state == InComment || state == InDocComment) {
                const int end = text.indexOf("*/");
                const auto &format = state == InDocComment ? DocFormat : CommentFormat;
                if (end < 0) {
                    setFormat(0, length, format);
                    setCurrentBlockState(state);
                    return;
                }
                setFormat(0, end + 2, format);
                pos = end + 2;
            }
            setCurrentBlockState(Normal);

            while (pos < length) {
                const QChar c = text.at(pos);
                if (c.isSpace()) {
                    ++pos;
                    continue;
                }

                // Comments
                if (c == '/' && pos + 1 < length && text.at(pos + 1) == '/') {
                    setFormat(pos, length - pos, CommentFormat);
                    return;
                }
                if (c == '/' && pos + 1 < length && text.at(pos + 1) == '*') {
                    const bool isDoc = lastWasDoc;
                    const auto &format = isDoc ? DocFormat : CommentFormat;
                    const int end = text.indexOf("*/", pos + 2);
                    if (end < 0) {
                        setFormat(pos, length - pos, format);
                        setCurrentBlockState(isDoc ? InDocComment : InComment);
                        return;
                    }
                    setFormat(pos, end + 2 - pos, format);
                    pos = end + 2;
                    lastWasDoc = false;
                    continue;
                }

                // Strings and unrestricted names
                if (c == '"' || c == '\'') {
                    int end = pos + 1;
                    while (end < length && text.at(end) != c) {
                        if (text.at(end) == '\\')
                            ++end;
                        ++end;
                    }
                    const int stop = qMin(end + 1, length);
                    setFormat(pos, stop - pos, c == '"' ? StringFormat : NameFormat);
                    pos = stop;
                    lastWasDoc = false;
                    continue;
                }

                // Numbers
                if (c.isDigit()) {
                    int end = pos + 1;
                    while (end < length && (text.at(end).isLetterOrNumber() || text.at(end) == '.' || text.at(end) == '_'))
                        ++end;
                    setFormat(pos, end - pos, NumberFormat);
                    pos = end;
                    lastWasDoc = false;
                    continue;
                }

                // Operators that carry meaning in SysMLv2
                if (c == ':') {
                    int len = 1;
                    if (text.mid(pos, 3) == ":>>")
                        len = 3;
                    else if (text.mid(pos, 2) == ":>" || text.mid(pos, 2) == "::")
                        len = 2;
                    setFormat(pos, len, OperatorFormat);
                    pos += len;
                    lastWasDoc = false;
                    continue;
                }

                // Words
                if (isIdentifierStart(c)) {
                    int end = pos + 1;
                    while (end < length && isIdentifierPart(text.at(end)))
                        ++end;
                    const QString word = text.mid(pos, end - pos);
                    if (Keywords->contains(word)) {
                        setFormat(pos, end - pos, KeywordFormat);
                        lastWasDoc = word == "doc" || word == "comment";
                    } else {
                        if (word.at(0).isUpper())
                            setFormat(pos, end - pos, TypeFormat);
                        lastWasDoc = false;
                    }
                    pos = end;
                    continue;
                }

                if (QStringLiteral("=<>!&|+-*/%^~@#?").contains(c))
                    setFormat(pos, 1, OperatorFormat);
                lastWasDoc = false;
                ++pos;
            }
        }

        static QTextCharFormat make(const QColor &color, bool bold = false, bool italic = false) {
            QTextCharFormat format;
            format.setForeground(color);
            if (bold)
                format.setFontWeight(QFont::DemiBold);
            format.setFontItalic(italic);
            return format;
        }

        void applyColors() {
            if (Dark) {
                KeywordFormat = make(QColor("#c792ea"), true);
                TypeFormat = make(QColor("#4dd0c4"));
                StringFormat = make(QColor("#c3e88d"));
                NameFormat = make(QColor("#f2c98a"));
                NumberFormat = make(QColor("#f78c6c"));
                CommentFormat = make(QColor("#7f8aa0"), false, true);
                DocFormat = make(QColor("#82aaff"), false, true);
                OperatorFormat = make(QColor("#89ddff"), true);
            } else {
                KeywordFormat = make(QColor("#7b2cbf"), true);
                TypeFormat = make(QColor("#00796b"));
                StringFormat = make(QColor("#2e7d32"));
                NameFormat = make(QColor("#8a5a00"));
                NumberFormat = make(QColor("#c2410c"));
                CommentFormat = make(QColor("#6b7280"), false, true);
                DocFormat = make(QColor("#1d4ed8"), false, true);
                OperatorFormat = make(QColor("#0369a1"), true);
            }
        }

        bool Dark = false;
        bool SyntaxEnabled = true;
        const QSet<QString> *Keywords = &sysmlKeywords();
        QList<std::pair<int, int>> Ranges;
        int CurrentStart = -1;
        QColor MatchColor = QColor(255, 222, 170);
        QColor CurrentColor = QColor(255, 183, 77);
        QColor CurrentTextColor;
        QList<ProblemMark> Marks;
        QString Snapshot;   ///< The text the positions of Marks refer to
        bool RehighlightPending = false;
        QColor ErrorColor;
        QColor WarningColor;
        std::function<void()> LinesChanged;
        QTextCharFormat KeywordFormat;
        QTextCharFormat TypeFormat;
        QTextCharFormat StringFormat;
        QTextCharFormat NameFormat;
        QTextCharFormat NumberFormat;
        QTextCharFormat CommentFormat;
        QTextCharFormat DocFormat;
        QTextCharFormat OperatorFormat;
    };

    SysMLHighlighter::SysMLHighlighter(QObject *parent) : QObject(parent) {}

    SysMLHighlighter::~SysMLHighlighter() {
        delete Highlighter.data();
    }

    QQuickTextDocument *SysMLHighlighter::textDocument() const {
        return TextDocument;
    }

    void SysMLHighlighter::setTextDocument(QQuickTextDocument *textDocument) {
        if (TextDocument == textDocument)
            return;
        delete Highlighter.data();
        TextDocument = textDocument;
        if (TextDocument && TextDocument->textDocument()) {
            auto *highlighter = new SysMLSyntaxHighlighter(TextDocument->textDocument());
            highlighter->setDark(DarkTheme);
            highlighter->setLanguage(Language);
            highlighter->setSyntaxEnabled(HighlightSyntax);
            highlighter->setLinesChangedCallback([this] { emit problemLinesChanged(); });
            Highlighter = highlighter;
            applySearch();
            scheduleApplyProblems();
        }
        emit textDocumentChanged();
        emit problemLinesChanged();
    }

    bool SysMLHighlighter::darkTheme() const {
        return DarkTheme;
    }

    void SysMLHighlighter::setDarkTheme(bool darkTheme) {
        if (DarkTheme == darkTheme)
            return;
        DarkTheme = darkTheme;
        if (Highlighter)
            static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->setDark(darkTheme);
        emit darkThemeChanged();
    }

    QString SysMLHighlighter::language() const {
        return Language;
    }

    void SysMLHighlighter::setLanguage(const QString &language) {
        if (Language == language)
            return;
        Language = language;
        if (Highlighter)
            static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->setLanguage(language);
        emit languageChanged();
    }

    bool SysMLHighlighter::highlightSyntax() const {
        return HighlightSyntax;
    }

    void SysMLHighlighter::setHighlightSyntax(bool highlightSyntax) {
        if (HighlightSyntax == highlightSyntax)
            return;
        HighlightSyntax = highlightSyntax;
        if (Highlighter)
            static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->setSyntaxEnabled(highlightSyntax);
        emit highlightSyntaxChanged();
    }

    QVariantList SysMLHighlighter::searchRanges() const {
        return SearchRanges;
    }

    void SysMLHighlighter::setSearchRanges(const QVariantList &searchRanges) {
        if (SearchRanges == searchRanges)
            return;
        SearchRanges = searchRanges;
        scheduleApplySearch();
        emit searchRangesChanged();
    }

    int SysMLHighlighter::currentSearchStart() const {
        return CurrentSearchStart;
    }

    void SysMLHighlighter::setCurrentSearchStart(int currentSearchStart) {
        if (CurrentSearchStart == currentSearchStart)
            return;
        CurrentSearchStart = currentSearchStart;
        scheduleApplySearch();
        emit currentSearchStartChanged();
    }

    QColor SysMLHighlighter::searchColor() const {
        return SearchColor;
    }

    void SysMLHighlighter::setSearchColor(const QColor &color) {
        if (SearchColor == color)
            return;
        SearchColor = color;
        scheduleApplySearch();
        emit searchColorsChanged();
    }

    QColor SysMLHighlighter::currentSearchColor() const {
        return CurrentSearchColor;
    }

    void SysMLHighlighter::setCurrentSearchColor(const QColor &color) {
        if (CurrentSearchColor == color)
            return;
        CurrentSearchColor = color;
        scheduleApplySearch();
        emit searchColorsChanged();
    }

    QColor SysMLHighlighter::currentSearchTextColor() const {
        return CurrentSearchTextColor;
    }

    void SysMLHighlighter::setCurrentSearchTextColor(const QColor &color) {
        if (CurrentSearchTextColor == color)
            return;
        CurrentSearchTextColor = color;
        scheduleApplySearch();
        emit searchColorsChanged();
    }

    QVariantList SysMLHighlighter::problemMarks() const {
        return ProblemMarks;
    }

    void SysMLHighlighter::setProblemMarks(const QVariantList &problemMarks) {
        // Also applied for an unchanged value: editing may have moved or dropped marks in the meantime.
        scheduleApplyProblems();
        if (ProblemMarks == problemMarks)
            return;
        ProblemMarks = problemMarks;
        emit problemMarksChanged();
    }

    QColor SysMLHighlighter::errorColor() const {
        return ErrorColor;
    }

    void SysMLHighlighter::setErrorColor(const QColor &color) {
        if (ErrorColor == color)
            return;
        ErrorColor = color;
        applyProblemColors();
        emit problemColorsChanged();
    }

    QColor SysMLHighlighter::warningColor() const {
        return WarningColor;
    }

    void SysMLHighlighter::setWarningColor(const QColor &color) {
        if (WarningColor == color)
            return;
        WarningColor = color;
        applyProblemColors();
        emit problemColorsChanged();
    }

    QVariantMap SysMLHighlighter::problemLines() const {
        return Highlighter ? static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->problemLines() : QVariantMap();
    }

    QString SysMLHighlighter::problemAt(int position) const {
        return Highlighter ? static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->problemAt(position) : QString();
    }

    void SysMLHighlighter::applyProblemColors() {
        if (Highlighter)
            static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->setProblemColors(ErrorColor, WarningColor);
    }

    void SysMLHighlighter::scheduleApplyProblems() {
        if (ApplyProblemsPending)
            return;
        ApplyProblemsPending = true;
        QMetaObject::invokeMethod(this, [this] {
            ApplyProblemsPending = false;
            applyProblems();
        }, Qt::QueuedConnection);
    }

    void SysMLHighlighter::applyProblems() {
        if (!Highlighter)
            return;
        QList<SysMLSyntaxHighlighter::ProblemMark> marks;
        for (const QVariant &entry : std::as_const(ProblemMarks)) {
            const auto map = entry.toMap();
            marks.append({map.value(QStringLiteral("start")).toInt(), map.value(QStringLiteral("length")).toInt(),
                          map.value(QStringLiteral("severity")).toInt(), map.value(QStringLiteral("message")).toString()});
        }
        applyProblemColors();
        static_cast<SysMLSyntaxHighlighter *>(Highlighter.data())->setProblems(std::move(marks));
    }

    void SysMLHighlighter::scheduleApplySearch() {
        if (ApplySearchPending)
            return;
        ApplySearchPending = true;
        QMetaObject::invokeMethod(this, [this] {
            ApplySearchPending = false;
            applySearch();
        }, Qt::QueuedConnection);
    }

    void SysMLHighlighter::applySearch() {
        if (!Highlighter)
            return;
        QList<std::pair<int, int>> ranges;
        for (const QVariant &entry : std::as_const(SearchRanges)) {
            const auto map = entry.toMap();
            const int length = map.value(QStringLiteral("length")).toInt();
            if (length > 0)
                ranges.append({map.value(QStringLiteral("start")).toInt(), length});
        }
        auto *highlighter = static_cast<SysMLSyntaxHighlighter *>(Highlighter.data());
        highlighter->setSearchColors(SearchColor, CurrentSearchColor, CurrentSearchTextColor);
        highlighter->setSearch(std::move(ranges), CurrentSearchStart);
    }
}
