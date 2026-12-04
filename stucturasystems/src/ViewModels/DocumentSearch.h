//
// Plain text search of a document: the hits in the bodies of the rows and in the names and types of the parsed model elements.
//

#ifndef STRUCTURASYSTEMS_DOCUMENTSEARCH_H
#define STRUCTURASYSTEMS_DOCUMENTSEARCH_H

#include <QList>
#include <QString>

#include "ElementTreeModel.h"

namespace StructuraSystems::Client {
    /**
     * How the query is compared with the text.
     */
    struct SearchOptions {
        bool CaseSensitive = false;
        /** The characters before and after a hit must not be letters, digits or underscores. */
        bool WholeWords = false;

        bool operator==(const SearchOptions &) const = default;
    };

    /**
     * One hit of a search: either a range of the body of a row or a node of the element tree of a row.
     */
    struct SearchHit {
        enum Kind {
            Text,       ///< Range of the body of the row
            Element     ///< Element of the parsed model (name or type)
        };

        int Row = -1;
        Kind HitKind = Text;
        int Start = 0;          ///< Text hits: position of the hit in the body
        int Length = 0;         ///< Text hits: length of the hit
        int Line = 0;           ///< Text hits: line of the hit, starting at 1
        QString Preview;        ///< Element hits: "Type Name". Text hits: empty, see textPreview() (computed on demand)
        int NodeIndex = -1;     ///< Element hits: index of the node in the flat list of the element tree
        QString ElementType;    ///< Element hits only
        QString ElementName;    ///< Element hits only
    };

    /**
     * The body as the text document of an editor holds it: every line break (CRLF, a lone CR) is a single LF. The positions
     * of the text hits refer to this text, so they can be used as positions in a QTextDocument. The stored body is not changed.
     */
    QString normalizedBody(const QString &body);

    /**
     * The line of a text hit without the surrounding whitespace, shortened with an ellipsis around the hit to a sensible length.
     * @param body the normalized body (see normalizedBody)
     */
    QString textPreview(const QString &body, int start, int length);

    /**
     * All non-overlapping occurrences of @p query in @p body, in the order of their position. An empty query has no hits.
     * The hits have no Preview (see textPreview). Pass a normalized body to get positions in the text document.
     */
    QList<SearchHit> searchText(int row, const QString &body, const QString &query, const SearchOptions &options);

    /**
     * The nodes whose name or type contains @p query (one hit per node, in the order of the list). The case sensitivity and
     * the whole words option apply to the comparison, too. An empty query has no hits.
     */
    QList<SearchHit> searchElements(int row, const QList<ElementTreeNode> &nodes, const QString &query, const SearchOptions &options);
}

#endif //STRUCTURASYSTEMS_DOCUMENTSEARCH_H
