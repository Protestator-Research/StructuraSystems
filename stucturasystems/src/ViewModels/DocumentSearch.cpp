//
// Plain text search of a document, see DocumentSearch.h.
//

#include "DocumentSearch.h"

namespace StructuraSystems::Client {
    namespace {
        /** Longest preview of a text hit. Longer lines are shortened around the hit. */
        constexpr int MaxPreviewLength = 120;
        /** Characters of the line that are kept in front of the hit when the line is shortened. */
        constexpr int PreviewLeadLength = 30;

        /** Letters, digits, underscores and combining marks (the accent of a decomposed "e + accent" belongs to its letter). */
        bool isWordCodePoint(char32_t c) {
            return c == U'_' || QChar::isLetterOrNumber(c) || QChar::isMark(c);
        }

        /** The code point that ends right before @p pos (a surrogate pair counts as one). */
        char32_t codePointBefore(const QString &text, int pos) {
            const QChar last = text.at(pos - 1);
            if (last.isLowSurrogate() && pos >= 2 && text.at(pos - 2).isHighSurrogate())
                return QChar::surrogateToUcs4(text.at(pos - 2), last);
            return last.unicode();
        }

        /** The code point that starts at @p pos. */
        char32_t codePointAt(const QString &text, int pos) {
            const QChar first = text.at(pos);
            if (first.isHighSurrogate() && pos + 1 < text.size() && text.at(pos + 1).isLowSurrogate())
                return QChar::surrogateToUcs4(first, text.at(pos + 1));
            return first.unicode();
        }

        /** Position of the first occurrence at or after @p from, -1 if there is none. */
        int findNext(const QString &text, const QString &query, int from, const SearchOptions &options) {
            const auto sensitivity = options.CaseSensitive ? Qt::CaseSensitive : Qt::CaseInsensitive;
            while (from <= text.size() - query.size()) {
                const int pos = int(text.indexOf(query, from, sensitivity));
                if (pos < 0)
                    return -1;
                if (!options.WholeWords)
                    return pos;
                const int end = pos + int(query.size());
                const bool startOk = pos == 0 || !isWordCodePoint(codePointBefore(text, pos));
                const bool endOk = end >= text.size() || !isWordCodePoint(codePointAt(text, end));
                if (startOk && endOk)
                    return pos;
                from = pos + 1;
            }
            return -1;
        }
    }

    QString normalizedBody(const QString &body) {
        if (!body.contains(QLatin1Char('\r')))
            return body;
        QString result = body;
        result.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
        result.replace(QLatin1Char('\r'), QLatin1Char('\n'));
        return result;
    }

    QString textPreview(const QString &body, int start, int length) {
        if (start < 0 || start > body.size())
            return {};
        int lineStart = start > 0 ? int(body.lastIndexOf(QLatin1Char('\n'), start - 1)) + 1 : 0;
        int lineEnd = int(body.indexOf(QLatin1Char('\n'), start));
        if (lineEnd < 0)
            lineEnd = int(body.size());
        // The hit may contain line breaks, the preview shows only its first line.
        const int hitEnd = qMin(start + length, lineEnd);
        while (lineStart < start && body.at(lineStart).isSpace())
            ++lineStart;
        while (lineEnd > hitEnd && body.at(lineEnd - 1).isSpace())
            --lineEnd;

        int from = lineStart;
        int to = lineEnd;
        if (to - from > MaxPreviewLength) {
            from = qMax(lineStart, start - PreviewLeadLength);
            to = qMin(lineEnd, from + MaxPreviewLength);
            // A very long hit still starts in the preview.
            if (to < hitEnd && to - from < MaxPreviewLength)
                to = hitEnd;
        }
        QString preview = body.mid(from, to - from);
        if (from > lineStart)
            preview.prepend(QChar(0x2026));
        if (to < lineEnd)
            preview.append(QChar(0x2026));
        return preview;
    }

    QList<SearchHit> searchText(int row, const QString &body, const QString &query, const SearchOptions &options) {
        QList<SearchHit> hits;
        if (query.isEmpty() || body.isEmpty())
            return hits;

        int line = 1;
        int linePosition = 0;   // The position up to which the line breaks are counted; each character is looked at once
        int from = 0;
        while (true) {
            const int pos = findNext(body, query, from, options);
            if (pos < 0)
                break;
            for (; linePosition < pos; ++linePosition) {
                if (body.at(linePosition) == QLatin1Char('\n'))
                    ++line;
            }
            SearchHit hit;
            hit.Row = row;
            hit.HitKind = SearchHit::Text;
            hit.Start = pos;
            hit.Length = int(query.size());
            hit.Line = line;
            hits.append(hit);
            from = pos + hit.Length;
        }
        return hits;
    }

    QList<SearchHit> searchElements(int row, const QList<ElementTreeNode> &nodes, const QString &query, const SearchOptions &options) {
        QList<SearchHit> hits;
        if (query.isEmpty())
            return hits;

        for (int i = 0; i < nodes.size(); ++i) {
            const auto &node = nodes.at(i);
            if (findNext(node.Name, query, 0, options) < 0 && findNext(node.Type, query, 0, options) < 0)
                continue;
            SearchHit hit;
            hit.Row = row;
            hit.HitKind = SearchHit::Element;
            hit.NodeIndex = i;
            hit.ElementType = node.Type;
            hit.ElementName = node.Name;
            hit.Preview = node.Name.isEmpty() ? node.Type : node.Type + QLatin1Char(' ') + node.Name;
            hits.append(hit);
        }
        return hits;
    }
}
