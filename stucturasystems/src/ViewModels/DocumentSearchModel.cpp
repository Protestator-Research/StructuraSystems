//
// The hits of a search in one DocumentModel, see DocumentSearchModel.h.
//

#include "DocumentSearchModel.h"

#include <algorithm>
#include <tuple>

#include <QVariantMap>

namespace StructuraSystems::Client {
    namespace {
        /** Delay of the search after a change of the document, so typing in a card does not search for every key. */
        constexpr int SearchDelayMs = 150;

        /** Sort key of a hit: the order of the results. */
        std::tuple<int, int, int> orderOf(const SearchHit &hit) {
            return {hit.Row, int(hit.HitKind), hit.HitKind == SearchHit::Text ? hit.Start : hit.NodeIndex};
        }
    }

    DocumentSearchModel::DocumentSearchModel(QObject *parent) : QAbstractListModel(parent) {
        SearchTimer.setSingleShot(true);
        SearchTimer.setInterval(SearchDelayMs);
        connect(&SearchTimer, &QTimer::timeout, this, [this] { search(SearchMode::Keep); });
    }

    int DocumentSearchModel::rowCount(const QModelIndex &parent) const {
        return parent.isValid() ? 0 : int(Hits.size());
    }

    QVariant DocumentSearchModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid() || index.row() < 0 || index.row() >= Hits.size())
            return {};
        const auto &hit = Hits.at(index.row());
        switch (role) {
            case RowRole:
                return hit.Row;
            case KindRole:
                return int(hit.HitKind);
            case StartRole:
                return hit.Start;
            case LengthRole:
                return hit.Length;
            case LineRole:
                return hit.Line;
            case Qt::DisplayRole:
            case PreviewRole:
                // The preview of a text hit is made when it is asked for, a search finds many more hits than are ever shown.
                if (hit.HitKind == SearchHit::Text && Document) {
                    const auto body = normalizedBody(Document->data(Document->index(hit.Row), DocumentModel::BodyRole).toString());
                    return textPreview(body, hit.Start, hit.Length);
                }
                return hit.Preview;
            case ElementTypeRole:
                return hit.ElementType;
            case ElementNameRole:
                return hit.ElementName;
            case NodeIndexRole:
                return hit.NodeIndex;
            default:
                return {};
        }
    }

    QHash<int, QByteArray> DocumentSearchModel::roleNames() const {
        return {
            {RowRole, "row"},
            {KindRole, "kind"},
            {StartRole, "start"},
            {LengthRole, "length"},
            {LineRole, "line"},
            {PreviewRole, "preview"},
            {ElementTypeRole, "elementType"},
            {ElementNameRole, "elementName"},
            {NodeIndexRole, "nodeIndex"}
        };
    }

    DocumentModel *DocumentSearchModel::document() const {
        return Document;
    }

    void DocumentSearchModel::setDocument(DocumentModel *document) {
        if (Document == document)
            return;
        if (Document)
            disconnect(Document, nullptr, this, nullptr);
        Document = document;
        if (Document) {
            connect(Document, &DocumentModel::edited, this, &DocumentSearchModel::scheduleSearch);
            connect(Document, &DocumentModel::problemsChanged, this, &DocumentSearchModel::scheduleSearch);
            connect(Document, &QAbstractItemModel::rowsInserted, this, &DocumentSearchModel::scheduleSearch);
            connect(Document, &QAbstractItemModel::rowsRemoved, this, &DocumentSearchModel::scheduleSearch);
            connect(Document, &QAbstractItemModel::rowsMoved, this, &DocumentSearchModel::scheduleSearch);
            connect(Document, &QAbstractItemModel::modelReset, this, &DocumentSearchModel::scheduleSearch);
            connect(Document, &QAbstractItemModel::dataChanged, this, &DocumentSearchModel::onDocumentChanged);
            // The document is deleted when its tab is closed; the QPointer is already null in this slot.
            connect(Document, &QObject::destroyed, this, &DocumentSearchModel::onDocumentDestroyed);
        }
        emit documentChanged();
        search(SearchMode::Reset);
    }

    QString DocumentSearchModel::query() const {
        return Query;
    }

    void DocumentSearchModel::setQuery(const QString &query) {
        if (Query == query)
            return;
        Query = query;
        emit queryChanged();
        search(SearchMode::Fresh);
    }

    bool DocumentSearchModel::caseSensitive() const {
        return CaseSensitive;
    }

    void DocumentSearchModel::setCaseSensitive(bool caseSensitive) {
        if (CaseSensitive == caseSensitive)
            return;
        CaseSensitive = caseSensitive;
        emit caseSensitiveChanged();
        search(SearchMode::Fresh);
    }

    bool DocumentSearchModel::wholeWords() const {
        return WholeWords;
    }

    void DocumentSearchModel::setWholeWords(bool wholeWords) {
        if (WholeWords == wholeWords)
            return;
        WholeWords = wholeWords;
        emit wholeWordsChanged();
        search(SearchMode::Fresh);
    }

    bool DocumentSearchModel::includeElements() const {
        return IncludeElements;
    }

    void DocumentSearchModel::setIncludeElements(bool includeElements) {
        if (IncludeElements == includeElements)
            return;
        IncludeElements = includeElements;
        emit includeElementsChanged();
        search(SearchMode::Fresh);
    }

    int DocumentSearchModel::count() const {
        return int(Hits.size());
    }

    int DocumentSearchModel::currentIndex() const {
        return Current;
    }

    const SearchHit *DocumentSearchModel::currentHit() const {
        return Current >= 0 && Current < Hits.size() ? &Hits.at(Current) : nullptr;
    }

    int DocumentSearchModel::currentRow() const {
        const auto *hit = currentHit();
        return hit ? hit->Row : -1;
    }

    int DocumentSearchModel::currentKind() const {
        const auto *hit = currentHit();
        return hit ? int(hit->HitKind) : int(Text);
    }

    int DocumentSearchModel::currentStart() const {
        const auto *hit = currentHit();
        return hit && hit->HitKind == SearchHit::Text ? hit->Start : -1;
    }

    int DocumentSearchModel::currentLength() const {
        const auto *hit = currentHit();
        return hit && hit->HitKind == SearchHit::Text ? hit->Length : 0;
    }

    int DocumentSearchModel::currentNodeIndex() const {
        const auto *hit = currentHit();
        return hit && hit->HitKind == SearchHit::Element ? hit->NodeIndex : -1;
    }

    int DocumentSearchModel::revision() const {
        return Revision;
    }

    const QList<SearchHit> &DocumentSearchModel::hits() const {
        return Hits;
    }

    int DocumentSearchModel::anchorRow() const {
        return AnchorRow;
    }

    void DocumentSearchModel::setAnchorRow(int anchorRow) {
        if (AnchorRow == anchorRow)
            return;
        AnchorRow = anchorRow;
        emit anchorRowChanged();
    }

    void DocumentSearchModel::next() {
        // Pending changes of the document are searched first, so the user moves within the hits that are shown. If the old
        // current hit is gone, the search has already put the current hit on the one that follows it: stay there.
        bool advance = true;
        if (SearchTimer.isActive())
            advance = search(SearchMode::Keep);
        if (Hits.isEmpty())
            return;
        if (advance)
            Current = (Current + 1) % int(Hits.size());
        emit currentChanged();
        emit navigated();
    }

    void DocumentSearchModel::previous() {
        // Without the old current hit the search has put the current hit on the one that follows its position, the hit before
        // that is the one before the old position.
        if (SearchTimer.isActive())
            search(SearchMode::Keep);
        if (Hits.isEmpty())
            return;
        Current = Current <= 0 ? int(Hits.size()) - 1 : Current - 1;
        emit currentChanged();
        emit navigated();
    }

    QVariantList DocumentSearchModel::hitsForRow(int row) const {
        QVariantList result;
        const auto first = std::lower_bound(Hits.begin(), Hits.end(), row, [](const SearchHit &hit, int value) { return hit.Row < value; });
        for (auto it = first; it != Hits.end() && it->Row == row && it->HitKind == SearchHit::Text; ++it)
            result.append(QVariantMap{{QStringLiteral("start"), it->Start}, {QStringLiteral("length"), it->Length}});
        return result;
    }

    SearchOptions DocumentSearchModel::options() const {
        return {CaseSensitive, WholeWords};
    }

    void DocumentSearchModel::scheduleSearch() {
        if (Query.isEmpty() || !Document)
            return;
        if (!SearchTimer.isActive())
            SearchTimer.start();
    }

    void DocumentSearchModel::onDocumentChanged(const QModelIndex &, const QModelIndex &, const QList<int> &roles) {
        // Only the changes that have an influence on the hits: the body, and the element tree of a parser run.
        if (roles.isEmpty() || roles.contains(DocumentModel::BodyRole) || roles.contains(DocumentModel::ElementCountRole)
            || roles.contains(DocumentModel::ElementTreeRole))
            scheduleSearch();
    }

    void DocumentSearchModel::onDocumentDestroyed() {
        search(SearchMode::Reset);
        emit documentChanged();
    }

    bool DocumentSearchModel::search(SearchMode mode) {
        SearchTimer.stop();

        QList<SearchHit> found;
        if (Document && !Query.isEmpty()) {
            const auto searchOptions = options();
            const int rows = Document->rowCount();
            for (int row = 0; row < rows; ++row) {
                const auto rowIndex = Document->index(row);
                // The positions are those of the text document of an editor (see normalizedBody).
                found.append(searchText(row, normalizedBody(Document->data(rowIndex, DocumentModel::BodyRole).toString()), Query, searchOptions));
                if (!IncludeElements)
                    continue;
                const auto *tree = qvariant_cast<ElementTreeModel *>(Document->data(rowIndex, DocumentModel::ElementTreeRole));
                if (tree)
                    found.append(searchElements(row, tree->nodes(), Query, searchOptions));
            }
        }

        // The current hit stays where it was: the first hit that is not before the old one, else the first one. Without an old
        // one a new query starts at the first row the user sees.
        const SearchHit *oldHit = mode == SearchMode::Reset ? nullptr : currentHit();
        const bool hadCurrent = oldHit != nullptr;
        const auto oldOrder = hadCurrent ? orderOf(*oldHit) : std::tuple<int, int, int>();
        const int oldLength = hadCurrent ? oldHit->Length : 0;
        const int oldCount = int(Hits.size());
        const int oldCurrent = Current;

        int newCurrent = found.isEmpty() ? -1 : 0;
        if (hadCurrent) {
            for (int i = 0; i < found.size(); ++i) {
                if (orderOf(found.at(i)) >= oldOrder) {
                    newCurrent = i;
                    break;
                }
            }
        } else if (mode == SearchMode::Fresh) {
            for (int i = 0; i < found.size(); ++i) {
                if (found.at(i).Row >= AnchorRow) {
                    newCurrent = i;
                    break;
                }
            }
        }
        const bool kept = hadCurrent && newCurrent >= 0 && orderOf(found.at(newCurrent)) == oldOrder;

        beginResetModel();
        Hits = std::move(found);
        Current = newCurrent;
        endResetModel();

        ++Revision;
        emit resultsChanged();
        if (oldCount != Hits.size())
            emit countChanged();

        bool currentDiffers = oldCurrent != Current;
        if (!currentDiffers && hadCurrent) {
            const auto *hit = currentHit();
            currentDiffers = !hit || orderOf(*hit) != oldOrder || hit->Length != oldLength;
        }
        if (currentDiffers || mode != SearchMode::Keep)
            emit currentChanged();
        if (mode == SearchMode::Fresh && Current >= 0)
            emit queryApplied();
        return kept;
    }
}
