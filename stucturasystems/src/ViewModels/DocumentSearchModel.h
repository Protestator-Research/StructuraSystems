//
// The hits of a search in one DocumentModel, for the find widget of an editor side.
//

#ifndef STRUCTURASYSTEMS_DOCUMENTSEARCHMODEL_H
#define STRUCTURASYSTEMS_DOCUMENTSEARCHMODEL_H

#include <QAbstractListModel>
#include <QList>
#include <QPointer>
#include <QString>
#include <QTimer>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

#include "DocumentModel.h"
#include "DocumentSearch.h"

namespace StructuraSystems::Client {
    /**
     * Searches the bodies of the rows and the parsed model elements of a document and keeps the hits up to date while the
     * document changes. One hit is the current one (next() and previous() move it); the editor highlights the hits of its
     * cards and scrolls to the current one.
     *
     * The hits are ordered by row; within a row the text hits come first (by position), then the element hits (by node).
     * An empty query has no hits. Results are replaced with a model reset.
     */
    class DocumentSearchModel : public QAbstractListModel {
        Q_OBJECT
        QML_ELEMENT
        Q_PROPERTY(StructuraSystems::Client::DocumentModel *document READ document WRITE setDocument NOTIFY documentChanged)
        Q_PROPERTY(QString query READ query WRITE setQuery NOTIFY queryChanged)
        Q_PROPERTY(bool caseSensitive READ caseSensitive WRITE setCaseSensitive NOTIFY caseSensitiveChanged)
        Q_PROPERTY(bool wholeWords READ wholeWords WRITE setWholeWords NOTIFY wholeWordsChanged)
        /** Whether the names and types of the model elements are searched, too. */
        Q_PROPERTY(bool includeElements READ includeElements WRITE setIncludeElements NOTIFY includeElementsChanged)
        Q_PROPERTY(int count READ count NOTIFY countChanged)
        /** Index of the current hit, -1 if there is none. */
        Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentChanged)
        /** Data of the current hit (-1 resp. 0 if there is none). currentKind is a Kind value. */
        Q_PROPERTY(int currentRow READ currentRow NOTIFY currentChanged)
        Q_PROPERTY(int currentKind READ currentKind NOTIFY currentChanged)
        Q_PROPERTY(int currentStart READ currentStart NOTIFY currentChanged)
        Q_PROPERTY(int currentLength READ currentLength NOTIFY currentChanged)
        Q_PROPERTY(int currentNodeIndex READ currentNodeIndex NOTIFY currentChanged)
        /**
         * The first row the user sees. A new query without a current hit starts at the first hit at or after this row (else at or
         * after the current hit, so typing does not jump around).
         */
        Q_PROPERTY(int anchorRow READ anchorRow WRITE setAnchorRow NOTIFY anchorRowChanged)
        /** Increases whenever the list of the hits was replaced. Bind to it to re-evaluate hitsForRow(). */
        Q_PROPERTY(int revision READ revision NOTIFY resultsChanged)
    public:
        enum Roles {
            RowRole = Qt::UserRole + 1,
            KindRole,
            StartRole,
            LengthRole,
            LineRole,
            PreviewRole,
            ElementTypeRole,
            ElementNameRole,
            NodeIndexRole
        };
        Q_ENUM(Roles)

        enum Kind {
            Text = SearchHit::Text,
            Element = SearchHit::Element
        };
        Q_ENUM(Kind)

        explicit DocumentSearchModel(QObject *parent = nullptr);
        ~DocumentSearchModel() override = default;

        int rowCount(const QModelIndex &parent = QModelIndex()) const override;
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        [[nodiscard]] DocumentModel *document() const;
        void setDocument(DocumentModel *document);
        [[nodiscard]] QString query() const;
        void setQuery(const QString &query);
        [[nodiscard]] bool caseSensitive() const;
        void setCaseSensitive(bool caseSensitive);
        [[nodiscard]] bool wholeWords() const;
        void setWholeWords(bool wholeWords);
        [[nodiscard]] bool includeElements() const;
        void setIncludeElements(bool includeElements);
        [[nodiscard]] int count() const;
        [[nodiscard]] int currentIndex() const;
        [[nodiscard]] int currentRow() const;
        [[nodiscard]] int currentKind() const;
        [[nodiscard]] int currentStart() const;
        [[nodiscard]] int currentLength() const;
        [[nodiscard]] int currentNodeIndex() const;
        [[nodiscard]] int revision() const;
        [[nodiscard]] int anchorRow() const;
        void setAnchorRow(int anchorRow);

        /** Makes the next hit the current one, after the last comes the first. */
        Q_INVOKABLE void next();
        /** Makes the previous hit the current one, before the first comes the last. */
        Q_INVOKABLE void previous();
        /**
         * The text hits in the body of the given row as list of {start, length}, in the order of their position (empty for
         * a row without hits). Cheap: the hits are ordered by row.
         */
        Q_INVOKABLE QVariantList hitsForRow(int row) const;

        [[nodiscard]] const QList<SearchHit> &hits() const;

    signals:
        void documentChanged();
        void anchorRowChanged();
        void queryChanged();
        void caseSensitiveChanged();
        void wholeWordsChanged();
        void includeElementsChanged();
        void countChanged();
        /** The current hit or its data changed. */
        void currentChanged();
        /** The list of the hits was replaced. */
        void resultsChanged();
        /**
         * The user stepped to a hit with next() or previous(). The editor shows the hit at once. Not emitted when the hits are
         * updated after the document changed or the document was replaced.
         */
        void navigated();
        /**
         * A new query or other options found a current hit. While the user types, the editor waits a moment before it shows
         * the hit, so it does not scroll for every key.
         */
        void queryApplied();

    private:
        enum class SearchMode {
            Keep,   ///< The document changed: the current hit stays where it was as far as possible
            Fresh,  ///< Other query or options: the first hit at or after the old current hit (or the anchor row) becomes current
            Reset   ///< Other document: the first hit becomes current, nothing is navigated
        };

        /** Searches again. @return true if the old current hit is still there (Keep and Fresh), else false. */
        bool search(SearchMode mode);
        /** Searches again as soon as the changes of the document come to a rest. */
        void scheduleSearch();
        void onDocumentChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight, const QList<int> &roles);
        void onDocumentDestroyed();
        [[nodiscard]] SearchOptions options() const;
        [[nodiscard]] const SearchHit *currentHit() const;

        QPointer<DocumentModel> Document;
        QString Query;
        bool CaseSensitive = false;
        bool WholeWords = false;
        bool IncludeElements = true;
        QList<SearchHit> Hits;
        int Current = -1;
        int Revision = 0;
        int AnchorRow = 0;
        QTimer SearchTimer;
    };
}

#endif //STRUCTURASYSTEMS_DOCUMENTSEARCHMODEL_H
