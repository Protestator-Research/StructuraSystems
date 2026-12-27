//
// Created by Moritz Herzog on 07.10.26.
//

#include "DocumentModel.h"

#include <algorithm>
#include <exception>
#include <stdexcept>
#include <unordered_set>
#include <utility>

#include <QCryptographicHash>
#include <QDebug>
#include <QFile>
#include <QRegularExpression>
#include <QVariantMap>

#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <yaml-cpp/yaml.h>
#include <kerml/root/elements/Element.h>
#include <kerml/root/elements/Relationship.h>
#include <kerml/root/namespaces/Namespace.h>
#include <kerml/root/namespaces/OwningMembership.h>
#include <kerml/root/annotations/TextualRepresentation.h>
#include <sysmlv2/Parser.h>
#include <sysmlv2/ParserError.h>
#include <sysml/model/ElementFactory.h>
#include <sysmlv2/rest/entities/Branch.h>
#include <sysmlv2/rest/entities/DataVersion.h>
#include <boost/uuid/random_generator.hpp>
#include <sysmlv2/rest/entities/Project.h>
#include <sysmlv2/rest/entities/Commit.h>
#include <sysmlv2/service/implementation/ElementNavigationService.h>

#include "CompletionEngine.h"
#include "ProblemMarks.h"
#include "../Models/Libraries/DocumentMerge.h"
#include "../Models/Libraries/DocumentWorkspace.h"
#include "../Models/Libraries/LibraryWorkspace.h"
#include "../Models/Libraries/RemoteLibraries.h"
#include "../Models/Parser/StructuraSystemsParser.h"
#include "../Models/Parser/Markdown/CommonmarkParser/cmark.h"
#include "../Services/DocumentStructure.h"

namespace StructuraSystems::Client {
    namespace {
        // Language strings as they are stored in the elements (and written to files by the StructuraSystemsParser).
        QString storedLanguage(const QString &normalized) {
            if (normalized == "YAML")
                return QStringLiteral("YaML");
            if (normalized == "Mermaid")
                return QStringLiteral("mermaid");   // the spelling GitHub and others know
            return normalized;
        }

        QString elementIdString(const std::shared_ptr<KerML::Entities::Element> &element) {
            return QString::fromStdString(boost::uuids::to_string(element->getId()));
        }

        void appendElementTree(const std::shared_ptr<KerML::Entities::Element> &element, int parent,
                               std::unordered_set<const KerML::Entities::Element *> &visited,
                               QList<ElementTreeNode> &nodes);

        QString yamlScalar(const YAML::Node &node, const char *key) {
            const YAML::Node value = node[key];
            if (value.IsDefined() && value.IsScalar())
                return QString::fromStdString(value.as<std::string>());
            return {};
        }

        /** True for an element whose body is just the [toc] marker. */
        bool isTocMarker(const QString &body) {
            return body.trimmed().toLower() == QStringLiteral("[toc]");
        }

        /** Concatenated text and code literals below a heading, line breaks become spaces. */
        QString headingTitle(cmark_node *heading) {
            QString title;
            cmark_iter *iter = cmark_iter_new(heading);
            cmark_event_type event;
            while ((event = cmark_iter_next(iter)) != CMARK_EVENT_DONE) {
                if (event != CMARK_EVENT_ENTER)
                    continue;
                cmark_node *node = cmark_iter_get_node(iter);
                switch (cmark_node_get_type(node)) {
                    case CMARK_NODE_TEXT:
                    case CMARK_NODE_CODE:
                        if (const char *literal = cmark_node_get_literal(node))
                            title += QString::fromUtf8(literal);
                        break;
                    case CMARK_NODE_SOFTBREAK:
                    case CMARK_NODE_LINEBREAK:
                        title += QLatin1Char(' ');
                        break;
                    default:
                        break;
                }
            }
            cmark_iter_free(iter);
            return title.trimmed();
        }

        bool fileFormatIsWritable(const QString &path) {
            return path.contains(".md") || path.contains(".kerml") || path.contains(".sysml") || path.contains(".sml");
        }
    }

    DocumentModel::DocumentModel(std::shared_ptr<SysMLv2::REST::Project> project, std::shared_ptr<SysMLv2::REST::Commit> commit,
                                 QObject *parent) :
        QAbstractListModel(parent),
        Project(std::move(project)),
        Commit(std::move(commit)),
        IsOnline(false),
        IsLocalFile(true) {
        Outline = new ElementTreeModel(this);
        if (Commit != nullptr) {
            SysMLv2::API::ElementNavigationService elementService;
            // The local project list retains its commit payloads. Take an independent
            // working graph once, so ownership changes and disposal do not mutate that cache.
            const auto stored = elementService.getElements(Project, Commit);
            std::vector<std::string> jsons;
            jsons.reserve(stored.size());
            for (const auto &element : stored)
                if (element)
                    jsons.push_back(element->serializeToJson());
            if (!jsons.empty())
                Elements = SysMLv2::Entities::createElementsFromJson(jsons);
        }
        initializeDocumentStructure();
        loadRows();
        remergeOutline();
        remapProblems();
    }

    DocumentModel::DocumentModel(std::shared_ptr<SysMLv2::REST::Project> project, std::shared_ptr<SysMLv2::REST::Commit> commit,
                                 std::vector<std::shared_ptr<KerML::Entities::Element>> elements, QObject *parent) :
        QAbstractListModel(parent),
        Project(std::move(project)),
        Commit(std::move(commit)),
        Elements(std::move(elements)),
        IsOnline(true),
        IsLocalFile(false) {
        Outline = new ElementTreeModel(this);
        initializeDocumentStructure();
        loadRows();
        remergeOutline();
        remapProblems();
    }

    DocumentModel::~DocumentModel() {
        releaseDocumentElements();
    }

    void DocumentModel::initializeDocumentStructure() {
        const auto originalSize = Elements.size();
        try {
            DocumentRoot = ensureDocumentRootPackage(Elements, title().toStdString());
        } catch (...) {
            releaseDocumentElements();
            throw;
        }
        AutomaticStructurePending = Elements.size() != originalSize;
    }

    void DocumentModel::loadRows() {
        // Membership order, not the storage order of Elements, determines the rows.
        const auto blocks = orderedDocumentBlocks(Elements);
        const auto parsed = documentParsedSources(Elements, DocumentRoot);
        for (const auto &block : blocks) {
            Row row;
            row.Element = block;
            row.ElementTree = new ElementTreeModel(this);
            const auto source = std::find_if(parsed.begin(), parsed.end(), [&](const auto &entry) {
                return entry.Card == block;
            });
            if (source != parsed.end()) {
                QList<ElementTreeNode> nodes;
                std::unordered_set<const KerML::Entities::Element *> visited;
                appendElementTree(source->Elements.front(), -1, visited, nodes);
                row.ElementTree->setNodes(nodes);
            }
            updateHeader(row);
            updateMermaid(row);
            Rows.push_back(std::move(row));
        }
        rebuildTableOfContents();
        traceInstanceElements("loadRows");
    }

    void DocumentModel::rebuildTableOfContents() {
        QVariantList entries;
        for (size_t i = 0; i < Rows.size(); i++) {
            if (normalizeLanguage(QString::fromStdString(Rows[i].Element->language())) != "Markdown")
                continue;
            const auto &body = Rows[i].Element->body();
            if (isTocMarker(QString::fromStdString(body)))
                continue;

            cmark_node *document = cmark_parse_document(body.c_str(), body.size(), 0);
            if (document == nullptr)
                continue;
            cmark_iter *iter = cmark_iter_new(document);
            cmark_event_type event;
            while ((event = cmark_iter_next(iter)) != CMARK_EVENT_DONE) {
                if (event != CMARK_EVENT_ENTER)
                    continue;
                cmark_node *node = cmark_iter_get_node(iter);
                if (cmark_node_get_type(node) != CMARK_NODE_HEADING || cmark_node_get_heading_level(node) > 3)
                    continue;
                entries.append(QVariantMap{{"level", cmark_node_get_heading_level(node)},
                                           {"title", headingTitle(node)},
                                           {"row", int(i)}});
            }
            cmark_iter_free(iter);
            cmark_node_free(document);
        }

        if (entries == TableOfContents)
            return;
        TableOfContents = std::move(entries);
        emit tableOfContentsChanged();
    }

    QVariantList DocumentModel::tableOfContents() const {
        return TableOfContents;
    }

    ElementTreeModel *DocumentModel::outline() const {
        return Outline;
    }

    void DocumentModel::updateHeader(Row &row) const {
        row.HeaderTitle.clear();
        row.HeaderAuthor.clear();
        if (normalizeLanguage(QString::fromStdString(row.Element->language())) != "YAML")
            return;

        try {
            // Same preprocessing as the former MarkdownElement, but tolerant against \r\n and longer separators.
            static const QRegularExpression separator(QStringLiteral("^[ \\t]*-{3,}[ \\t]*\\r?$"),
                                                       QRegularExpression::MultilineOption);
            QString yamlText = QString::fromStdString(row.Element->body());
            yamlText.remove(separator);
            if (yamlText.trimmed().isEmpty())
                return;

            const YAML::Node node = YAML::Load(yamlText.toStdString());
            if (!node.IsMap())
                return;

            row.HeaderTitle = yamlScalar(node, "name");
            if (row.HeaderTitle.isEmpty())
                row.HeaderTitle = yamlScalar(node, "title");
            row.HeaderAuthor = yamlScalar(node, "maintainer");
        } catch (const std::exception &) {
            row.HeaderTitle.clear();
            row.HeaderAuthor.clear();
        }
    }

    void DocumentModel::updateMermaid(Row &row) {
        row.Mermaid = normalizeLanguage(QString::fromStdString(row.Element->language())) == "Mermaid"
                              ? checkMermaid(row.Element->body())
                              : MermaidInfo{};
    }

    QString DocumentModel::normalizeLanguage(const QString &language) {
        const auto lower = language.trimmed().toLower();
        static const QRegularExpression mermaid(QStringLiteral("^mermaid(\\s|$)"));
        if (mermaid.match(lower).hasMatch())
            return QStringLiteral("Mermaid");
        if (lower == "yaml")
            return QStringLiteral("YAML");
        if (lower == "sysml" || lower == "sysmlv2" || lower == "sysml v2" || lower == "sysmd")
            return QStringLiteral("SysMLv2");
        if (lower == "kerml")
            return QStringLiteral("KerML");
        return QStringLiteral("Markdown");
    }

    int DocumentModel::rowCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return int(Rows.size());
    }

    bool DocumentModel::validRow(int row) const {
        return row >= 0 && row < int(Rows.size());
    }

    QVariant DocumentModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid() || !validRow(index.row()))
            return {};

        const auto &row = Rows[index.row()];
        switch (role) {
            case Qt::DisplayRole:
            case BodyRole:
                return QString::fromStdString(row.Element->body());
            case LanguageRole:
                return normalizeLanguage(QString::fromStdString(row.Element->language()));
            case ElementIdRole:
                return elementIdString(row.Element);
            case HeaderTitleRole:
                return row.HeaderTitle;
            case HeaderAuthorRole:
                return row.HeaderAuthor;
            case SelectedRole:
                return row.Selected;
            case ProblemCountRole:
                return row.ProblemCount;
            case ElementTreeRole:
                return QVariant::fromValue(row.ElementTree);
            case ElementCountRole:
                return row.ElementTree ? row.ElementTree->count() : 0;
            case ContinuedPackagesRole:
                return row.ContinuedPackages;
            case ProblemMarksRole:
                return row.ProblemMarks;
            case MermaidRole:
                return normalizeLanguage(QString::fromStdString(row.Element->language())) == "Mermaid" ? row.Mermaid.toMap()
                                                                                                      : QVariantMap();
            default:
                return {};
        }
    }

    bool DocumentModel::setData(const QModelIndex &index, const QVariant &value, int role) {
        if (!index.isValid() || !validRow(index.row()))
            return false;

        switch (role) {
            case BodyRole:
                setBody(index.row(), value.toString());
                return true;
            case LanguageRole:
                setLanguage(index.row(), value.toString());
                return true;
            case SelectedRole: {
                auto &row = Rows[index.row()];
                const bool selected = value.toBool();
                if (row.Selected != selected) {
                    row.Selected = selected;
                    emit dataChanged(index, index, {SelectedRole});
                }
                return true;
            }
            default:
                return false;
        }
    }

    QHash<int, QByteArray> DocumentModel::roleNames() const {
        return {
            {BodyRole, "body"},
            {LanguageRole, "language"},
            {ElementIdRole, "elementId"},
            {HeaderTitleRole, "headerTitle"},
            {HeaderAuthorRole, "headerAuthor"},
            {SelectedRole, "selected"},
            {ProblemCountRole, "problemCount"},
            {ElementTreeRole, "elementTree"},
            {ElementCountRole, "elementCount"},
            {ContinuedPackagesRole, "continuedPackages"},
            {ProblemMarksRole, "problemMarks"},
            {MermaidRole, "mermaidInfo"}
        };
    }

    QString DocumentModel::title() const {
        return Project ? QString::fromStdString(Project->getName()) : QString();
    }

    bool DocumentModel::modified() const {
        return Modified;
    }

    bool DocumentModel::isOnline() const {
        return IsOnline;
    }

    bool DocumentModel::isLocalFile() const {
        return IsLocalFile;
    }

    bool DocumentModel::readOnly() const {
        return ReadOnly;
    }

    void DocumentModel::setReadOnly(bool readOnly) {
        ReadOnly = readOnly;
        if (ReadOnly) {
            IsLocalFile = false;
            IsOnline = false;
            Modified = false;
        }
    }

    int DocumentModel::count() const {
        return int(Rows.size());
    }

    QString DocumentModel::projectId() const {
        return Project ? QString::fromStdString(boost::uuids::to_string(Project->getId())) : QString();
    }

    QString DocumentModel::commitId() const {
        return Commit ? QString::fromStdString(boost::uuids::to_string(Commit->getId())) : QString();
    }

    QString DocumentModel::branchId() const {
        return BranchId;
    }

    QString DocumentModel::branchName() const {
        return BranchName;
    }

    bool DocumentModel::detached() const {
        return Detached;
    }

    QString DocumentModel::serverKey() const {
        return ServerKey;
    }

    void DocumentModel::setServerKey(const QString &serverKey) {
        ServerKey = serverKey;
    }

    void DocumentModel::setBranch(const QString &branchId, const QString &branchName) {
        if (!IsOnline || (BranchId == branchId && BranchName == branchName))
            return;
        BranchId = branchId;
        BranchName = branchName;
        emit branchChanged();
    }

    void DocumentModel::setDetached(bool detached) {
        if (!IsOnline || Detached == detached)
            return;
        Detached = detached;
        emit detachedChanged();
    }

    bool DocumentModel::replaceContent(std::shared_ptr<SysMLv2::REST::Commit> commit,
                                       std::vector<std::shared_ptr<KerML::Entities::Element>> elements) {
        if (!IsOnline)
            return false;

        // Validate and initialize the incoming graph before replacing the current document.
        const auto originalSize = elements.size();
        std::shared_ptr<KerML::Entities::Element> root;
        try {
            root = ensureDocumentRootPackage(elements, title().toStdString());
        } catch (const std::exception &ex) {
            for (const auto &element : elements)
                if (element)
                    KerML::Entities::disposeLinks(*element);
            emit structureOperationFailed(QString::fromUtf8(ex.what()));
            return false;
        }
        ++ContentEpoch;   // running parses were computed from the old commit
        beginResetModel();
        for (auto &row : Rows)
            row.ElementTree->deleteLater();
        Rows.clear();
        releaseDocumentElements();
        Commit = std::move(commit);
        AutomaticStructurePending = elements.size() != originalSize;
        Elements = std::move(elements);
        DocumentRoot = std::move(root);
        ParserProblems.clear();
        MermaidProblems.clear();
        MergeProblems.clear();
        Outline->clear();
        loadRows();
        endResetModel();
        remergeOutline();
        remapProblems();

        setModified(false);
        emit countChanged();
        emit identityChanged();
        emit problemsChanged();
        return true;
    }

    void DocumentModel::setModified(bool modified) {
        if (ReadOnly && modified)
            return;
        if (Modified == modified)
            return;
        Modified = modified;
        emit modifiedChanged();
    }

    void DocumentModel::markEdited(int row, const QList<int> &roles) {
        const auto changed = index(row);
        emit dataChanged(changed, changed, roles);
        setModified(true);
        emit edited();
    }

    void DocumentModel::setBody(int row, const QString &body) {
        if (ReadOnly || Detached || !validRow(row))
            return;
        auto &entry = Rows[row];
        const auto newBody = body.toStdString();
        if (entry.Element->body() == newBody)
            return;
        entry.Element->setBody(newBody);
        updateHeader(entry);
        updateMermaid(entry);
        invalidateProblemMarks(entry);
        markEdited(row, {BodyRole, HeaderTitleRole, HeaderAuthorRole, ProblemMarksRole, MermaidRole});
        rebuildTableOfContents();
        if (remapProblems())   // the problems of a Mermaid card
            emit problemRowsChanged();
    }

    void DocumentModel::setLanguage(int row, const QString &language) {
        if (ReadOnly || Detached || !validRow(row))
            return;
        auto &entry = Rows[row];
        const auto normalized = normalizeLanguage(language);
        const auto previous = normalizeLanguage(QString::fromStdString(entry.Element->language()));
        if (previous == normalized)
            return;
        const auto isCode = [](const QString &name) { return name == "SysMLv2" || name == "KerML"; };
        const bool losesCode = isCode(previous) && !isCode(normalized);
        if (losesCode) {
            try {
                removeDocumentParsedSource(Elements, DocumentRoot, entry.Element->getId());
            } catch (const std::exception &ex) {
                emit structureOperationFailed(QString::fromUtf8(ex.what()));
                return;
            }
        }
        entry.Element->setLanguage(storedLanguage(normalized).toStdString());
        updateHeader(entry);
        updateMermaid(entry);
        invalidateProblemMarks(entry);
        markEdited(row, {LanguageRole, HeaderTitleRole, HeaderAuthorRole, ProblemMarksRole, MermaidRole});
        rebuildTableOfContents();

        // A card that is no code any more has no problems and no element tree: keep nothing of the last parse.
        if (losesCode)
            dropResultsOf(row);
        if (remapProblems())   // the problems of a Mermaid card
            emit problemRowsChanged();
        traceInstanceElements("setLanguage");
    }

    void DocumentModel::invalidateProblemMarks(Row &row) {
        row.ProblemMarks.clear();
        row.MarksStale = true;
    }

    void DocumentModel::dropResultsOf(int row) {
        auto &entry = Rows[row];
        const auto id = elementIdString(entry.Element);
        const auto before = ParserProblems.size();
        ParserProblems.removeIf([&id](const Problem &problem) { return problem.ElementId == id; });
        const bool treeHadElements = entry.ElementTree->count() > 0;
        if (treeHadElements) {
            entry.ElementTree->setNodes({});
            const auto changed = index(row);
            emit dataChanged(changed, changed, {ElementCountRole});
        }
        const bool mergeChanged = remergeOutline();   // the card no longer contributes
        const bool moved = remapProblems();   // ProblemCount of the card
        if (moved || mergeChanged || ParserProblems.size() != before)
            emit problemRowsChanged();
    }

    void DocumentModel::clearParseResults() {
        const bool hadProblems = !ParserProblems.isEmpty() || !MergeProblems.isEmpty();
        if (!Detached) {
            try {
                clearDocumentParsedSources(Elements, DocumentRoot);
            } catch (const std::exception &ex) {
                emit structureOperationFailed(QString::fromUtf8(ex.what()));
                return;
            }
        }
        Names.reset();
        ParserProblems.clear();
        for (size_t i = 0; i < Rows.size(); i++) {
            if (Rows[i].ElementTree->count() > 0) {
                Rows[i].ElementTree->setNodes({});
                const auto changed = index(int(i));
                emit dataChanged(changed, changed, {ElementCountRole});
            }
        }
        remergeOutline();   // all trees are empty now: empty outline, no merge warnings
        remapProblems();   // ProblemCount of the rows
        if (hadProblems)
            emit problemRowsChanged();
        traceInstanceElements("clearParseResults");
    }

    const std::vector<std::shared_ptr<KerML::Entities::Element>> &DocumentModel::documentStructure() const {
        return Elements;
    }

    std::shared_ptr<KerML::Entities::Element> DocumentModel::documentRoot() const {
        return DocumentRoot;
    }

    void DocumentModel::releaseDocumentElements() {
        // All Elements are document-owned, including the independent parser objects.
        // Never dispose the live parser workspace here.
        for (const auto &element : Elements)
            if (element)
                KerML::Entities::disposeLinks(*element);
        DocumentRoot.reset();
        Elements.clear();
    }

    void DocumentModel::replaceInstanceElements(const std::vector<ParsedElementSnapshot> &snapshots) {
        std::set<std::string> activeCards;
        for (const auto &row : Rows) {
            const auto language = normalizeLanguage(QString::fromStdString(row.Element->language()));
            if (language == "SysMLv2" || language == "KerML")
                activeCards.insert(elementIdString(row.Element).toStdString());
        }
        replaceDocumentParsedSources(Elements, DocumentRoot, snapshots, activeCards);
    }

    void DocumentModel::moveRow(int from, int to) {
        if (ReadOnly || Detached || !validRow(from) || !validRow(to) || from == to)
            return;

        try {
            moveDocumentBlock(DocumentRoot, std::size_t(from), std::size_t(to));
        } catch (const std::exception &ex) {
            emit structureOperationFailed(QString::fromUtf8(ex.what()));
            return;
        }
        beginMoveRows(QModelIndex(), from, from, QModelIndex(), to > from ? to + 1 : to);
        auto moved = std::move(Rows[from]);
        Rows.erase(Rows.begin() + from);
        Rows.insert(Rows.begin() + to, std::move(moved));
        endMoveRows();

        rebuildTableOfContents();
        followRowChange();
        setModified(true);
        emit edited();
        traceInstanceElements("moveRow");
    }

    void DocumentModel::insertElement(int row, const QString &language) {
        if (ReadOnly || Detached)
            return;
        row = std::clamp(row, 0, int(Rows.size()));

        const auto normalized = normalizeLanguage(language);
        auto element = std::make_shared<KerML::Entities::TextualRepresentation>(storedLanguage(normalized).toStdString(), std::string());

        try {
            insertDocumentBlock(Elements, DocumentRoot, element, std::size_t(row));
        } catch (const std::exception &ex) {
            emit structureOperationFailed(QString::fromUtf8(ex.what()));
            return;
        }
        beginInsertRows(QModelIndex(), row, row);
        Row entry;
        entry.Element = element;
        entry.ElementTree = new ElementTreeModel(this);
        updateMermaid(entry);
        Rows.insert(Rows.begin() + row, std::move(entry));
        endInsertRows();

        rebuildTableOfContents();
        followRowChange();
        emit countChanged();
        setModified(true);
        emit edited();
        traceInstanceElements("insertElement");
    }

    void DocumentModel::removeElement(int row) {
        if (ReadOnly || Detached || !validRow(row))
            return;

        try {
            // The structure service removes the card, its membership and affected
            // parser sources together, after checking every surviving reference.
            removeDocumentBlock(Elements, DocumentRoot, std::size_t(row));
        } catch (const std::exception &ex) {
            emit structureOperationFailed(QString::fromUtf8(ex.what()));
            return;
        }
        beginRemoveRows(QModelIndex(), row, row);
        Rows[row].ElementTree->deleteLater();
        Rows.erase(Rows.begin() + row);
        endRemoveRows();

        rebuildTableOfContents();
        followRowChange();
        emit countChanged();
        setModified(true);
        emit edited();
        traceInstanceElements("removeElement");
    }

    QStringList DocumentModel::selectedElementIds() const {
        QStringList ids;
        for (const auto &row : Rows)
            if (row.Selected)
                ids << elementIdString(row.Element);
        return ids;
    }

    void DocumentModel::clearSelection() {
        for (size_t i = 0; i < Rows.size(); i++) {
            if (Rows[i].Selected) {
                Rows[i].Selected = false;
                const auto changed = index(int(i));
                emit dataChanged(changed, changed, {SelectedRole});
            }
        }
    }

    std::shared_ptr<SysMLv2::REST::Project> DocumentModel::getProject() const {
        return Project;
    }

    std::shared_ptr<SysMLv2::REST::Commit> DocumentModel::getCommit() const {
        return Commit;
    }

    bool DocumentModel::save(const QString &basePath) {
        if (ReadOnly || Project == nullptr)
            return false;

        const auto path = basePath + "/" + QString::fromStdString(Project->getName());
        if (fileFormatIsWritable(path)) {
            // The StructuraSystemsParser opens files read/write without truncating, so a shorter text would leave
            // the tail of the old content behind. Truncate before writing.
            QFile file(path);
            if (file.exists() && file.open(QIODevice::WriteOnly | QIODevice::Truncate))
                file.close();
        }

        StructuraSystemsParser parser;
        // File writers consume the text in document order, not the storage order of the graph.
        std::vector<std::shared_ptr<KerML::Entities::Element>> texts;
        texts.reserve(Rows.size());
        for (const auto &row : Rows)
            texts.push_back(row.Element);
        if (fileFormatIsWritable(path))
            parser.writeFile(path, texts);
        else
            parser.writeFile(path, Elements);

        if (!QFile::exists(path))
            return false;
        // Refresh the in-memory file project as loadFile does. Its payloads must not
        // alias the working graph, otherwise reopening the file would use stale data.
        if (!IsOnline && IsLocalFile && fileFormatIsWritable(path) && Project->getDefaultBranch()) {
            try {
                auto saved = std::make_shared<SysMLv2::REST::Commit>("Saved to Filesystem", Project);
                for (const auto &element : parser.readFile(path))
                    saved->addChange(std::make_shared<SysMLv2::REST::DataVersion>(boost::uuids::random_generator()(), element));
                Project->getDefaultBranch()->setHead(saved);
                Commit = std::move(saved);
                emit identityChanged();
            } catch (const std::exception &ex) {
                emit structureOperationFailed(QString::fromUtf8(ex.what()));
                return false;
            }
        }
        setModified(false);
        return true;
    }

    QList<ParseInput> DocumentModel::parseInputs() const {
        QList<ParseInput> inputs;
        for (size_t i = 0; i < Rows.size(); i++) {
            const auto language = normalizeLanguage(QString::fromStdString(Rows[i].Element->language()));
            if (language != "SysMLv2" && language != "KerML")
                continue;
            inputs.append({int(i), language, Rows[i].Element->body(), elementIdString(Rows[i].Element), ContentEpoch});
        }
        return inputs;
    }

    qint64 DocumentModel::contentEpoch() const {
        return ContentEpoch;
    }

    namespace {
        /** Sorted digests of (element id, language, body) of the inputs; independent of their order. */
        QList<QByteArray> fingerprintOf(const QList<ParseInput> &inputs) {
            QList<QByteArray> digests;
            digests.reserve(inputs.size());
            for (const auto &input : inputs) {
                QCryptographicHash hash(QCryptographicHash::Sha256);
                hash.addData(input.ElementId.toUtf8());
                hash.addData(QByteArrayView("\0", 1));
                hash.addData(input.Language.toUtf8());
                hash.addData(QByteArrayView("\0", 1));
                hash.addData(QByteArrayView(input.Body.data(), qsizetype(input.Body.size())));
                digests.append(hash.result());
            }
            std::sort(digests.begin(), digests.end());
            return digests;
        }

        /** Walks the owners of the first element up to the root namespace. */
        std::shared_ptr<KerML::Entities::Element>
        findRootElement(const std::vector<std::shared_ptr<KerML::Entities::Element>> &elements) {
            std::shared_ptr<KerML::Entities::Element> current;
            for (const auto &element : elements) {
                if (element != nullptr) {
                    current = element;
                    break;
                }
            }
            if (current == nullptr)
                return nullptr;
            while (const auto owner = current->owner())
                current = owner;
            return current;
        }

        /** Adds the owned elements a relationship contributes: its owned related elements and, for an owning membership, the member. */
        void appendRelationshipChildren(const std::shared_ptr<KerML::Entities::Relationship> &relationship,
                                        std::vector<std::shared_ptr<KerML::Entities::Element>> &children) {
            if (relationship == nullptr)
                return;
            for (const auto &related : relationship->ownedRelatedElement())
                children.push_back(related);
            if (const auto membership = std::dynamic_pointer_cast<KerML::Entities::OwningMembership>(relationship))
                children.push_back(membership->ownedMemberElement());
        }

        /**
         * Children of an element in the sense of KerML: the elements owned through its owned relationships (and the members
         * of owning memberships), plus owned elements that are no plain relationships. Relationships are never returned.
         */
        std::vector<std::shared_ptr<KerML::Entities::Element>>
        ownedChildren(const std::shared_ptr<KerML::Entities::Element> &element) {
            std::vector<std::shared_ptr<KerML::Entities::Element>> candidates;
            for (const auto &relationship : element->ownedRelationship())
                appendRelationshipChildren(relationship, candidates);
            for (const auto &owned : element->ownedElements()) {
                if (owned == nullptr)
                    continue;
                const auto relationship = std::dynamic_pointer_cast<KerML::Entities::Relationship>(owned);
                if (relationship != nullptr && std::dynamic_pointer_cast<KerML::Entities::Namespace>(owned) == nullptr)
                    appendRelationshipChildren(relationship, candidates);
                else
                    candidates.push_back(owned);
            }

            std::vector<std::shared_ptr<KerML::Entities::Element>> children;
            std::unordered_set<const KerML::Entities::Element *> seen;
            for (const auto &candidate : candidates) {
                if (candidate != nullptr && seen.insert(candidate.get()).second)
                    children.push_back(candidate);
            }
            return children;
        }

        /** Appends the element and all its children in pre-order. Elements seen before are skipped. */
        void appendElementTree(const std::shared_ptr<KerML::Entities::Element> &element, int parent,
                               std::unordered_set<const KerML::Entities::Element *> &visited,
                               QList<ElementTreeNode> &nodes) {
            if (element == nullptr || !visited.insert(element.get()).second)
                return;

            ElementTreeNode node;
            node.Type = QString::fromStdString(element->getType());
            auto name = element->effectiveName();
            if (!name.has_value())
                name = element->declaredName();
            if (name.has_value())
                node.Name = QString::fromStdString(*name);
            node.Parent = parent;
            const int index = int(nodes.size());
            nodes.append(node);

            for (const auto &child : ownedChildren(element))
                appendElementTree(child, index, visited, nodes);
        }
    }

    ParseResult DocumentModel::runParser(const QList<ParseInput> &inputs, const QString &documentTitle,
                                         std::shared_ptr<DocumentWorkspace> workspace) {
        if (qEnvironmentVariableIsSet("STRUCTURA_TRACE_INSTANCE_ELEMENTS"))
            qInfo().noquote() << "[InstanceTrace] runParser" << documentTitle << "inputs=" << inputs.size();
        ParseResult result;
        // Provenance only if all inputs know their epoch and card; inputs made by hand yield a result that is never stale.
        if (!inputs.isEmpty() && std::all_of(inputs.begin(), inputs.end(), [&inputs](const ParseInput &input) {
                return input.Epoch >= 0 && !input.ElementId.isEmpty() && input.Epoch == inputs.first().Epoch;
            })) {
            result.HasProvenance = true;
            result.Epoch = inputs.first().Epoch;
            result.Fingerprint = fingerprintOf(inputs);
        }
        if (workspace == nullptr)
            workspace = std::make_shared<DocumentWorkspace>();

        // The workspace only knows the rows; the results are bound to the element ids right here.
        std::vector<DocumentSource> sources;
        QHash<int, QString> idOfRow;
        for (const auto &input : inputs) {
            sources.push_back({input.Row, input.Language == "KerML", input.Body});
            idOfRow.insert(input.Row, input.ElementId);
        }

        try {
            // Capture only plain data while the workspace is locked. In particular, no
            // shared_ptr into a parser graph may survive this callback in ParseResult.
            auto resolved = workspace->update(sources, documentTitle, [&result, &idOfRow](const WorkspaceRow &row) {
                if (!row.HasSyntaxErrors && result.InstanceSnapshotError.isEmpty()) {
                    try {
                        QSet<QString> seen;
                        const auto capture = [&](const std::shared_ptr<KerML::Entities::Element> &element) {
                            if (!element)
                                return;
                            const auto id = elementIdString(element);
                            if (seen.contains(id))
                                return;
                            seen.insert(id);
                            result.InstanceElements.push_back({idOfRow.value(row.Row).toStdString(), id.toStdString(), element->serializeToJson()});
                        };
                        // The source root may not be included in WorkspaceRow::Elements.
                        capture(row.Root);
                        for (const auto &element : row.Elements)
                            capture(element);
                    } catch (const std::exception &ex) {
                        result.InstanceElements.clear();
                        result.InstanceSnapshotError = QString::fromUtf8(ex.what());
                        if (result.InstanceSnapshotError.isEmpty())
                            result.InstanceSnapshotError = QStringLiteral("Could not serialize the parsed model.");
                    }
                }

                if (!row.HasSyntaxErrors) {
                    const std::shared_ptr<KerML::Entities::Element> root =
                            row.Root != nullptr ? std::static_pointer_cast<KerML::Entities::Element>(row.Root) : findRootElement(row.Elements);
                    if (root != nullptr) {
                        std::unordered_set<const KerML::Entities::Element *> visited;
                        const auto id = idOfRow.value(row.Row);
                        if (!id.isEmpty())
                            appendElementTree(root, -1, visited, result.ElementTrees[id]);
                    }
                }
            });

            result.NeedsRemoteDownload = resolved.NeedsRemoteDownload;
            // Right after update() (still on the worker): the names are copied into plain data, the model is not touched later.
            result.Names = workspace->buildNameIndex();
            for (const auto &diagnostic : std::as_const(resolved.Diagnostics)) {
                Problem problem;
                problem.Message = diagnostic.Message;
                problem.Line = diagnostic.Line;
                problem.Column = diagnostic.Column;
                problem.DocumentTitle = documentTitle;
                problem.ElementId = idOfRow.value(diagnostic.Row);   // empty (whole document) for Row -1
                problem.Severity = diagnostic.Severity;
                result.Problems.append(problem);
            }
        } catch (const std::exception &ex) {
            result.InstanceElements.clear();
            result.InstanceSnapshotError = QStringLiteral("The parser did not complete the snapshot.");
            Problem problem;
            problem.Message = QString::fromUtf8(ex.what());
            problem.DocumentTitle = documentTitle;
            result.Problems.append(problem);
        }
        return result;
    }

    std::shared_ptr<DocumentWorkspace> DocumentModel::workspace() {
        if (Workspace == nullptr)
            Workspace = std::make_shared<DocumentWorkspace>(Libraries, OwnFile);
        syncRemote();   // the commit may have changed since the last run
        return Workspace;
    }

    void DocumentModel::syncRemote() {
        if (Workspace == nullptr)
            return;
        if (IsOnline && Remote != nullptr && Project != nullptr && Commit != nullptr)
            Workspace->setRemote(Remote, projectId(), commitId());
        else
            Workspace->setRemote(nullptr, QString(), QString());
    }

    void DocumentModel::attachRemote(std::shared_ptr<RemoteLibraries> remote) {
        Remote = std::move(remote);
        syncRemote();
    }

    void DocumentModel::updateCommit(std::shared_ptr<SysMLv2::REST::Commit> commit) {
        Commit = std::move(commit);
        emit identityChanged();
    }

    void DocumentModel::attachLibraries(std::shared_ptr<LibraryWorkspace> libraries, const QString &ownFile) {
        Libraries = std::move(libraries);
        OwnFile = ownFile;
        if (Workspace != nullptr)
            Workspace->setLibraries(Libraries, OwnFile);
    }

    bool DocumentModel::hasWorkspace() const {
        return Workspace != nullptr;
    }

    void DocumentModel::adoptWorkspace(std::shared_ptr<DocumentWorkspace> workspace) {
        Workspace = std::move(workspace);
        if (Workspace != nullptr)
            Workspace->setLibraries(Libraries, OwnFile);
        syncRemote();
    }

    std::shared_ptr<DocumentWorkspace> DocumentModel::releaseWorkspace() {
        return std::exchange(Workspace, nullptr);
    }

    bool DocumentModel::applyParseResult(ParseResult result) {
        if (result.HasProvenance && (result.Epoch != ContentEpoch || result.Fingerprint != fingerprintOf(parseInputs())))
            return false;   // computed from other content: attaching it to the current cards would be wrong

        // The parser result is independent of the workspace. A detached commit is
        // read-only; a failed snapshot or pending remote resolution must never delete
        // previously published objects.
        QString snapshotError = result.InstanceSnapshotError;
        if (!Detached && !result.NeedsRemoteDownload && snapshotError.isEmpty()) {
            try {
                replaceInstanceElements(result.InstanceElements);
            } catch (const std::exception &ex) {
                snapshotError = QString::fromUtf8(ex.what());
                if (snapshotError.isEmpty())
                    snapshotError = QStringLiteral("Could not restore the parsed model.");
            }
        }
        if (!snapshotError.isEmpty()) {
            Problem problem;
            problem.Message = tr("The parsed model could not be replaced: %1").arg(snapshotError);
            problem.DocumentTitle = title();
            problem.Severity = 2;
            result.Problems.append(std::move(problem));
        }
        ParserProblems = std::move(result.Problems);
        Names = std::move(result.Names);

        // Cards may have been moved, inserted or removed since parseInputs: the ids decide where the results go.
        for (size_t i = 0; i < Rows.size(); i++) {
            const int elementsBefore = Rows[i].ElementTree->count();
            Rows[i].ElementTree->setNodes(result.ElementTrees.value(elementIdString(Rows[i].Element)));
            if (Rows[i].ElementTree->count() != elementsBefore) {
                const auto changed = index(int(i));
                emit dataChanged(changed, changed, {ElementCountRole});
            }
        }
        for (auto &row : Rows)
            row.MarksStale = false;   // the positions of the new problems belong to the current texts
        remergeOutline();   // from the trees just set; problemsChanged below covers the merge warnings
        remapProblems();    // rows and counts of all problems, after the merge
        emit problemsChanged();
        traceInstanceElements("applyParseResult");
        return true;
    }

    bool DocumentModel::remapProblems() {
        QHash<QString, int> rowOfId;
        for (size_t i = 0; i < Rows.size(); i++)
            rowOfId.insert(elementIdString(Rows[i].Element), int(i));

        bool changed = false;
        QList<Problem> kept;
        for (auto problem : std::as_const(ParserProblems)) {
            int row = -1;
            if (!problem.ElementId.isEmpty()) {
                const auto found = rowOfId.constFind(problem.ElementId);
                if (found == rowOfId.constEnd()) {
                    changed = true;   // the card is gone
                    continue;
                }
                row = found.value();
            }
            changed = changed || problem.Row != row;
            problem.Row = row;
            kept.append(std::move(problem));
        }
        ParserProblems = std::move(kept);

        QList<int> counts(int(Rows.size()), 0);
        QList<QList<Problem>> perRow(int(Rows.size()));
        QList<Problem> mermaid;
        QList<QList<Problem>> mermaidPerRow(int(Rows.size()));
        for (size_t i = 0; i < Rows.size(); i++) {
            for (auto problem : std::as_const(Rows[i].Mermaid.Problems)) {
                problem.Row = int(i);
                problem.ElementId = elementIdString(Rows[i].Element);
                problem.DocumentTitle = title();
                counts[int(i)]++;
                mermaidPerRow[int(i)].append(problem);
                mermaid.append(std::move(problem));
            }
        }
        const auto same = [](const Problem &a, const Problem &b) {
            return a.Message == b.Message && a.Line == b.Line && a.Column == b.Column && a.Row == b.Row &&
                   a.Severity == b.Severity && a.ElementId == b.ElementId;
        };
        changed = changed || !std::equal(mermaid.begin(), mermaid.end(), MermaidProblems.begin(), MermaidProblems.end(), same);
        MermaidProblems = std::move(mermaid);
        for (const auto &problem : std::as_const(ParserProblems)) {
            if (problem.Row >= 0) {
                counts[problem.Row]++;
                perRow[problem.Row].append(problem);
            }
        }
        for (const auto &problem : std::as_const(MergeProblems)) {
            if (problem.Row >= 0)
                counts[problem.Row]++;
        }
        for (size_t i = 0; i < Rows.size(); i++) {
            if (Rows[i].ProblemCount != counts[int(i)]) {
                Rows[i].ProblemCount = counts[int(i)];
                const auto changedIndex = index(int(i));
                emit dataChanged(changedIndex, changedIndex, {ProblemCountRole});
            }
            // The positions of the parser may belong to an older text, those of Mermaid never do.
            auto rowProblems = mermaidPerRow.at(qsizetype(i));
            if (!Rows[i].MarksStale)
                rowProblems += perRow.at(qsizetype(i));
            QVariantList marks;
            if (!rowProblems.isEmpty())
                marks = computeProblemMarks(QString::fromStdString(Rows[i].Element->body()), rowProblems);
            if (Rows[i].ProblemMarks != marks) {
                Rows[i].ProblemMarks = std::move(marks);
                const auto changedIndex = index(int(i));
                emit dataChanged(changedIndex, changedIndex, {ProblemMarksRole});
            }
        }
        return changed;
    }

    bool DocumentModel::remergeOutline() {
        QHash<QString, int> rowOfId;
        QList<MergeCard> cards;
        cards.reserve(qsizetype(Rows.size()));
        for (size_t i = 0; i < Rows.size(); i++) {
            const auto id = elementIdString(Rows[i].Element);
            rowOfId.insert(id, int(i));
            cards.append({id, Rows[i].ElementTree->nodes()});
        }
        const MergedModel merged = DocumentMerge::merge(cards);

        // The outline: rows instead of card ids, so the view can jump to the cards. Only touched if its content changed.
        QList<ElementTreeNode> nodes;
        nodes.reserve(merged.Nodes.size());
        for (const auto &mergedNode : merged.Nodes) {
            ElementTreeNode node;
            node.Type = mergedNode.Type;
            node.Name = mergedNode.Name;
            node.Parent = mergedNode.Parent;
            node.QualifiedName = mergedNode.QualifiedName;
            for (const auto &cardId : mergedNode.CardIds)
                node.CardRows.append(rowOfId.value(cardId, -1));
            nodes.append(std::move(node));
        }
        Outline->updateNodes(nodes);   // in place if only the rows of the cards differ

        for (size_t i = 0; i < Rows.size(); i++) {
            QVariantList continued;
            for (const auto &package : merged.Continued.value(cards.at(qsizetype(i)).ElementId))
                continued.append(QVariantMap{{"name", package.QualifiedName}, {"row", rowOfId.value(package.FirstCardId, -1)}});
            if (continued != Rows[i].ContinuedPackages) {
                Rows[i].ContinuedPackages = std::move(continued);
                const auto changedIndex = index(int(i));
                emit dataChanged(changedIndex, changedIndex, {ContinuedPackagesRole});
            }
        }

        // The warnings: derived from scratch, so the card numbers follow the order of the cards.
        QList<Problem> warnings;
        for (const auto &finding : merged.Findings) {
            Problem problem;
            problem.Message = tr("'%1' is also declared in card %2").arg(finding.QualifiedName).arg(rowOfId.value(finding.FirstCardId, -1) + 1);
            problem.DocumentTitle = title();
            problem.Row = rowOfId.value(finding.CardId, -1);
            problem.Severity = 2;
            problem.ElementId = finding.CardId;
            warnings.append(std::move(problem));
        }
        const auto same = [](const Problem &a, const Problem &b) {
            return a.Message == b.Message && a.Line == b.Line && a.Column == b.Column && a.DocumentTitle == b.DocumentTitle &&
                   a.Row == b.Row && a.Severity == b.Severity && a.ElementId == b.ElementId;
        };
        const bool changed = !std::equal(warnings.begin(), warnings.end(), MergeProblems.begin(), MergeProblems.end(), same);
        MergeProblems = std::move(warnings);
        return changed;
    }

    void DocumentModel::followRowChange() {
        const bool mergeChanged = remergeOutline();   // first: remapProblems counts the merge warnings per card
        const bool moved = remapProblems();
        if (moved || mergeChanged)
            emit problemRowsChanged();
    }

    QList<Problem> DocumentModel::parse() {
        applyParseResult(runParser(parseInputs(), title(), workspace()));
        return problems();
    }

    QList<Problem> DocumentModel::problems() const {
        return ParserProblems + MermaidProblems + MergeProblems;
    }

    std::shared_ptr<const NameIndex> DocumentModel::nameIndex() const {
        return Names;
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> DocumentModel::instanceElementsForCard(const QString &cardId) const {
        for (const auto &source : documentParsedSources(Elements, DocumentRoot))
            if (elementIdString(source.Card) == cardId)
                return source.Elements;
        return {};
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> DocumentModel::instanceElements() const {
        std::vector<std::shared_ptr<KerML::Entities::Element>> result;
        for (const auto &source : documentParsedSources(Elements, DocumentRoot))
            result.insert(result.end(), source.Elements.begin(), source.Elements.end());
        return result;
    }

    void DocumentModel::traceInstanceElements(const char *event) const {
        if (!qEnvironmentVariableIsSet("STRUCTURA_TRACE_INSTANCE_ELEMENTS"))
            return;
        qInfo().noquote() << "[InstanceTrace]" << event << title()
                          << "commit=" << commitId() << "all=" << Elements.size()
                          << "semantic=" << instanceElements().size() << "modified=" << Modified;
        for (std::size_t i = 0; i < Rows.size(); ++i) {
            const auto &row = Rows[i];
            const auto id = elementIdString(row.Element);
            const auto parsed = instanceElementsForCard(id);
            qInfo().noquote() << "[InstanceTrace] row=" << i << "card=" << id
                              << "language=" << QString::fromStdString(row.Element->language())
                              << "semantic=" << parsed.size()
                              << "outline=" << (row.ElementTree ? row.ElementTree->count() : 0);
            for (const auto &element : parsed)
                qInfo().noquote() << "[InstanceTrace]   id=" << elementIdString(element)
                                  << "type=" << QString::fromStdString(element->getType())
                                  << "name=" << QString::fromStdString(element->declaredName().value_or(""))
                                  << "object=" << QString::number(static_cast<qulonglong>(reinterpret_cast<quintptr>(element.get())), 16);
        }
    }

    CommitDelta DocumentModel::commitDelta(const std::vector<std::shared_ptr<KerML::Entities::Element>> &base,
                                           bool includeAutomaticStructure) const {
        // Opening a legacy project is not a user edit. A parsed model or an explicit
        // publication may include initialization along with the actual graph changes.
        if (Detached)
            return {};
        if (IsOnline && AutomaticStructurePending && !Modified && !includeAutomaticStructure && instanceElements().empty())
            return {};
        auto delta = computeCommitDelta(base, Elements);
        if (qEnvironmentVariableIsSet("STRUCTURA_TRACE_INSTANCE_ELEMENTS"))
            qInfo().noquote() << "[InstanceTrace] commitDelta" << title()
                              << "created=" << delta.Created << "updated=" << delta.Updated
                              << "deleted=" << delta.Deleted << "semantic=" << instanceElements().size();
        return delta;
    }

    void DocumentModel::applyCommit(std::shared_ptr<SysMLv2::REST::Commit> commit) {
        Commit = std::move(commit);
        AutomaticStructurePending = false;
        if (IsOnline && !IsLocalFile)
            setModified(false);
        emit identityChanged();
        traceInstanceElements("applyCommit");
    }

    void DocumentModel::applyUpload(std::shared_ptr<SysMLv2::REST::Project> project, std::shared_ptr<SysMLv2::REST::Commit> commit) {
        if (ReadOnly)
            return;
        Project = std::move(project);
        Commit = std::move(commit);
        if (Commit)
            AutomaticStructurePending = false;
        IsOnline = true;
        emit identityChanged();
    }
}
