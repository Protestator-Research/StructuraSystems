//
// Places of the parser problems in the text of a card, for the underlines in the code cards.
//

#include "ProblemMarks.h"
#include "DocumentSearch.h"

#include <QRegularExpression>
#include <QVariantMap>

namespace StructuraSystems::Client {
    namespace {
        /** Number of UTF-16 units of the code point that starts at @p pos. */
        qsizetype codePointLength(const QString &text, qsizetype pos) {
            return text.at(pos).isHighSurrogate() && pos + 1 < text.size() && text.at(pos + 1).isLowSurrogate() ? 2 : 1;
        }

        char32_t codePointAt(const QString &text, qsizetype pos) {
            return codePointLength(text, pos) == 2 ? QChar::surrogateToUcs4(text.at(pos), text.at(pos + 1))
                                                   : char32_t(text.at(pos).unicode());
        }

        bool isWordPart(char32_t c) { return QChar::isLetterOrNumber(c) || QChar::isMark(c) || c == U'_'; }

        /** Position in the text of an ANTLR line (from 1) and column (code points from 0), -1 if there is no such place. */
        qsizetype offsetOf(const QString &text, int line, int column) {
            if (line < 1 || column < 0)
                return -1;
            qsizetype pos = 0;
            for (int i = 1; i < line; i++) {
                const qsizetype newline = text.indexOf(u'\n', pos);
                if (newline < 0)
                    return -1;
                pos = newline + 1;
            }
            for (int i = 0; i < column; i++) {
                if (pos >= text.size() || text.at(pos) == u'\n')
                    return -1;
                pos += codePointLength(text, pos);
            }
            return pos;
        }

        /** Length of what starts at @p start, a visible character of the normalized text. */
        qsizetype markLength(const QString &text, qsizetype start) {
            const QChar first = text.at(start);
            if (first == u'\'' || first == u'"') {
                qsizetype end = start + 1;
                while (end < text.size() && text.at(end) != u'\n') {
                    if (text.at(end) == first)
                        return end + 1 - start;
                    if (text.at(end) == u'\\' && end + 1 < text.size() && text.at(end + 1) != u'\n')
                        ++end;
                    ++end;
                }
                // Not closed: the rest of the line.
                while (text.at(end - 1).isSpace())
                    --end;
                return end - start;
            }
            qsizetype end = start;
            while (end < text.size() && isWordPart(codePointAt(text, end)))
                end += codePointLength(text, end);
            return end > start ? end - start : codePointLength(text, start);
        }

        /** Parsers may deliver line breaks as the two characters "\n", as in the problem list. */
        QString displayMessage(QString message) {
            static const QRegularExpression escapedBreak(QStringLiteral(R"(\\r\\n|\\n|\\r)"));
            message.replace(escapedBreak, QStringLiteral("\n"));
            return normalizedBody(message).trimmed();
        }
    }

    QVariantList computeProblemMarks(const QString &body, const QList<Problem> &problems) {
        QVariantList marks;
        const QString text = normalizedBody(body);
        for (const auto &problem : problems) {
            if (problem.Severity < 2)
                continue;
            qsizetype offset = offsetOf(body, problem.Line, problem.Column);
            if (offset < 0)
                continue;
            // Between the two characters of a CRLF is still the end of its line.
            if (offset > 0 && offset < body.size() && body.at(offset) == u'\n' && body.at(offset - 1) == u'\r')
                --offset;
            qsizetype start = normalizedBody(body.left(offset)).size();
            qsizetype length = 0;
            if (start >= text.size() || text.at(start).isSpace()) {
                start = qMin(start, text.size()) - 1;
                while (start >= 0 && text.at(start).isSpace())
                    --start;
                if (start < 0)
                    continue;
                if (start > 0 && text.at(start).isLowSurrogate() && text.at(start - 1).isHighSurrogate())
                    --start;
                length = codePointLength(text, start);
            } else {
                length = markLength(text, start);
            }
            marks.append(QVariantMap{{"start", int(start)}, {"length", int(length)},
                                     {"line", int(QStringView(text).left(start).count(u'\n')) + 1},
                                     {"severity", problem.Severity}, {"message", displayMessage(problem.Message)}});
        }
        return marks;
    }
}
