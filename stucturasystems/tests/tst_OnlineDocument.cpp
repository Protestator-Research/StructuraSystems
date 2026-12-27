//
// Tests of the online DocumentModel against the commits of the SysML v2 API: a project without commits is opened as an empty document,
// and automatic document initialization alone does not produce a commit delta.
//

#include <memory>
#include <set>
#include <stdexcept>
#include <utility>
#include <string>
#include <vector>

#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <kerml/root/dependencies/Dependency.h>
#include <kerml/root/elements/Element.h>
#include <kerml/root/elements/Relationship.h>
#include <kerml/root/namespaces/Namespace.h>
#include <nlohmann/json.hpp>
#include <sysml/model/ElementFactory.h>
#include <sysmlv2/rest/entities/Commit.h>
#include <sysmlv2/rest/entities/CommitRequest.h>
#include <sysmlv2/rest/entities/Project.h>
#include <sysmlv2/rest/serialization/SysMLv2Deserializer.h>

#include <QtTest>

#include "../src/Models/Libraries/DocumentWorkspace.h"
#include "../src/ViewModels/CompletionEngine.h"
#include "../src/ViewModels/DocumentModel.h"
#include "../src/Services/DocumentStructure.h"
#include <kerml/root/annotations/TextualRepresentation.h>
#include <algorithm>

using namespace StructuraSystems::Client;
using nlohmann::json;

namespace {
    std::string newId() {
        return boost::uuids::to_string(boost::uuids::random_generator()());
    }

    json textual(const std::string &id, const std::string &body) {
        return {{"@id", id}, {"@type", "TextualRepresentation"}, {"language", "sysml"}, {"body", body}};
    }

    std::shared_ptr<KerML::Entities::Element> elementOf(const json &source) {
        return std::dynamic_pointer_cast<KerML::Entities::Element>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(source.dump()));
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> serverElements(const std::vector<std::string> &textualIds, const std::string &packageId) {
        std::vector<std::shared_ptr<KerML::Entities::Element>> elements;
        for (const auto &id : textualIds)
            elements.push_back(elementOf(textual(id, "body of " + id)));
        elements.push_back(elementOf({{"@id", packageId}, {"@type", "Package"}, {"name", "Pkg"}}));
        return elements;
    }

    /** A workspace whose standard library is one small package, so that parsing stays fast. */
    std::shared_ptr<DocumentWorkspace> smallWorkspace() {
        auto library = std::make_shared<std::vector<StandardSource>>();
        library->push_back({"Lib.sysml", "library package Lib { part def Base; attribute def Num; }", false});
        return std::make_shared<DocumentWorkspace>(nullptr, QString(), library);
    }

    using SemanticElement = KerML::Entities::Element;
    using SemanticGraph = std::vector<std::shared_ptr<SemanticElement>>;

    /** Independent test graph; break cycles even when an assertion fails. */
    struct ScopedSemanticGraph {
        SemanticGraph Elements;
        ~ScopedSemanticGraph() {
            for (const auto &element : Elements)
                if (element)
                    KerML::Entities::disposeLinks(*element);
        }
    };

    std::shared_ptr<SemanticElement> byId(const SemanticGraph &elements, const boost::uuids::uuid &id) {
        for (const auto &element : elements)
            if (element && element->getId() == id)
                return element;
        return nullptr;
    }

    /** Test that ownership, without following imports or other external references, identifies a source graph. */
    std::set<boost::uuids::uuid> ownedIds(const std::shared_ptr<SemanticElement> &root) {
        std::set<boost::uuids::uuid> visited;
        SemanticGraph pending{root};
        while (!pending.empty()) {
            auto element = std::move(pending.back());
            pending.pop_back();
            if (!element || !visited.insert(element->getId()).second)
                continue;
            for (const auto &owned : element->ownedElements())
                pending.push_back(owned);
            for (const auto &relationship : element->ownedRelationship())
                pending.push_back(relationship);
            if (const auto relationship = std::dynamic_pointer_cast<KerML::Entities::Relationship>(element))
                for (const auto &owned : relationship->ownedRelatedElement())
                    pending.push_back(owned);
        }
        return visited;
    }

    std::shared_ptr<SysMLv2::REST::Project> project();

    /** Probe source provenance using actual Dependency objects and commit payloads, without a network request. */
    void checkSemanticDependencyRoundTrip() {
        using namespace KerML::Entities;
        constexpr auto marker = "StructuraParsedSource";
        DocumentModel document(project(), nullptr, SemanticGraph{});
        document.insertElement(0, QStringLiteral("SysMLv2"));
        document.setBody(0, QStringLiteral("package First { part def A; }"));
        document.insertElement(1, QStringLiteral("SysMLv2"));
        document.setBody(1, QStringLiteral("package Second { part def B; }"));
        const auto cards = document.parseInputs();
        QCOMPARE(cards.size(), qsizetype(2));
        auto parsed = DocumentModel::runParser(cards, "DependencyRoundTrip", smallWorkspace());
        QVERIFY2(parsed.InstanceSnapshotError.isEmpty(), qPrintable(parsed.InstanceSnapshotError));
        QVERIFY(document.applyParseResult(std::move(parsed)));

        std::vector<std::string> jsons;
        for (const auto &element : document.documentStructure())
            jsons.push_back(element->serializeToJson());
        ScopedSemanticGraph candidate{SysMLv2::Entities::createElementsFromJson(jsons)};
        QCOMPARE(candidate.Elements.size(), document.documentStructure().size());
        const auto docRoot = byId(candidate.Elements, document.documentRoot()->getId());
        QVERIFY(docRoot);
        const auto originalRelationships = docRoot->ownedRelationship();
        struct Binding {
            boost::uuids::uuid Card;
            boost::uuids::uuid Root;
            boost::uuids::uuid Link;
            boost::uuids::uuid Membership;
            std::set<boost::uuids::uuid> Owned;
        };
        std::vector<Binding> bindings;
        for (const auto &card : cards) {
            const auto source = document.instanceElementsForCard(card.ElementId);
            QVERIFY(!source.empty());
            const auto root = source.front(); // runParser captures WorkspaceRow::Root first
            QVERIFY(std::dynamic_pointer_cast<Namespace>(root));
            QVERIFY(!root->owner());
            QVERIFY(!root->owningRelationship());
            std::set<boost::uuids::uuid> expected;
            for (const auto &element : source)
                expected.insert(element->getId());
            QVERIFY2(ownedIds(root) == expected, "Ownership alone cannot reconstruct the source graph.");
            const auto cardObject = std::find_if(candidate.Elements.begin(), candidate.Elements.end(), [&](const auto &element) {
                return element && QString::fromStdString(boost::uuids::to_string(element->getId())) == card.ElementId;
            });
            QVERIFY(cardObject != candidate.Elements.end());
            const auto block = std::dynamic_pointer_cast<TextualRepresentation>(*cardObject);
            const auto parsedRoot = byId(candidate.Elements, root->getId());
            QVERIFY(block && parsedRoot);
            const auto owner = block->owner();
            const auto membership = block->owningRelationship();
            QVERIFY(owner == docRoot && membership);
            QVERIFY(!parsedRoot->owner() && !parsedRoot->owningRelationship());
            // The productive service created this link, not the test.
            const auto sources = documentParsedSources(candidate.Elements, docRoot);
            const auto sourceLink = std::find_if(sources.begin(), sources.end(), [&](const auto &entry) {
                return entry.Card == block;
            });
            QVERIFY(sourceLink != sources.end());
            auto link = std::dynamic_pointer_cast<Dependency>(sourceLink->Link);
            QVERIFY(link);
            QVERIFY(link->client() == SemanticGraph{parsedRoot});
            QVERIFY(link->supplier() == SemanticGraph{block});
            QVERIFY(block->owner() == owner);
            QVERIFY(block->owningRelationship() == membership);
            QVERIFY(!parsedRoot->owner() && !parsedRoot->owningRelationship());
            QVERIFY(docRoot->ownedRelationship() == originalRelationships);
            const auto serialized = json::parse(link->serializeToJson());
            QVERIFY(serialized.at("@type") == "Dependency");
            QVERIFY(serialized.at("declaredName") == marker);
            for (const auto *key : {"client", "source"}) {
                QVERIFY(serialized.contains(key) && serialized.at(key).is_array());
                QCOMPARE(serialized.at(key).size(), std::size_t(1));
                QVERIFY(serialized.at(key).at(0).at("@id") == boost::uuids::to_string(parsedRoot->getId()));
            }
            for (const auto *key : {"supplier", "target"}) {
                QVERIFY(serialized.contains(key) && serialized.at(key).is_array());
                QCOMPARE(serialized.at(key).size(), std::size_t(1));
                QVERIFY(serialized.at(key).at(0).at("@id") == boost::uuids::to_string(block->getId()));
            }
            bindings.push_back({block->getId(), parsedRoot->getId(), link->getId(), membership->getId(), std::move(expected)});
        }
        QCOMPARE(documentParsedSources(candidate.Elements, docRoot).size(), bindings.size());

        // The real commit-payload serializer; no network request or server write.
        const auto delta = document.commitDelta({}, true);
        QCOMPARE(delta.Created, static_cast<int>(candidate.Elements.size()));
        QCOMPARE(delta.Updated + delta.Deleted, 0);
        const auto request = json::parse(buildCommitRequest("Dependency round-trip probe", delta)->serializeToJson());
        QVERIFY(request.contains("change") && request.at("change").is_array());
        QCOMPARE(request.at("change").size(), candidate.Elements.size());
        json response = json::array();
        for (const auto &change : request.at("change")) {
            QVERIFY(change.contains("payload") && change.at("payload").is_object());
            response.push_back(change.at("payload"));
        }
        std::reverse(response.begin(), response.end());
        ScopedSemanticGraph restored;
        for (const auto &entity : SysMLv2::SysMLv2Deserializer::deserializeJsonArray(response.dump())) {
            const auto element = std::dynamic_pointer_cast<Element>(entity);
            QVERIFY(element);
            restored.Elements.push_back(element);
        }
        QCOMPARE(restored.Elements.size(), candidate.Elements.size());
        const auto restoredDocRoot = byId(restored.Elements, docRoot->getId());
        QVERIFY(restoredDocRoot);
        std::vector<std::string> warnings;
        const auto ordered = orderedDocumentBlocks(restored.Elements, &warnings);
        QVERIFY(warnings.empty());
        QCOMPARE(ordered.size(), bindings.size());
        for (std::size_t i = 0; i < bindings.size(); ++i) {
            const auto &binding = bindings[i];
            const auto block = std::dynamic_pointer_cast<TextualRepresentation>(byId(restored.Elements, binding.Card));
            const auto root = byId(restored.Elements, binding.Root);
            const auto link = std::dynamic_pointer_cast<Dependency>(byId(restored.Elements, binding.Link));
            QVERIFY(block && root && link);
            QVERIFY(link->declaredName().value_or("") == marker);
            QVERIFY(link->client() == SemanticGraph{root});
            QVERIFY(link->supplier() == SemanticGraph{block});
            QVERIFY(block->owner() == restoredDocRoot);
            QVERIFY(block->owningRelationship() == byId(restored.Elements, binding.Membership));
            QVERIFY(!root->owner() && !root->owningRelationship());
            QVERIFY(ownedIds(root) == binding.Owned);
            QVERIFY(ordered[i] == block);
        }

        // A second independent download represents the server base. Opening a
        // published graph restores the source associations without a parser run.
        ScopedSemanticGraph base;
        for (const auto &entity : SysMLv2::SysMLv2Deserializer::deserializeJsonArray(response.dump())) {
            auto element = std::dynamic_pointer_cast<Element>(entity);
            QVERIFY(element);
            base.Elements.push_back(element);
        }
        auto commit = std::make_shared<SysMLv2::REST::Commit>(
            json({{"@id", newId()}, {"@type", "Commit"}}).dump());
        DocumentModel reopened(project(), commit, std::exchange(restored.Elements, SemanticGraph{}));
        QVERIFY(!reopened.modified());
        QVERIFY(reopened.commitDelta(base.Elements).empty());
        QCOMPARE(reopened.rowCount(), 2);
        QVERIFY(reopened.data(reopened.index(0), DocumentModel::ElementCountRole).toInt() > 0);
        QVERIFY(reopened.data(reopened.index(1), DocumentModel::ElementCountRole).toInt() > 0);
        const auto first = reopened.instanceElementsForCard(cards[0].ElementId);
        const auto second = reopened.instanceElementsForCard(cards[1].ElementId);
        QCOMPARE(first.size(), bindings[0].Owned.size());
        QCOMPARE(second.size(), bindings[1].Owned.size());
        // Move only the memberships; source associations follow the same card UUIDs.
        reopened.moveRow(1, 0);
        const auto moved = orderedDocumentBlocks(reopened.documentStructure());
        QCOMPARE(moved.size(), std::size_t(2));
        QVERIFY(moved[0]->getId() == bindings[1].Card);
        QVERIFY(moved[1]->getId() == bindings[0].Card);
        QVERIFY(reopened.instanceElementsForCard(cards[0].ElementId) == first);
        QVERIFY(reopened.instanceElementsForCard(cards[1].ElementId) == second);
        const auto movedDelta = reopened.commitDelta(base.Elements);
        QCOMPARE(movedDelta.Created, 0);
        QCOMPARE(movedDelta.Deleted, 0);
        QCOMPARE(movedDelta.Updated, 1);
        const auto secondLink = std::dynamic_pointer_cast<Dependency>(byId(reopened.documentStructure(), bindings[1].Link));
        QVERIFY(secondLink);
        const auto remainingJson = secondLink->serializeToJson();
        // The real DocumentModel deletion removes its Dependency and owned graph.
        reopened.removeElement(1);
        QCOMPARE(reopened.rowCount(), 1);
        QVERIFY(reopened.instanceElementsForCard(cards[0].ElementId).empty());
        QVERIFY(reopened.instanceElementsForCard(cards[1].ElementId) == second);
        auto removed = bindings[0].Owned;
        removed.insert(bindings[0].Link);
        removed.insert(bindings[0].Card);
        removed.insert(bindings[0].Membership);
        for (const auto &id : removed)
            QVERIFY(!byId(reopened.documentStructure(), id));
        QVERIFY(byId(reopened.documentStructure(), bindings[1].Link) == secondLink);
        QVERIFY(secondLink->serializeToJson() == remainingJson);
        const auto deletion = reopened.commitDelta(base.Elements);
        QCOMPARE(deletion.Created, 0);
        QCOMPARE(deletion.Updated, 1);
        QCOMPARE(deletion.Deleted, static_cast<int>(removed.size()));
        const auto deleteRequest = json::parse(buildCommitRequest("Remove a source", deletion)->serializeToJson());
        QCOMPARE(deleteRequest.at("change").size(), removed.size() + 1);
        // Applying the remaining graph as a fresh base is a no-op, not another migration.
        std::vector<std::string> remaining;
        for (const auto &element : reopened.documentStructure())
            remaining.push_back(element->serializeToJson());
        ScopedSemanticGraph afterDelete{SysMLv2::Entities::createElementsFromJson(remaining)};
        QVERIFY(reopened.commitDelta(afterDelete.Elements).empty());
    }

    const NameEntry *findName(const NameIndex &index, const QString &qualifiedName) {
        for (const auto &entry : index.entries()) {
            if (entry.QualifiedName == qualifiedName)
                return &entry;
        }
        return nullptr;
    }

    std::shared_ptr<SysMLv2::REST::Project> project() {
        const json source = {{"@id", newId()}, {"@type", "Project"}, {"name", "New"}, {"description", ""}, {"defaultBranch", {{"@id", newId()}}}};
        return std::dynamic_pointer_cast<SysMLv2::REST::Project>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(source.dump()));
    }
}

class OnlineDocumentTests : public QObject {
    Q_OBJECT

private slots:
    /** The root and memberships are added to the original container without copying blocks. */
    void inPlaceDocumentRootInitialization() {
        using namespace KerML::Entities;
        auto a = std::make_shared<TextualRepresentation>("Markdown", "A");
        auto b = std::make_shared<TextualRepresentation>("Markdown", "B");
        const auto unrelated = elementOf({{"@id", newId()}, {"@type", "Package"}, {"declaredName", "Other"}});
        std::vector<std::shared_ptr<Element>> elements{a, unrelated, b};
        const auto root = ensureDocumentRootPackage(elements, "Document");
        QVERIFY(root != nullptr);
        QVERIFY(root != unrelated);
        QCOMPARE(elements.size(), std::size_t(6));
        QVERIFY(std::find(elements.begin(), elements.end(), unrelated) != elements.end());
        const auto ordered = orderedDocumentBlocks(elements);
        QCOMPARE(ordered.size(), std::size_t(2));
        QVERIFY(ordered[0] == a);
        QVERIFY(ordered[1] == b);
        QVERIFY(a->owner() == root);
        QVERIFY(b->owner() == root);
        const auto relationships = root->ownedRelationship();
        QCOMPARE(relationships.size(), std::size_t(2));
        QVERIFY(a->owningRelationship() == relationships[0]);
        QVERIFY(b->owningRelationship() == relationships[1]);
        const auto before = elements;
        QVERIFY(ensureDocumentRootPackage(elements, "Document") == root);
        QVERIFY(elements == before);
        QVERIFY(root->ownedRelationship() == relationships);
        // A content edit affects the original object in Elements, not a copy.
        a->setBody("Edited A");
        QVERIFY(orderedDocumentBlocks(elements).front()->body() == "Edited A");
        for (const auto &element : elements)
            disposeLinks(*element);
    }

    /** Edits change only the affected objects and preserve document order after serialization. */
    void inPlaceDocumentStructureLifecycle() {
        using namespace KerML::Entities;
        auto a = std::make_shared<TextualRepresentation>("Markdown", "A");
        auto b = std::make_shared<TextualRepresentation>("Markdown", "B");
        auto c = std::make_shared<TextualRepresentation>("Markdown", "C");
        std::vector<std::shared_ptr<Element>> elements{a, b, c};
        const auto root = ensureDocumentRootPackage(elements, "Document");
        QVERIFY(root != nullptr);
        QCOMPARE(elements.size(), std::size_t(7));
        const auto originalElements = elements;
        const auto ma = a->owningRelationship();
        const auto mb = b->owningRelationship();
        const auto mc = c->owningRelationship();
        QVERIFY(ma && mb && mc);

        // Move the last block to the front without replacing any object.
        moveDocumentBlock(root, 2, 0);
        QVERIFY(elements == originalElements);
        QVERIFY(root->ownedRelationship() == (std::vector<std::shared_ptr<Relationship>>{mc, ma, mb}));
        QVERIFY(orderedDocumentBlocks(elements) == (std::vector<std::shared_ptr<TextualRepresentation>>{c, a, b}));
        QVERIFY(a->owningRelationship() == ma);
        QVERIFY(c->owningRelationship() == mc);
        const auto ns = std::dynamic_pointer_cast<Namespace>(root);
        QVERIFY(ns != nullptr);
        QVERIFY(ns->ownedMember() == (std::vector<std::shared_ptr<Element>>{c, a, b}));

        // Inserting a block creates exactly one block and one membership.
        auto d = std::make_shared<TextualRepresentation>("Markdown", "D");
        insertDocumentBlock(elements, root, d, 1);
        QCOMPARE(elements.size(), std::size_t(9));
        const auto md = d->owningRelationship();
        QVERIFY(md != nullptr);
        QVERIFY(d->owner() == root);
        QVERIFY(root->ownedRelationship() == (std::vector<std::shared_ptr<Relationship>>{mc, md, ma, mb}));
        QVERIFY(orderedDocumentBlocks(elements) == (std::vector<std::shared_ptr<TextualRepresentation>>{c, d, a, b}));

        // Removing A removes exactly A and its membership.
        removeDocumentBlock(elements, root, 2);
        QCOMPARE(elements.size(), std::size_t(7));
        QVERIFY(std::find(elements.begin(), elements.end(), a) == elements.end());
        QVERIFY(std::find(elements.begin(), elements.end(), ma) == elements.end());
        QVERIFY(root->ownedRelationship() == (std::vector<std::shared_ptr<Relationship>>{mc, md, mb}));
        QVERIFY(ns->ownedMember() == (std::vector<std::shared_ptr<Element>>{c, d, b}));
        QVERIFY(c->owningRelationship() == mc);
        QVERIFY(d->owningRelationship() == md);
        QVERIFY(b->owningRelationship() == mb);
        QVERIFY(orderedDocumentBlocks(elements) == (std::vector<std::shared_ptr<TextualRepresentation>>{c, d, b}));

        // Simulate a server response whose outer element order differs from the document order.
        json serialized = json::array();
        for (const auto &element : elements)
            serialized.push_back(json::parse(element->serializeToJson()));
        std::reverse(serialized.begin(), serialized.end());
        std::vector<std::shared_ptr<Element>> downloaded;
        for (const auto &entity : SysMLv2::SysMLv2Deserializer::deserializeJsonArray(serialized.dump())) {
            const auto element = std::dynamic_pointer_cast<Element>(entity);
            QVERIFY(element != nullptr);
            downloaded.push_back(element);
        }
        QCOMPARE(downloaded.size(), elements.size());
        std::vector<std::string> warnings;
        const auto restored = orderedDocumentBlocks(downloaded, &warnings);
        QVERIFY(warnings.empty());
        QCOMPARE(restored.size(), std::size_t(3));
        const auto restoredRoot = findDocumentRootPackage(downloaded);
        QVERIFY(restoredRoot != nullptr);
        QVERIFY(restoredRoot->getId() == root->getId());
        const std::vector<std::shared_ptr<TextualRepresentation>> expected{c, d, b};
        for (std::size_t i = 0; i < expected.size(); ++i) {
            QVERIFY(restored[i]->getId() == expected[i]->getId());
            QVERIFY(restored[i]->body() == expected[i]->body());
            QVERIFY(restored[i]->owner() == restoredRoot);
            QVERIFY(restored[i]->owningRelationship() != nullptr);
            QVERIFY(restored[i]->owningRelationship()->getId() == expected[i]->owningRelationship()->getId());
        }
        for (const auto &element : downloaded)
            disposeLinks(*element);
        for (const auto &element : elements)
            disposeLinks(*element);
    }

    /** An empty document keeps its root, including after the last block is removed. */
    void inPlaceEmptyDocumentRoot() {
        using namespace KerML::Entities;
        std::vector<std::shared_ptr<Element>> elements;
        const auto root = ensureDocumentRootPackage(elements, "EmptyDocument");
        QVERIFY(root != nullptr);
        QCOMPARE(elements.size(), std::size_t(1));
        QVERIFY(root->ownedRelationship().empty());
        QVERIFY(ensureDocumentRootPackage(elements, "EmptyDocument") == root);
        auto block = std::make_shared<TextualRepresentation>("Markdown", "A");
        insertDocumentBlock(elements, root, block, 0);
        QCOMPARE(elements.size(), std::size_t(3));
        removeDocumentBlock(elements, root, 0);
        QCOMPARE(elements.size(), std::size_t(1));
        QVERIFY(elements.front() == root);
        QVERIFY(root->ownedRelationship().empty());
        QVERIFY(ensureDocumentRootPackage(elements, "EmptyDocument") == root);
        QCOMPARE(elements.size(), std::size_t(1));
        disposeLinks(*root);
    }

    void projectWithoutCommitsOpensAsEmptyDocument() {
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<KerML::Entities::Element>>{});
        QVERIFY(document.isOnline());
        QCOMPARE(document.rowCount(), 0);
        QVERIFY(document.commitId().isEmpty());
        QVERIFY(!document.modified());

        document.setBranch(QStringLiteral("b"), QStringLiteral("main"));
        QCOMPARE(document.branchName(), QStringLiteral("main"));

        // The automatically created empty root alone is not a user change.
        QVERIFY(document.documentRoot() != nullptr);
        QCOMPARE(document.documentStructure().size(), std::size_t(1));
        QVERIFY(document.commitDelta({}).empty());
        // The first user insertion publishes the root, membership and block.
        document.insertElement(0, QStringLiteral("SysMLv2"));
        QCOMPARE(document.rowCount(), 1);
        const auto delta = document.commitDelta({});
        QCOMPARE(delta.Created, 3); // package, membership and block
        QCOMPARE(delta.Updated + delta.Deleted, 0);
    }

    /**
     * @brief Tests the complete lifecycle of a legacy document without a root
     * package using simulated server data (Blocks A,B,C) without a root package.
     *
     * Steps:
     * 1. Generate a local root package and its owning memberships
     * 2. Move block C to the beginning of the document
     * 3. Insert a new block D
     * 4. Remove block A
     * 5. Change the language of block C
     * 6. Reload the original commit and restore the initial document state
     * 7. Remove all blocks, ensuring that the empty root package remains
     *
     * Verifies: correct block order, preservation of root package and
     * membership identities, no commit delta on opening, and publication of structural changes after user edits.
     */
    void legacyDocumentStructureLifecycle() {
        using namespace KerML::Entities;
        const auto a = newId();
        const auto b = newId();
        const auto c = newId();
        const auto makeElements = [&]() {
            return std::vector<std::shared_ptr<Element>>{
                elementOf(textual(a, "A")), elementOf(textual(b, "B")),
                elementOf(textual(c, "C"))};
        };
        const auto base = makeElements();
        auto commit = std::make_shared<SysMLv2::REST::Commit>(
            json({{"@id", newId()}, {"@type", "Commit"}}).dump());
        DocumentModel document(project(), commit, makeElements());
        const auto ordered = [&]() {
            auto shuffled = document.documentStructure();
            std::reverse(shuffled.begin(), shuffled.end());
            std::vector<std::string> warnings;
            auto result = orderedDocumentBlocks(shuffled, &warnings);
            if (!warnings.empty())
                QTest::qFail("Unexpected document structure warning", __FILE__, __LINE__);
            return result;
        };
        const auto bodies = [&]() {
            QStringList result;
            for (const auto &block : ordered())
                result << QString::fromStdString(block->body());
            return result;
        };

        QCOMPARE(document.rowCount(), 3);
        QCOMPARE(document.documentStructure().size(), std::size_t(7));
        QVERIFY(document.documentRoot()->getType() == "Package");
        QCOMPARE(document.documentRoot()->ownedRelationship().size(), std::size_t(3));
        QCOMPARE(bodies(), (QStringList{"A", "B", "C"}));
        QVERIFY(!document.modified());
        QVERIFY(document.commitDelta(base).empty());

        const auto root = document.documentRoot();
        const auto rootId = root->getId();
        const auto original = ordered();
        const auto explicitlyPublished = document.commitDelta(base, true);
        QCOMPARE(explicitlyPublished.Created, 4);
        QCOMPARE(explicitlyPublished.Updated, 3);
        QCOMPARE(explicitlyPublished.Deleted, 0);
        QVERIFY(!document.modified());
        boost::uuids::uuid cMembershipId;
        {
            const auto initial = ordered();
            QCOMPARE(initial.size(), std::size_t(3));
            QVERIFY(initial[2]->owningRelationship() != nullptr);
            cMembershipId = initial[2]->owningRelationship()->getId();
        }

        document.moveRow(2, 0);
        QCOMPARE(bodies(), (QStringList{"C", "A", "B"}));
        QVERIFY(document.documentRoot()->getId() == rootId);
        {
            const auto moved = ordered();
            QCOMPARE(moved.size(), std::size_t(3));
            QVERIFY(moved[0]->owningRelationship() != nullptr);
            QVERIFY(moved[0]->owningRelationship()->getId() == cMembershipId);
        }
        QVERIFY(document.documentRoot() == root);
        QVERIFY(ordered().front() == original[2]);
        QVERIFY(document.modified());
        const auto movedDelta = document.commitDelta(base);
        QCOMPARE(movedDelta.Created, 4); // root and three memberships
        QCOMPARE(movedDelta.Updated, 3); // original blocks acquire ownership
        QCOMPARE(movedDelta.Deleted, 0);

        document.insertElement(1, QStringLiteral("Markdown"));
        document.setBody(1, QStringLiteral("D"));
        QCOMPARE(bodies(), (QStringList{"C", "D", "A", "B"}));
        QCOMPARE(document.documentStructure().size(), std::size_t(9));
        QVERIFY(document.documentRoot()->getId() == rootId);
        QCOMPARE(document.commitDelta(base).Created, 6);

        document.removeElement(2);
        QCOMPARE(bodies(), (QStringList{"C", "D", "B"}));
        QCOMPARE(document.documentStructure().size(), std::size_t(7));
        QVERIFY(document.documentRoot()->getId() == rootId);
        const auto delta = document.commitDelta(base);
        QCOMPARE(delta.Created, 5); // root, three memberships and D
        QCOMPARE(delta.Deleted, 1); // A (legacy base has no memberships)
        QCOMPARE(delta.Updated, 2); // surviving B and C

        document.setLanguage(0, QStringLiteral("Markdown"));
        {
            const auto edited = ordered();
            QCOMPARE(edited.size(), std::size_t(3));
            QVERIFY(edited[0]->language() == "Markdown");
        }
        for (const auto &element : base)
            QVERIFY(!element->owner());

        // Replacing the commit reconstructs a fresh graph, without uploading.
        QVERIFY(document.replaceContent(commit, makeElements()));
        QCOMPARE(bodies(), (QStringList{"A", "B", "C"}));
        QVERIFY(!document.modified());
        QVERIFY(document.commitDelta(base).empty());
        while (document.rowCount() > 0)
            document.removeElement(0);
        QCOMPARE(document.documentStructure().size(), std::size_t(1));
        QVERIFY(document.documentRoot()->ownedRelationship().empty());
    }

    /**
     * @brief Tests handling of an existing document structure with a root package and owning memberships using simulated server data.
     *
     * Steps:
     * 1. Create a structured document containing blocks A and B
     * 2. Reverse the order of the elements to simulate an unordered server response
     * 3. Load the document and restore the original block order from the root package
     * 4. Move block B to the beginning of the document
     * 5. Verify that the root package UUID is preserved when loading the document
     *    and that the membership UUID of block B is preserved when moving it
     * 6. Ensure that the independently downloaded base remains unchanged
     *
     * Verifies: an existing document structure is correctly interpreted and updated in place, with structural deltas against
     * an independent server base.
     */
    void structuredDocumentKeepsRootAndMemberships() {
        using namespace KerML::Entities;
        std::vector<std::shared_ptr<TextualRepresentation>> blocks{
            std::make_shared<TextualRepresentation>("Markdown", "A"),
            std::make_shared<TextualRepresentation>("Markdown", "B")};
        auto elements = createDocumentStructure("Structured", blocks);
        std::vector<std::string> jsons;
        for (const auto &element : elements)
            jsons.push_back(element->serializeToJson());
        const auto base = SysMLv2::Entities::createElementsFromJson(jsons);
        const auto root = elements.front();
        const auto rootId = root->getId();
        const auto membershipId = elements.front()->ownedRelationship().at(1)->getId();
        std::reverse(elements.begin(), elements.end());
        const auto commit = std::make_shared<SysMLv2::REST::Commit>(
            json({{"@id", newId()}, {"@type", "Commit"}}).dump());
        DocumentModel document(project(), commit, std::move(elements));
        QVERIFY(document.commitDelta(base).empty());
        QVERIFY(document.documentRoot()->getId() == rootId);
        QCOMPARE(document.data(document.index(0), DocumentModel::BodyRole).toString(), QStringLiteral("A"));
        document.moveRow(1, 0);
        const auto ordered = orderedDocumentBlocks(document.documentStructure());
        QCOMPARE(ordered.size(), std::size_t(2));
        QVERIFY(ordered[0]->getId() == blocks[1]->getId());
        QVERIFY(ordered[0]->owningRelationship() != nullptr);
        QVERIFY(ordered[0]->owningRelationship()->getId() == membershipId);
        QVERIFY(document.documentRoot() == root);
        QCOMPARE(document.data(document.index(0), DocumentModel::BodyRole).toString(), QStringLiteral("B"));
        // The independently downloaded base remains unchanged.
        const auto original = orderedDocumentBlocks(base);
        QCOMPARE(original.size(), std::size_t(2));
        QVERIFY(original[0]->getId() == blocks[0]->getId());
        const auto moved = document.commitDelta(base);
        QCOMPARE(moved.Created, 0);
        QCOMPARE(moved.Updated, 1); // only the root's relationship order
        QCOMPARE(moved.Deleted, 0);
        document.removeElement(0);
        const auto removed = document.commitDelta(base);
        QCOMPARE(removed.Created, 0);
        QCOMPARE(removed.Updated, 1);
        QCOMPARE(removed.Deleted, 2); // block and its membership
        for (const auto &element : base)
            disposeLinks(*element);
    }

    void openedDocumentHasNothingToCommit() {
        const auto ids = std::vector<std::string>{newId(), newId()};
        const auto packageId = newId();
        // The base of the commit is a second download of the same head.
        const auto base = serverElements(ids, packageId);
        DocumentModel document(project(), std::make_shared<SysMLv2::REST::Commit>(json({{"@id", newId()}, {"@type", "Commit"}}).dump()), serverElements(ids, packageId));
        QCOMPARE(document.rowCount(), 2);
        QVERIFY(document.commitDelta(base).empty());
    }

    void removedRowIsTheOnlyDeletion() {
        const auto ids = std::vector<std::string>{newId(), newId()};
        const auto packageId = newId();
        const auto base = serverElements(ids, packageId);
        DocumentModel document(project(), std::make_shared<SysMLv2::REST::Commit>(json({{"@id", newId()}, {"@type", "Commit"}}).dump()), serverElements(ids, packageId));
        document.removeElement(0);
        const auto delta = document.commitDelta(base);
        // The unrelated package is kept. A legacy base has no membership to delete.
        QVERIFY(std::any_of(document.documentStructure().begin(), document.documentStructure().end(),
            [&](const auto &element) { return element->getId() == base.back()->getId(); }));
        QCOMPARE(delta.Deleted, 1);
        QCOMPARE(delta.Created, 2); // root and surviving membership
        QCOMPARE(delta.Updated, 1); // surviving block gains ownership
    }

    void editedRowIsAnUpdate() {
        const auto ids = std::vector<std::string>{newId()};
        const auto packageId = newId();
        const auto base = serverElements(ids, packageId);
        DocumentModel document(project(), std::make_shared<SysMLv2::REST::Commit>(json({{"@id", newId()}, {"@type", "Commit"}}).dump()), serverElements(ids, packageId));
        document.setBody(0, QStringLiteral("part x;"));
        const auto delta = document.commitDelta(base);
        QCOMPARE(delta.Updated, 1);
        QCOMPARE(delta.Created, 2); // automatic root and membership are now publishable
        QCOMPARE(delta.Deleted, 0);
    }

    void documentModelUsesOriginalBlockObjects() {
        using namespace KerML::Entities;
        auto a = std::make_shared<TextualRepresentation>("Markdown", "A");
        auto b = std::make_shared<TextualRepresentation>("Markdown", "B");
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<Element>>{a, b});
        QVERIFY(document.documentRoot() == a->owner());
        QVERIFY(!document.modified());
        QVERIFY(document.commitDelta({}).empty());
        document.setBody(0, QStringLiteral("Edited A"));
        QVERIFY(a->body() == "Edited A");
        document.moveRow(0, 1);
        QVERIFY(orderedDocumentBlocks(document.documentStructure()).back() == a);
        QCOMPARE(document.data(document.index(1), DocumentModel::BodyRole).toString(), QStringLiteral("Edited A"));
    }

    void initializedStructureIsNotPublishedOnOpen() {
        using namespace KerML::Entities;
        const auto id = newId();
        const auto makeElements = [&]() { return std::vector<std::shared_ptr<Element>>{elementOf(textual(id, "A"))}; };
        const auto base = makeElements();
        const auto commit = std::make_shared<SysMLv2::REST::Commit>(json({{"@id", newId()}, {"@type", "Commit"}}).dump());
        DocumentModel document(project(), commit, makeElements());
        QVERIFY(document.documentRoot());
        QCOMPARE(document.documentStructure().size(), std::size_t(3));
        QVERIFY(!document.modified());
        QVERIFY(document.commitDelta(base).empty());
        const auto explicitDelta = document.commitDelta(base, true);
        QCOMPARE(explicitDelta.Created, 2);
        QCOMPARE(explicitDelta.Updated, 1);
        QCOMPARE(explicitDelta.Deleted, 0);
        QVERIFY(!document.modified());
        std::vector<std::string> jsons;
        for (const auto &element : document.documentStructure())
            jsons.push_back(element->serializeToJson());
        const auto published = SysMLv2::Entities::createElementsFromJson(jsons);
        const auto publishedCommit = std::make_shared<SysMLv2::REST::Commit>(
            json({{"@id", newId()}, {"@type", "Commit"}}).dump());
        document.applyCommit(publishedCommit);
        QVERIFY(!document.modified());
        QCOMPARE(document.commitId(), QString::fromStdString(boost::uuids::to_string(publishedCommit->getId())));
        QVERIFY(document.commitDelta(published).empty());
        for (const auto &element : published)
            disposeLinks(*element);
    }

    void initialLocalUploadIncludesStructure() {
        DocumentModel document(project(), nullptr);
        QVERIFY(!document.isOnline());
        QVERIFY(!document.modified());
        QVERIFY(document.documentRoot());
        QCOMPARE(document.commitDelta({}).Created, 1); // explicit upload of an empty document
        document.insertElement(0, QStringLiteral("Markdown"));
        QCOMPARE(document.commitDelta({}).Created, 3);
    }

    /** Parser elements are document-owned, linked by Dependency and included in an explicit commit. */
    void parsedElementsFollowCardsWithoutReparse() {
        using namespace KerML::Entities;
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<Element>>{});
        document.insertElement(0, QStringLiteral("SysMLv2"));
        document.setBody(0, QStringLiteral("package First { part def A; }"));
        document.insertElement(1, QStringLiteral("SysMLv2"));
        document.setBody(1, QStringLiteral("package Second { part def B; }"));
        const auto firstId = document.data(document.index(0), DocumentModel::ElementIdRole).toString();
        const auto secondId = document.data(document.index(1), DocumentModel::ElementIdRole).toString();
        const auto persistentCount = document.documentStructure().size();
        const auto before = document.commitDelta({}, true);
        const auto workspace = smallWorkspace();
        const auto result = DocumentModel::runParser(document.parseInputs(), "Test", workspace);
        QVERIFY2(result.InstanceSnapshotError.isEmpty(), qPrintable(result.InstanceSnapshotError));
        QVERIFY(!result.InstanceElements.empty());
        // The parse result must remain usable even after the workspace has taken its model apart.
        workspace->recycle();
        QVERIFY(document.applyParseResult(result));
        const auto first = document.instanceElementsForCard(firstId);
        const auto second = document.instanceElementsForCard(secondId);
        QVERIFY(!first.empty());
        QVERIFY(!second.empty());
        QCOMPARE(document.documentStructure().size(), persistentCount + first.size() + second.size() + 2);
        const auto hasName = [](const auto &elements, const std::string &name) {
            return std::any_of(elements.begin(), elements.end(), [&](const auto &element) {
                return element->declaredName().value_or("") == name;
            });
        };
        QVERIFY(hasName(first, "A"));
        QVERIFY(hasName(second, "B"));
        QVERIFY(!hasName(first, "Base"));   // the standard library is not copied
        for (const auto &element : document.instanceElements()) {
            const auto &all = document.documentStructure();
            QVERIFY(std::find(all.begin(), all.end(), element) != all.end());
        }
        const auto after = document.commitDelta({}, true);
        QCOMPARE(after.Created, before.Created + static_cast<int>(first.size() + second.size()) + 2);
        QCOMPARE(after.Updated, before.Updated);
        QCOMPARE(after.Deleted, before.Deleted);

        document.moveRow(1, 0);
        QVERIFY(document.instanceElementsForCard(firstId) == first);
        QVERIFY(document.instanceElementsForCard(secondId) == second);
        auto expected = second;
        expected.insert(expected.end(), first.begin(), first.end());
        QVERIFY(document.instanceElements() == expected);

        // Deleting an independent card keeps the remaining objects and their links.
        std::vector<std::string> firstJson;
        for (const auto &element : first)
            firstJson.push_back(element->serializeToJson());
        document.removeElement(0);
        QCOMPARE(document.rowCount(), 1);
        QVERIFY(document.instanceElementsForCard(secondId).empty());
        QVERIFY(document.instanceElementsForCard(firstId) == first);
        QVERIFY(document.instanceElements() == first);
        QCOMPARE(document.documentStructure().size(), std::size_t(3) + first.size() + 1);
        QCOMPARE(document.commitDelta({}, true).Created, 4 + static_cast<int>(first.size())); // includes the remaining dependency and graph
        for (std::size_t i = 0; i < first.size(); ++i)
            QVERIFY(first[i]->serializeToJson() == firstJson[i]);
        for (const auto &element : second) {
            const auto &all = document.documentStructure();
            QVERIFY(std::find(all.begin(), all.end(), element) == all.end());
        }
        // The last source becoming text leaves only the root, membership and text.
        document.setLanguage(0, QStringLiteral("Markdown"));
        QVERIFY(document.instanceElements().empty());
        QCOMPARE(document.documentStructure().size(), std::size_t(3));
    }

    /** Source deletion invalidates only the source and its transitive semantic dependents. */
    void deletingReferencedSourcePreservesIndependentCards() {
        using namespace KerML::Entities;
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<Element>>{});
        const QStringList bodies{
            QStringLiteral("package Source { part def A; }"),
            QStringLiteral("package Uses { part def B :> Source::A; }"),
            QStringLiteral("package Chain { part def C :> Uses::B; }"),
            QStringLiteral("package Independent { part def D; }")};
        QStringList ids;
        for (int i = 0; i < bodies.size(); ++i) {
            document.insertElement(i, QStringLiteral("SysMLv2"));
            document.setBody(i, bodies.at(i));
            ids.append(document.data(document.index(i), DocumentModel::ElementIdRole).toString());
        }
        const auto result = DocumentModel::runParser(document.parseInputs(), "Test", smallWorkspace());
        QVERIFY2(result.InstanceSnapshotError.isEmpty(), qPrintable(result.InstanceSnapshotError));
        QVERIFY(document.applyParseResult(result));
        const auto source = document.instanceElementsForCard(ids[0]);
        const auto uses = document.instanceElementsForCard(ids[1]);
        const auto chain = document.instanceElementsForCard(ids[2]);
        const auto independent = document.instanceElementsForCard(ids[3]);
        QVERIFY(!source.empty() && !uses.empty() && !chain.empty() && !independent.empty());
        // Ensure that the actual serialized model contains the cross-card references;
        // otherwise this test would not exercise the dependency handling.
        const auto references = [](const auto &from, const auto &to) {
            for (const auto &element : from) {
                const auto serialized = element->serializeToJson();
                for (const auto &target : to)
                    if (serialized.find("\"" + boost::uuids::to_string(target->getId()) + "\"") != std::string::npos)
                        return true;
            }
            return false;
        };
        QVERIFY(references(uses, source));
        QVERIFY(references(chain, uses));
        QVERIFY(!references(independent, source));
        QVERIFY(!references(independent, uses));
        QVERIFY(!references(independent, chain));

        std::vector<std::string> independentJson;
        for (const auto &element : independent)
            independentJson.push_back(element->serializeToJson());
        std::vector<std::string> publishedJson;
        for (const auto &element : document.documentStructure())
            publishedJson.push_back(element->serializeToJson());
        ScopedSemanticGraph published{SysMLv2::Entities::createElementsFromJson(publishedJson)};
        document.removeElement(0);
        QCOMPARE(document.rowCount(), 3);  // the other textual cards are not deleted
        QVERIFY(document.instanceElementsForCard(ids[0]).empty());
        QVERIFY(document.instanceElementsForCard(ids[1]).empty());
        QVERIFY(document.instanceElementsForCard(ids[2]).empty());
        QVERIFY(document.instanceElementsForCard(ids[3]) == independent);
        QVERIFY(document.instanceElements() == independent);
        QCOMPARE(document.documentStructure().size(), std::size_t(7) + independent.size() + 1);
        const auto delta = document.commitDelta(published.Elements);
        QCOMPARE(delta.Created, 0);
        QCOMPARE(delta.Deleted, static_cast<int>(source.size() + uses.size() + chain.size()) + 5);
        for (std::size_t i = 0; i < independent.size(); ++i)
            QVERIFY(independent[i]->serializeToJson() == independentJson[i]);
    }

    /** A Dependency preserves card ownership and source provenance through commit-payload JSON. */
    void semanticDependencySurvivesCommitRoundTrip() {
        checkSemanticDependencyRoundTrip();
    }

    /** Opening does not stage a migration, but a successful parse can be explicitly committed. */
    void parsedLegacyDocumentRemainsUnmodified() {
        using namespace KerML::Entities;
        const auto id = newId();
        const auto source = textual(id, "package P { part def A; }");
        std::vector<std::shared_ptr<Element>> base{elementOf(source)};
        auto commit = std::make_shared<SysMLv2::REST::Commit>(
            json({{"@id", newId()}, {"@type", "Commit"}}).dump());
        DocumentModel document(project(), commit, std::vector<std::shared_ptr<Element>>{elementOf(source)});
        QVERIFY(document.commitDelta(base).empty()); // opening alone never stages a migration
        const auto result = DocumentModel::runParser(document.parseInputs(), "Test", smallWorkspace());
        QVERIFY(document.applyParseResult(result));
        QVERIFY(!document.instanceElements().empty());
        QVERIFY(!document.modified());
        const auto explicitDelta = document.commitDelta(base, true);
        QCOMPARE(explicitDelta.Created, 3 + static_cast<int>(document.instanceElements().size())); // root, membership, dependency and graph
        QCOMPARE(document.commitDelta(base).Created, explicitDelta.Created);
        QCOMPARE(explicitDelta.Updated, 1); // ownership of the textual representation
        QCOMPARE(explicitDelta.Deleted, 0);
    }

    /** Replacing a parsed model does not accumulate old generations or delete unrelated server data. */
    void reparsingReplacesPublishedSourceGraph() {
        using namespace KerML::Entities;
        DocumentModel document(project(), nullptr, SemanticGraph{});
        document.insertElement(0, QStringLiteral("SysMLv2"));
        document.setBody(0, QStringLiteral("package P { part def A; }"));
        const auto first = DocumentModel::runParser(document.parseInputs(), "Test", smallWorkspace());
        QVERIFY2(first.InstanceSnapshotError.isEmpty(), qPrintable(first.InstanceSnapshotError));
        QVERIFY(document.applyParseResult(first));
        const auto oldSources = documentParsedSources(document.documentStructure(), document.documentRoot());
        QCOMPARE(oldSources.size(), std::size_t(1));
        const auto oldIds = documentParsedElementIds(document.documentStructure(), document.documentRoot());
        const auto oldCard = oldSources.front().Card;
        const auto oldRoot = document.documentRoot();
        const auto originalGraph = document.documentStructure();
        QVERIFY(document.applyParseResult(first));
        QVERIFY(document.documentStructure() == originalGraph);
        std::vector<std::string> jsons;
        for (const auto &element : document.documentStructure())
            jsons.push_back(element->serializeToJson());
        ScopedSemanticGraph base{SysMLv2::Entities::createElementsFromJson(jsons)};
        auto unrelated = elementOf({{"@id", newId()}, {"@type", "Package"}, {"declaredName", "Unrelated"}});
        QVERIFY(unrelated);
        base.Elements.push_back(unrelated);
        document.setBody(0, QStringLiteral("package P { part def B; }"));
        auto second = DocumentModel::runParser(document.parseInputs(), "Test", smallWorkspace());
        QVERIFY2(second.InstanceSnapshotError.isEmpty(), qPrintable(second.InstanceSnapshotError));
        QVERIFY(document.applyParseResult(second));
        const auto newSources = documentParsedSources(document.documentStructure(), document.documentRoot());
        QCOMPARE(newSources.size(), std::size_t(1));
        QVERIFY(newSources.front().Card == oldCard);
        QVERIFY(document.documentRoot() == oldRoot);
        const auto parsed = document.instanceElements();
        QVERIFY(std::any_of(parsed.begin(), parsed.end(), [](const auto &element) {
            return element->declaredName().value_or("") == "B";
        }));
        const auto newIds = documentParsedElementIds(document.documentStructure(), document.documentRoot());
        int removed = 0, added = 0;
        for (const auto &id : oldIds)
            if (!newIds.count(id)) {
                QVERIFY(!byId(document.documentStructure(), id));
                ++removed;
            }
        for (const auto &id : newIds)
            added += !oldIds.count(id);
        QVERIFY(removed > 0);
        const auto delta = document.commitDelta(base.Elements);
        QCOMPARE(delta.Deleted, removed); // unrelated package must not be deleted
        QCOMPARE(delta.Created, added);
        // A failed worker snapshot cannot silently delete the last valid graph.
        second.InstanceSnapshotError = QStringLiteral("Test failure");
        QVERIFY(document.applyParseResult(second));
        QVERIFY(document.instanceElements() == parsed);
        QVERIFY(documentParsedElementIds(document.documentStructure(), document.documentRoot()) == newIds);
    }

    /** An unrelated relationship referring to a managed graph makes deletion fail before mutation. */
    void foreignReferenceProtectsParsedGraph() {
        using namespace KerML::Entities;
        DocumentModel document(project(), nullptr, SemanticGraph{});
        document.insertElement(0, QStringLiteral("SysMLv2"));
        document.setBody(0, QStringLiteral("package P { part def A; }"));
        QVERIFY(document.applyParseResult(DocumentModel::runParser(document.parseInputs(), "Test", smallWorkspace())));
        std::vector<std::string> jsons;
        for (const auto &element : document.documentStructure())
            jsons.push_back(element->serializeToJson());
        ScopedSemanticGraph graph{SysMLv2::Entities::createElementsFromJson(jsons)};
        const auto root = findDocumentRootPackage(graph.Elements);
        QVERIFY(root);
        const auto sources = documentParsedSources(graph.Elements, root);
        QCOMPARE(sources.size(), std::size_t(1));
        auto foreign = std::make_shared<Dependency>(std::string("ForeignReference"));
        foreign->setClient(root);
        foreign->setSupplier(sources.front().Elements.front());
        foreign->setSource({root});
        foreign->setTarget({sources.front().Elements.front()});
        graph.Elements.push_back(foreign);
        const auto before = graph.Elements;
        const auto memberships = root->ownedRelationship();
        bool refused = false;
        try {
            removeDocumentBlock(graph.Elements, root, 0);
        } catch (const std::invalid_argument &) {
            refused = true;
        }
        QVERIFY(refused);
        QVERIFY(graph.Elements == before);
        QVERIFY(root->ownedRelationship() == memberships);
        QVERIFY(foreign->supplier() == SemanticGraph{sources.front().Elements.front()});
    }

    /** The places of the parser problems are part of the card: gone after an edit, and they follow the card. */
    void problemMarksFollowTheCard() {
        using namespace KerML::Entities;
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<Element>>{});
        document.insertElement(0, QStringLiteral("SysMLv2"));
        document.setBody(0, QStringLiteral("package First { part def A; }"));
        document.insertElement(1, QStringLiteral("SysMLv2"));
        document.setBody(1, QStringLiteral("package P {\r\n    part def ;\r\n}"));
        const auto marksOf = [&document](int row) {
            return document.data(document.index(row), DocumentModel::ProblemMarksRole).toList();
        };
        const auto workspace = smallWorkspace();
        QVERIFY(document.applyParseResult(DocumentModel::runParser(document.parseInputs(), "Test", workspace)));
        QVERIFY(marksOf(0).isEmpty());
        const auto marks = marksOf(1);
        QVERIFY(!marks.isEmpty());
        QCOMPARE(marks.first().toMap().value("line").toInt(), 2);

        document.moveRow(1, 0);
        QCOMPARE(marksOf(0), marks);
        QVERIFY(marksOf(1).isEmpty());

        const int count = document.data(document.index(0), DocumentModel::ProblemCountRole).toInt();
        document.setBody(0, QStringLiteral("package P {\n    part def ; \n}"));
        QVERIFY(marksOf(0).isEmpty());
        document.moveRow(0, 1);   // must not bring the old positions back
        QVERIFY(marksOf(1).isEmpty());
        QCOMPARE(document.data(document.index(1), DocumentModel::ProblemCountRole).toInt(), count);

        QVERIFY(document.applyParseResult(DocumentModel::runParser(document.parseInputs(), "Test", workspace)));
        QVERIFY(!marksOf(1).isEmpty());
        document.setLanguage(1, QStringLiteral("Markdown"));
        QVERIFY(marksOf(1).isEmpty());
    }

    /** A stale result must not replace the semantic preview of the current document. */
    void staleParsedSnapshotDoesNotReplaceElements() {
        using namespace KerML::Entities;
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<Element>>{});
        document.insertElement(0, QStringLiteral("SysMLv2"));
        document.setBody(0, QStringLiteral("package P { part def A; }"));
        const auto workspace = smallWorkspace();
        const auto inputs = document.parseInputs();
        auto result = DocumentModel::runParser(inputs, "Test", workspace);
        QVERIFY(document.applyParseResult(result));
        const auto before = document.instanceElements();
        QVERIFY(!before.empty());
        document.setBody(0, QStringLiteral("package P { part def B; }"));
        QVERIFY(!document.applyParseResult(std::move(result)));
        QVERIFY(document.instanceElements() == before);
        document.clearParseResults();
        QVERIFY(document.instanceElements().empty());
        QCOMPARE(document.documentStructure().size(), std::size_t(3));
    }

    void nameIndexHasLibraryAndDocumentNames() {
        const auto workspace = smallWorkspace();
        const auto inputs = QList<ParseInput>{{0, "SysMLv2", "package P { part def A; part def B :> A; part x : A; }"}};
        const auto result = DocumentModel::runParser(inputs, "Test", workspace);
        QVERIFY(result.Names != nullptr);
        const auto &index = *result.Names;

        const auto *a = findName(index, "P::A");
        QVERIFY(a != nullptr);
        QVERIFY(a->IsType);
        QVERIFY(!a->IsFeature);
        QVERIFY(a->InDocument);
        QCOMPARE(a->Owner, QStringLiteral("P"));
        QCOMPARE(a->Name, QStringLiteral("A"));
        QVERIFY(a->Type.contains(QStringLiteral("Definition")));

        const auto *x = findName(index, "P::x");
        QVERIFY(x != nullptr);
        QVERIFY(x->IsFeature);
        QVERIFY(!x->IsType);

        const auto *p = findName(index, "P");
        QVERIFY(p != nullptr);
        QVERIFY(p->IsNamespace);
        QVERIFY(p->Owner.isEmpty());
        QCOMPARE(index.members(QStringLiteral("P")).size(), 3);

        // The library, from the standard library of the workspace.
        const auto *base = findName(index, "Lib::Base");
        QVERIFY(base != nullptr);
        QVERIFY(base->IsType);
        QVERIFY(!base->InDocument);
        QVERIFY(findName(index, "Lib::Num") != nullptr);

        // It feeds the completion: types after the colon, members after the qualifier.
        QStringList types;
        for (const auto &item : CompletionEngine::complete(QStringLiteral("part y : "), 9, QStringLiteral("SysMLv2"), index))
            types.append(item.InsertText);
        QVERIFY(types.contains(QStringLiteral("Lib::Base")));
        QVERIFY(types.contains(QStringLiteral("P::A")));
        QVERIFY(!types.contains(QStringLiteral("P::x")));
        QStringList members;
        for (const auto &item : CompletionEngine::complete(QStringLiteral("Lib::"), 5, QStringLiteral("SysMLv2"), index))
            members.append(item.Label);
        QCOMPARE(members, QStringList({"Base", "Num"}));
    }

    void nameIndexFollowsTheDocument() {
        const auto workspace = smallWorkspace();
        auto inputs = QList<ParseInput>{{0, "SysMLv2", "package P { part def A; }"}};
        const auto first = DocumentModel::runParser(inputs, "Test", workspace);
        QVERIFY(findName(*first.Names, "P::A") != nullptr);

        inputs[0].Body = "package Q { part def C; }";
        const auto second = DocumentModel::runParser(inputs, "Test", workspace);
        // The old snapshot stays what it was, the new one has the new names and still the library.
        QVERIFY(findName(*first.Names, "P::A") != nullptr);
        QVERIFY(findName(*second.Names, "P::A") == nullptr);
        QVERIFY(findName(*second.Names, "Q::C") != nullptr);
        QVERIFY(findName(*second.Names, "Lib::Base") != nullptr);

        // A block with syntax errors has no model: only the library is left.
        inputs[0].Body = "package {{{";
        const auto broken = DocumentModel::runParser(inputs, "Test", workspace);
        QVERIFY(findName(*broken.Names, "Q::C") == nullptr);
        QVERIFY(findName(*broken.Names, "Lib::Base") != nullptr);
    }

    void nameIndexFollowsPublicImports() {
        // ISQ of the standard library owns hardly anything: `ISQ::mass` comes from `public import ISQBase::*;`.
        auto library = std::make_shared<std::vector<StandardSource>>();
        library->push_back({"Base.sysml", "library package Base { attribute def MassValue; attribute mass : MassValue; }", false});
        library->push_back({"Hidden.sysml", "library package Hidden { attribute def Secret; }", false});
        library->push_back({"Front.sysml", "library package Front { public import Base::*; private import Hidden::*; attribute def Own; }", false});
        const auto workspace = std::make_shared<DocumentWorkspace>(nullptr, QString(), library);
        const auto inputs = QList<ParseInput>{{0, "SysMLv2", "package P { part def A; }"}};
        const auto result = DocumentModel::runParser(inputs, "Test", workspace);
        QVERIFY(result.Names != nullptr);

        const auto *front = findName(*result.Names, "Front");
        QVERIFY(front != nullptr);
        QCOMPARE(front->Exports, QStringList{QStringLiteral("Base")});

        QStringList members;
        for (const auto &item : CompletionEngine::complete(QStringLiteral("part x : Front::"), 16, QStringLiteral("SysMLv2"), *result.Names))
            members.append(item.Label);
        QVERIFY(members.contains(QStringLiteral("Own")));
        QVERIFY(members.contains(QStringLiteral("MassValue")));
        QVERIFY(!members.contains(QStringLiteral("Secret")));
    }

    void documentKeepsTheNamesOfTheLastParse() {
        DocumentModel document(project(), nullptr, std::vector<std::shared_ptr<KerML::Entities::Element>>{});
        QVERIFY(document.nameIndex() == nullptr);
        const auto inputs = QList<ParseInput>{{0, "SysMLv2", "package P { part def A; }"}};
        document.applyParseResult(DocumentModel::runParser(inputs, "Test", smallWorkspace()));
        QVERIFY(document.nameIndex() != nullptr);
        QVERIFY(findName(*document.nameIndex(), "P::A") != nullptr);
    }

    
    void documentStructureRoundTrip() {
        using namespace KerML::Entities;
        using namespace StructuraSystems::Client;

        std::vector<std::shared_ptr<TextualRepresentation>> blocks = {
            std::make_shared<TextualRepresentation>("Markdown", "# Introduction"),
            std::make_shared<TextualRepresentation>("SysMLv2", "part example;"),
            std::make_shared<TextualRepresentation>("Markdown", "# Conclusion")
        };

        // 1. Create the initial document structure.
        auto elements = createDocumentStructure("TestDocument", blocks);

        QCOMPARE(elements.size(), 1 + 2 * blocks.size());

        // 2. Verify the serialized document structure.
        json serialized = json::array();

        for (const auto& element : elements) {
            QVERIFY(element != nullptr);
            serialized.push_back(
                json::parse(element->serializeToJson())
            );
        }

        const auto& package = serialized.at(0);

        QVERIFY(package.at("@type") == "Package");
        QVERIFY(package.at("declaredName") == "TestDocument");

        // The root package must not have an owner.
        QVERIFY(!package.contains("owner") ||
                package.at("owner").is_null());

        const auto& relationships = package.at("ownedRelationship");

        QVERIFY(relationships.is_array());
        QCOMPARE(relationships.size(), blocks.size());

        // Verify every membership and its corresponding block.
        for (std::size_t i = 0; i < blocks.size(); ++i) {
            const auto& membership = serialized.at(1 + 2 * i);
            const auto& child = serialized.at(2 + 2 * i);

            QVERIFY(membership.at("@type") == "OwningMembership");
            QVERIFY(child.at("@type") == "TextualRepresentation");

            // The root package references the membership in document order.
            QVERIFY(membership.at("@id") ==
                    relationships.at(i).at("@id"));

            // The membership belongs to the root package.
            QVERIFY(membership.at("owningRelatedElement").at("@id") ==
                    package.at("@id"));

            // The membership owns exactly one document block.
            QCOMPARE(membership.at("ownedRelatedElement").size(),
                    std::size_t(1));

            QVERIFY(membership.at("ownedRelatedElement").at(0).at("@id") ==
                    child.at("@id"));

            // The document block references its package and membership.
            QVERIFY(child.at("owner").at("@id") ==
                    package.at("@id"));

            QVERIFY(child.at("owningRelationship").at("@id") ==
                    membership.at("@id"));

            // The original block identity and content are preserved.
            QVERIFY(child.at("@id") ==
                    boost::uuids::to_string(blocks[i]->getId()));

            QVERIFY(child.at("body") == blocks[i]->body());
            QVERIFY(child.at("language") == blocks[i]->language());
        }

        // 3. Verify the original in-memory structure.
        std::reverse(elements.begin(), elements.end());

        std::vector<std::string> warnings;
        const auto ordered = orderedDocumentBlocks(elements, &warnings);

        QCOMPARE(ordered.size(), blocks.size());

        for (std::size_t i = 0; i < blocks.size(); ++i) {
            QVERIFY(ordered[i]->getId() == blocks[i]->getId());
            QVERIFY(ordered[i]->body() == blocks[i]->body());
            QVERIFY(ordered[i]->language() == blocks[i]->language());

            // The original block objects must remain unchanged.
            QVERIFY(!blocks[i]->owner());
            QVERIFY(!blocks[i]->owningRelationship());
        }

        QVERIFY(warnings.empty());

        // 4. Simulate the server returning the elements in a different order.
        // Reverse the outer array, not the package's relationship references.
        std::reverse(serialized.begin(), serialized.end());

        // 5. Deserialize the simulated server response using SysMLLib.
        std::vector<std::shared_ptr<Element>> downloadedElements;

        const auto entities =
            SysMLv2::SysMLv2Deserializer::deserializeJsonArray(
                serialized.dump()
            );

        for (const auto& entity : entities) {
            auto element = std::dynamic_pointer_cast<Element>(entity);

            QVERIFY(element != nullptr);
            downloadedElements.push_back(element);
        }

        QCOMPARE(downloadedElements.size(), elements.size());

        // 6. Reconstruct the document order after deserialization.
        warnings.clear();

        const auto restored =
            orderedDocumentBlocks(downloadedElements, &warnings);

        QCOMPARE(restored.size(), blocks.size());

        for (std::size_t i = 0; i < blocks.size(); ++i) {
            QVERIFY(restored[i]->getId() == blocks[i]->getId());
            QVERIFY(restored[i]->body() == blocks[i]->body());
            QVERIFY(restored[i]->language() == blocks[i]->language());

            // Ownership must survive serialization and deserialization.
            QVERIFY(restored[i]->owner() != nullptr);
            QVERIFY(restored[i]->owningRelationship() != nullptr);

            // These must be freshly deserialized objects.
            QVERIFY(restored[i] != ordered[i]);
        }

        QVERIFY(warnings.empty());
    }

};

QTEST_MAIN(OnlineDocumentTests)
#include "tst_OnlineDocument.moc"
