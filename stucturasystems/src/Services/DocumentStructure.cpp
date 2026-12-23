/*
Implementing identifieing root package, navigating relationships, collecting textual representations, handleing exceptional cases without redundancy to DigitalTwinLib/src/Model/ModelBlocks.cpp 
Solving 'The model has no root package, the order of the blocks is not known. The order given by the server (sorted by UUID) is used'
*/

#include "DocumentStructure.h"

#include <algorithm>
#include <set>
#include <map>
#include <iostream>
#include <boost/uuid/uuid.hpp>
#include <kerml/root/elements/Element.h>
#include <kerml/root/dependencies/Dependency.h>
#include <utility>
#include <unordered_set>
#include <kerml/root/elements/Relationship.h>
#include <kerml/root/namespaces/Membership.h>
#include <kerml/root/namespaces/Namespace.h>
#include <kerml/root/namespaces/OwningMembership.h>
#include <kerml/root/annotations/TextualRepresentation.h>

#include <stdexcept>
#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <nlohmann/json.hpp>
#include <sysml/model/ElementFactory.h>

namespace StructuraSystems::Client{
    // Reuse relationship resolution from SysMLLib
    namespace {
        // Only direct, unambiguous document memberships are reused.
        std::map<boost::uuids::uuid, boost::uuids::uuid> documentMembershipIds(
            const std::shared_ptr<KerML::Entities::Element>& root
        ) {
            using namespace KerML::Entities;
            std::map<boost::uuids::uuid, boost::uuids::uuid> ids;
            if (!root)
                return ids;
            for (const auto& relationship : root->ownedRelationship()) {
                if (!relationship || relationship->getType() != "OwningMembership")
                    continue;
                auto owned = relationship->ownedRelatedElement();
                if (owned.empty()) {
                    if (auto membership = std::dynamic_pointer_cast<Membership>(relationship))
                        owned.push_back(membership->memberElement());
                }
                if (owned.size() == 1 && std::dynamic_pointer_cast<TextualRepresentation>(owned.front()))
                    ids.emplace(owned.front()->getId(), relationship->getId());
            }
            return ids;
        }
        /**
         * @brief Reporting document structure warning.
         * @param warnings container for warnings (optional).
         * @param message Warning message.
         */
        void report(std::vector<std::string>* warnings, const std::string& message){
            if (warnings)
                warnings->push_back(message);
            else
                std::cerr<<message<<std::endl;
        }
    }
    std::vector<std::shared_ptr<KerML::Entities::TextualRepresentation>>orderedDocumentBlocks(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, std::vector<std::string>*warnings){
        using namespace KerML::Entities;
        std::vector<std::shared_ptr<TextualRepresentation>> blocks;
        std::shared_ptr<Element> rootPackage;
        std::size_t rootCount = 0;

        // collecting all textual blocks and identifying the root package.
        for (const auto& element:elements){
            if (!element)
                continue;
            /* 
            std::cerr << "[DocumentStructure]"
                    << " Type: " << element->getType()
                    << " | Has owner: " << bool(element->owner())
                    << " | Has owning relationship: "
                    << bool(element->owningRelationship())
                    << " | Owned relationships: "
                    << element->ownedRelationship().size()
                    << std::endl;
            */
            if(auto block = std::dynamic_pointer_cast<TextualRepresentation>(element))
                blocks.push_back(block);
            // If no owning element / relationship for a root package
            if (element->getType()=="Package"&& !element->owner() && !element->owningRelationship()){
                ++rootCount;
            // Selecting package with lowest UUID
            if(!rootPackage || element->getId() < rootPackage->getId())
                rootPackage = element;
            }
        }
        // Prefer a package that actually owns textual document blocks.
        const auto documentRoot = findDocumentRootPackage(elements);
        if (documentRoot) {
            rootPackage = documentRoot;
            const auto parsed = documentParsedElementIds(elements, documentRoot);
            // Remove parser elements from blocks
            blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const auto& block) {
                return parsed.count(block->getId()) != 0;
            }), blocks.end());
        }
        // Without root package, preserve given block order.
        if (!rootPackage){
            report(warnings, "The model given from the server has no root package, the order of the blocks is not known. The order given by the server (by UUID) is used and a root package will be generated locally.");
            return blocks;
        }
        if (rootCount > 1)
            report(warnings, documentRoot
                ? "Multiple root packages found. The first document root by UUID is used."
                : "Multiple root packages found. The first one by UUID is used.");
        // When incomplete object structure.
        if (rootPackage->hasUnresolvedJsonReferences()){
            report(warnings, "The root package contains unresolved references. The given block order is used.");
            return blocks;
        }

        std::vector<std::shared_ptr<TextualRepresentation>> orderedBlocks;
        std::set<boost::uuids::uuid> remaining;

        // Tracking blocks not yet added.
        for (const auto& block:blocks)
            remaining.insert(block->getId());
        // Adding only document blocks that haven't been added before.
        const auto appendBlock = [&](const std::shared_ptr<Element>& element){
            if(auto block = std::dynamic_pointer_cast<TextualRepresentation>(element)){
                if (remaining.erase(block->getId()))
                    orderedBlocks.push_back(block);
            }
        };
        // SysMLLib preserves order of owned relationships. Retrieving document blocks.
        for (const auto& relationship : rootPackage->ownedRelationship()){
            if(!relationship)
                continue;
            if(relationship->hasUnresolvedJsonReferences()){
                report(warnings, "A relationship contains unresolved references. The given block order is used.");
                return blocks;
            }
            const auto owned = relationship->ownedRelatedElement();

            for (const auto& element:owned)
                appendBlock(element);
            // Fall back to memberElement, if no owned elements available.
            if (owned.empty()){
                if (auto membership = std::dynamic_pointer_cast<Membership>(relationship))
                    appendBlock(membership->memberElement());
            }
        }
        // Preserve blocks that aren't referenced by the root package.
        if (!remaining.empty()){
            report(warnings, "Some blocks are not referenced by the root package and are appended at the end.");
            for (const auto& block:blocks)
                appendBlock(block);
        }
        return orderedBlocks;

    }

    // Identify the correct root package. 
    std::shared_ptr<KerML::Entities::Element> findDocumentRootPackage(
        const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements
    ) {
        using namespace KerML::Entities;
        std::set<boost::uuids::uuid> blockIds;
        for (const auto& element : elements)
            if (std::dynamic_pointer_cast<TextualRepresentation>(element))
                blockIds.insert(element->getId());

        std::shared_ptr<Element> root;
        for (const auto& element : elements) {
            if (!element || element->getType() != "Package" || element->owner() ||
                element->owningRelationship() || element->hasUnresolvedJsonReferences())
                continue;
            for (const auto& entry : documentMembershipIds(element)) {
                if (blockIds.count(entry.first) && (!root || element->getId() < root->getId()))
                    root = element;
            }
        }
        return root;
    }

    // Construct a document structure using JSON
    std::vector<std::shared_ptr<KerML::Entities::Element>>
    createDocumentStructure(
        const std::string& packageName,
        const std::vector<std::shared_ptr<KerML::Entities::TextualRepresentation>>& blocks,
        const std::shared_ptr<KerML::Entities::Element>& previousRoot
    ) {
        using nlohmann::json;

        boost::uuids::random_generator generateUuid;

        const auto previousMemberships = documentMembershipIds(previousRoot);
        const auto packageId = boost::uuids::to_string(
            previousRoot ? previousRoot->getId() : generateUuid());

        const json packageReference = {{"@id", packageId}};

        // Store the membership references in document order.
        json relationships = json::array();

        // Reserve the first entry for the root package.
        std::vector<std::string> jsons(1);

        std::set<boost::uuids::uuid> blockIds;

        for (const auto& block : blocks) {

            // Prevent invalid or duplicate document blocks.
            if (!block || !blockIds.insert(block->getId()).second)
                throw std::invalid_argument("Invalid or duplicate document block.");

            // Preserve the existing UUID of the block.
            const auto blockId = boost::uuids::to_string(block->getId());

            // Reuse the membership of a surviving block.
            const auto previous = previousMemberships.find(block->getId());
            const auto membershipId = boost::uuids::to_string(
                previous == previousMemberships.end() ? generateUuid() : previous->second);

            const json blockReference = {{"@id", blockId}};
            const json membershipReference = {{"@id", membershipId}};

            // Register the membership in the original document order.
            relationships.push_back(membershipReference);

            // Create the owning membership between package and block.
            const json membership = {
                {"@type", "OwningMembership"},
                {"@id", membershipId},
                {"elementId", membershipId},
                {"source", json::array({packageReference})},
                {"target", json::array({blockReference})},
                {"owningRelatedElement", packageReference},
                {"ownedRelatedElement", json::array({blockReference})},
                {"memberElement", blockReference}
            };

            // Copy the block and assign its ownership references.
            // The original C++ object remains unchanged.
            auto blockJson = json::parse(block->serializeToJson());

            blockJson["owner"] = packageReference;
            blockJson["owningRelationship"] = membershipReference;

            jsons.push_back(membership.dump());
            jsons.push_back(blockJson.dump());
        }

        // Create the root package with its ordered memberships.
        const json package = {
            {"@type", "Package"},
            {"@id", packageId},
            {"elementId", packageId},
            {"declaredName", previousRoot ? previousRoot->declaredName().value_or(packageName) : packageName},
            {"ownedRelationship", relationships}
        };

        jsons.front() = package.dump();

        // Reuse SysMLLib to create typed elements, resolve references and rebuild their derived properties.
        return SysMLv2::Entities::createElementsFromJson(jsons);
    }

    namespace {
        using namespace KerML::Entities;
        using ElementList = std::vector<std::shared_ptr<Element>>;
        using DocumentMemberships = std::vector<std::shared_ptr<OwningMembership>>;

        // A document membership owns exactly one textual block.
        // Retrieve and validate a block from a relationship.
        std::shared_ptr<TextualRepresentation> documentBlock(
            const std::shared_ptr<Relationship>& relationship) {
            if (!relationship || relationship->getType() != "OwningMembership")
                return nullptr;
            const auto membership = std::dynamic_pointer_cast<OwningMembership>(relationship);
            if (!membership)
                return nullptr;
            const auto owned = membership->ownedRelatedElement();
            if (owned.size() != 1)
                return nullptr;
            auto block = std::dynamic_pointer_cast<TextualRepresentation>(owned.front());
            if (block && membership->memberElement() == block)
                return block;
            return nullptr;
        }

        // Validate the root package.
        std::shared_ptr<Namespace> documentNamespace(const std::shared_ptr<Element>& root) {
            auto ns = std::dynamic_pointer_cast<Namespace>(root);
            if (!ns || root->getType() != "Package" || root->owner() ||
                root->owningRelationship() || root->hasUnresolvedJsonReferences())
                throw std::invalid_argument("Invalid or unresolved document root package.");
            return ns;
        }

        // Retrieve consistent document memberships.
        DocumentMemberships documentMemberships(const std::shared_ptr<Element>& root) {
            documentNamespace(root);
            DocumentMemberships result;
            std::set<boost::uuids::uuid> ids;
            for (const auto& relationship : root->ownedRelationship()) {
                if (!relationship || relationship->hasUnresolvedJsonReferences())
                    throw std::invalid_argument("Unresolved document relationship.");
                const auto block = documentBlock(relationship);
                if (!block)
                    continue;
                if (block->owner() != root || block->owningRelationship() != relationship ||
                    relationship->owningRelatedElement() != root || !ids.insert(block->getId()).second)
                    throw std::invalid_argument("Inconsistent document membership.");
                result.push_back(std::dynamic_pointer_cast<OwningMembership>(relationship));
            }
            return result;
        }

        // Replace only document entries in a collection and leave other entries in their relative order.
        template<class T>
        std::vector<std::shared_ptr<T>> replaceDocumentEntries(
            const std::vector<std::shared_ptr<T>>& current,
            const std::set<boost::uuids::uuid>& previousIds,
            const std::vector<std::shared_ptr<T>>& ordered) {
            std::vector<std::shared_ptr<T>> result;
            auto next = ordered.begin();
            for (const auto& entry : current) {
                if (entry && previousIds.count(entry->getId())) {
                    if (next != ordered.end())
                        result.push_back(*next++);
                } else {
                    result.push_back(entry);
                }
            }
            result.insert(result.end(), next, ordered.end());
            return result;
        }

        // SysMLLib stores several derived collections separately. Update only the document portion.
        // Synchronizing the package's internal collections.
        void updateDocumentMemberships(const std::shared_ptr<Element>& root, const DocumentMemberships& previous, const DocumentMemberships& ordered) {
            const auto ns = documentNamespace(root);
            std::set<boost::uuids::uuid> membershipIds, blockIds, elementIds;
            for (const auto& membership : previous) {
                membershipIds.insert(membership->getId());
                blockIds.insert(membership->memberElement()->getId());
            }
            elementIds = membershipIds;
            elementIds.insert(blockIds.begin(), blockIds.end());

            std::vector<std::shared_ptr<Relationship>> relationships;
            std::vector<std::shared_ptr<Membership>> memberships;
            ElementList blocks, owned;
            for (const auto& membership : ordered) {
                relationships.push_back(membership);
                memberships.push_back(membership);
                const auto block = membership->memberElement();
                blocks.push_back(block);
                owned.push_back(membership);
                owned.push_back(block);
            }

            root->setOwnedRelationship(replaceDocumentEntries(root->ownedRelationship(), membershipIds, relationships));
            root->setOwnedElement(replaceDocumentEntries(root->ownedElements(), elementIds, owned));
            ns->setOwnedMembership(replaceDocumentEntries(ns->ownedMembership(), membershipIds, memberships));
            ns->setMemberships(replaceDocumentEntries(ns->memberships(), membershipIds, memberships));
            ns->setOwnedMember(replaceDocumentEntries(ns->ownedMember(), blockIds, blocks));
            ns->setMember(replaceDocumentEntries(ns->member(), blockIds, blocks));
        }

        // Verify that an object exists in the element vector.
        void requireContained(const ElementList& elements, const std::shared_ptr<Element>& element) {
            if (!element || std::find(elements.begin(), elements.end(), element) == elements.end())
                throw std::invalid_argument("Document element is not in Elements.");
        }

        // Do not silently reparent blocks owned by another model or unresolved relationship.
        // Verify that a block has no existing ownership.
        void requireUnowned(const std::shared_ptr<TextualRepresentation>& block) {
            if (!block || block->owner() || block->owningRelationship() || block->hasUnresolvedJsonReferences())
                throw std::invalid_argument("Document block already has ownership or unresolved references.");
        }
    }

    namespace {
        using IdSet = std::set<boost::uuids::uuid>;
        constexpr auto ParsedSourceName = "StructuraParsedSource";
        // Converts UUID to string
        std::string idString(const std::shared_ptr<Element>& element) {
            return boost::uuids::to_string(element->getId());
        }
        // Identifies parser dependencies.
        bool isSourceLink(const std::shared_ptr<Element>& element) {
            // Parser-owned or ordinary user dependencies are not provenance links.
            return element && element->getType() == "Dependency" &&
                   !element->owner() && !element->owningRelationship() &&
                   element->declaredName().value_or("") == ParsedSourceName;
        }
        // Identifies the elements from the parser.
        IdSet ownedSourceIds(const ElementList& graph, const std::shared_ptr<Element>& root) {
            IdSet visited; //IdSet is unique.
            std::unordered_set<const Element*> available;
            for (const auto& element : graph)
                if (element)
                    available.insert(element.get());
            ElementList pending{root};
            while (!pending.empty()) {
                auto element = std::move(pending.back());
                pending.pop_back();
                if (!element || !available.count(element.get()))
                    throw std::invalid_argument("Parser ownership references an object outside its graph.");
                if (!visited.insert(element->getId()).second)
                    continue;
                for (const auto& child : element->ownedElements())
                    pending.push_back(child);
                for (const auto& relationship : element->ownedRelationship())
                    pending.push_back(relationship);
                if (const auto relationship = std::dynamic_pointer_cast<Relationship>(element))
                    for (const auto& child : relationship->ownedRelatedElement())
                        pending.push_back(child);
            }
            return visited;
        }
        // Collects UUIDs from parcer elements and their dependencies.
        IdSet sourceIds(const std::vector<ParsedSource>& sources) {
            IdSet ids;
            for (const auto& source : sources) {
                ids.insert(source.Link->getId());
                for (const auto& element : source.Elements)
                    ids.insert(element->getId());
            }
            return ids;
        }
        //Searches for references to elements from other cards.
        template<class Map>
        void collectReferencedCards(const nlohmann::json& value, const Map& cardByElement, std::set<std::string>& cards) {
            if (value.is_string()) {
                const auto found = cardByElement.find(value.get_ref<const std::string&>());
                if (found != cardByElement.end())
                    cards.insert(found->second);
            } else if (value.is_object() || value.is_array()) {
                for (const auto& child : value)
                    collectReferencedCards(child, cardByElement, cards);
            }
        }

        // The indices used here are temporary and contain only UUIDs. Detects direct and transitive affected parser models.
        IdSet affectedSourceIds(const std::vector<ParsedSource>& sources, const boost::uuids::uuid& cardId) {
            std::map<std::string, std::string> byElement;
            for (const auto& source : sources)
                for (const auto& element : source.Elements)
                    byElement.emplace(idString(element), idString(source.Card));
            std::map<std::string, std::set<std::string>> dependents;
            for (const auto& source : sources) {
                const auto card = idString(source.Card);
                for (const auto& element : source.Elements) {
                    std::set<std::string> referenced;
                    collectReferencedCards(nlohmann::json::parse(element->serializeToJson()), byElement, referenced);
                    for (const auto& target : referenced)
                        if (target != card)
                            dependents[target].insert(card);
                }
            }
            std::set<std::string> affected{boost::uuids::to_string(cardId)};
            std::vector<std::string> pending(affected.begin(), affected.end());
            while (!pending.empty()) {
                auto card = std::move(pending.back());
                pending.pop_back();
                for (const auto& dependent : dependents[card])
                    if (affected.insert(dependent).second)
                        pending.push_back(dependent);
            }
            IdSet result;
            for (const auto& source : sources) {
                if (!affected.count(idString(source.Card)))
                    continue;
                result.insert(source.Link->getId());
                for (const auto& element : source.Elements)
                    result.insert(element->getId());
            }
            return result;
        }
        // Returns a filtered vector.
        ElementList withoutIds(const ElementList& elements, const IdSet& removed) {
            ElementList result;
            result.reserve(elements.size());
            for (const auto& element : elements)
                if (element && !removed.count(element->getId()))
                    result.push_back(element);
            return result;
        }
        // Removes relations and selected elements.
        void disposeAndErase(ElementList& elements, const IdSet& removed) {
            for (const auto& element : elements)
                if (element && removed.count(element->getId()))
                    disposeLinks(*element);
            elements.erase(std::remove_if(elements.begin(), elements.end(), [&](const auto& element) {
                return element && removed.count(element->getId());
            }), elements.end());
        }
    }

    std::vector<ParsedSource> documentParsedSources(const ElementList& elements, const std::shared_ptr<Element>& root) {
        std::vector<ParsedSource> result;
        if (std::none_of(elements.begin(), elements.end(), isSourceLink))
            return result;
        const auto memberships = documentMemberships(root);
        IdSet reserved{root->getId()};
        std::map<boost::uuids::uuid, std::shared_ptr<TextualRepresentation>> cards;
        for (const auto& membership : memberships) {
            const auto block = documentBlock(membership);
            // Verify that both objects exist in elements.
            requireContained(elements, membership);
            requireContained(elements, block);
            // Reserve UUIDs.
            reserved.insert(membership->getId());
            reserved.insert(block->getId());
            // Register cards temporary.
            cards.emplace(block->getId(), block);
        }
        for (const auto& element : elements)
            if (isSourceLink(element))
                reserved.insert(element->getId());
        std::map<boost::uuids::uuid, ParsedSource> byCard;
        IdSet used;
        for (const auto& element : elements) {
            if (!isSourceLink(element))
                continue;
            const auto link = std::dynamic_pointer_cast<Dependency>(element);
            if (!link || link->hasUnresolvedJsonReferences())
                throw std::invalid_argument("Unresolved parsed-source dependency.");
            const auto clients = link->client();
            const auto suppliers = link->supplier();
            // Client = Parser Namespace. Supplier = Textural Representation from which model was generated.
            if (clients.size() != 1 || suppliers.size() != 1 || !clients.front() || !suppliers.front())
                throw std::invalid_argument("Invalid parsed-source dependency endpoints.");
            const auto sourceRoot = clients.front();
            // card->first is the UUID of the TextualRepresentation. card->second is the shared_ptr to the TextualRepresentation.
            const auto card = cards.find(suppliers.front()->getId());
            if (card == cards.end() || card->second != suppliers.front() ||
                !std::dynamic_pointer_cast<Namespace>(sourceRoot) || sourceRoot->getType() != "Namespace" ||
                sourceRoot->owner() || sourceRoot->owningRelationship() || byCard.count(card->first))
                throw std::invalid_argument("Invalid or ambiguous parsed-source association.");
            const auto owned = ownedSourceIds(elements, sourceRoot);
            for (const auto& id : owned)
                if (reserved.count(id) || !used.insert(id).second)
                    throw std::invalid_argument("Overlapping parsed-source ownership.");
            ParsedSource source{card->second, element, {sourceRoot}}; 
            for (const auto& entry : elements)
                if (entry && entry != sourceRoot && owned.count(entry->getId()))
                    source.Elements.push_back(entry);
            byCard.emplace(card->first, std::move(source));
        }
        // Restore document order.
        for (const auto& membership : memberships) {
            const auto found = byCard.find(membership->memberElement()->getId());
            if (found != byCard.end())
                result.push_back(std::move(found->second));
        }
        return result;
    }

    std::set<boost::uuids::uuid> documentParsedElementIds(const ElementList& elements,
                                                         const std::shared_ptr<Element>& root) {
        return sourceIds(documentParsedSources(elements, root));
    }

    void requireNoRemovedReferences(const ElementList& survivors, const IdSet& removed) {
        if (removed.empty())
            return;
        std::map<std::string, std::string> targets;
        for (const auto& id : removed)
            targets.emplace(boost::uuids::to_string(id), boost::uuids::to_string(id));
        for (const auto& element : survivors) {
            if (!element)
                continue;
            std::set<std::string> references;
            collectReferencedCards(nlohmann::json::parse(element->serializeToJson()), targets, references);
            if (!references.empty())
                throw std::invalid_argument("A surviving element still references a removed model element.");
        }
    }

    void removeDocumentParsedSource(ElementList& elements, const std::shared_ptr<Element>& root,
                                    const boost::uuids::uuid& cardId) {
        const auto removed = affectedSourceIds(documentParsedSources(elements, root), cardId);
        requireNoRemovedReferences(withoutIds(elements, removed), removed);
        disposeAndErase(elements, removed);
    }

    void clearDocumentParsedSources(ElementList& elements, const std::shared_ptr<Element>& root) {
        const auto removed = documentParsedElementIds(elements, root);
        requireNoRemovedReferences(withoutIds(elements, removed), removed);
        disposeAndErase(elements, removed);
    }

    void replaceDocumentParsedSources(ElementList& elements, const std::shared_ptr<Element>& root,
                                      const std::vector<ParsedElementSnapshot>& snapshots,
                                      const std::set<std::string>& activeCards) {
        const auto previous = documentParsedSources(elements, root);
        const auto old = sourceIds(previous);
        const auto survivors = withoutIds(elements, old);
        IdSet survivorIds;
        for (const auto& element : survivors)
            survivorIds.insert(element->getId());
        std::map<std::string, std::shared_ptr<TextualRepresentation>> cards;
        for (const auto& membership : documentMemberships(root)) {
            const auto card = documentBlock(membership);
            if (activeCards.count(idString(card)))
                cards.emplace(idString(card), card);
        }
        // Skip parser results belonging to inactive or removed source cards (provenance) and all parser results that depend on them, directly or indirectly.
        std::map<std::string, std::string> provenance;
        std::set<std::string> skipped;
        for (const auto& snapshot : snapshots) {
            if (snapshot.CardId.empty())
                continue;
            const auto [it, inserted] = provenance.emplace(snapshot.ElementId, snapshot.CardId);
            if (!inserted && it->second != snapshot.CardId)
                throw std::invalid_argument("Parsed element belongs to multiple source cards.");
            if (!cards.count(snapshot.CardId))
                skipped.insert(snapshot.CardId);
        }
        bool changed;
        do {
            changed = false;
            for (const auto& snapshot : snapshots) {
                if (snapshot.CardId.empty() || skipped.count(snapshot.CardId))
                    continue;
                std::set<std::string> references;
                collectReferencedCards(nlohmann::json::parse(snapshot.Json), provenance, references);
                if (std::any_of(references.begin(), references.end(), [&](const auto& card) { return skipped.count(card); }))
                    changed |= skipped.insert(snapshot.CardId).second;
            }
        } while (changed);
        std::map<std::string, std::string> expected;
        std::vector<std::string> jsons;
        for (const auto& snapshot : snapshots) {
            if (!cards.count(snapshot.CardId) || skipped.count(snapshot.CardId))
                continue;
            if (snapshot.ElementId.empty())
                throw std::invalid_argument("Missing parsed element UUID.");
            if (expected.emplace(snapshot.ElementId, snapshot.CardId).second)
                jsons.push_back(snapshot.Json);
        }
        ElementList staged;
        try {
            if (!jsons.empty())
                staged = SysMLv2::Entities::createElementsFromJson(jsons);
            std::map<std::string, ElementList> byCard;
            IdSet seen;
            for (const auto& element : staged) {
                if (!element || survivorIds.count(element->getId()) || !seen.insert(element->getId()).second)
                    throw std::invalid_argument("Invalid, duplicate or colliding parsed element UUID.");
                const auto found = expected.find(idString(element));
                if (found == expected.end())
                    throw std::invalid_argument("Unexpected parsed element UUID.");
                byCard[found->second].push_back(element);
            }
            if (seen.size() != expected.size())
                throw std::invalid_argument("Not all parsed elements were restored.");
            // A cached parser run may return the same UUIDs and payloads. In that case
            // retain the original graph and its persisted dependency UUIDs as well.
            bool unchanged = previous.size() == byCard.size();
            for (const auto& source : previous) {
                const auto found = byCard.find(idString(source.Card));
                if (found == byCard.end() || found->second.size() != source.Elements.size()) {
                    unchanged = false;
                    break;
                }
                std::map<boost::uuids::uuid, std::shared_ptr<Element>> incoming;
                for (const auto& element : found->second)
                    incoming.emplace(element->getId(), element);
                for (const auto& element : source.Elements) {
                    const auto entry = incoming.find(element->getId());
                    if (entry == incoming.end() ||
                        nlohmann::json::parse(entry->second->serializeToJson()) != nlohmann::json::parse(element->serializeToJson())) {
                        unchanged = false;
                        break;
                    }
                }
                if (!unchanged)
                    break;
            }
            if (unchanged) {
                for (const auto& element : staged)
                    disposeLinks(*element);
                return;
            }
            for (const auto& [cardId, graph] : byCard) {
                std::shared_ptr<Element> sourceRoot;
                IdSet ids;
                for (const auto& element : graph) {
                    ids.insert(element->getId());
                    if (element->getType() == "Namespace" && !element->owner() && !element->owningRelationship()) {
                        if (sourceRoot)
                            throw std::invalid_argument("Multiple parser roots for a source card.");
                        sourceRoot = element;
                    }
                }
                if (!sourceRoot || ownedSourceIds(graph, sourceRoot) != ids)
                    throw std::invalid_argument("Parser ownership does not cover the source graph.");
                const auto card = cards.at(cardId);
                auto link = std::make_shared<Dependency>(std::string(ParsedSourceName));
                link->setClient(sourceRoot);
                link->setSupplier(card);
                link->setSource({sourceRoot});
                link->setTarget({card});
                if (survivorIds.count(link->getId()) || !seen.insert(link->getId()).second)
                    throw std::invalid_argument("Parsed-source dependency UUID collision.");
                staged.push_back(link);
            }
            // Existing objects referring to any old parser object cannot be safely rebound
            // in place, even if a subsequent parse happens to reuse its UUID.
            requireNoRemovedReferences(survivors, old);
            auto candidate = survivors;
            candidate.insert(candidate.end(), staged.begin(), staged.end());
            documentParsedSources(candidate, root); // Validate before changing the current graph.
            elements.reserve(elements.size() + staged.size());
        } catch (...) {
            for (const auto& element : staged)
                if (element)
                    disposeLinks(*element);
            throw;
        }
        disposeAndErase(elements, old);
        elements.insert(elements.end(), staged.begin(), staged.end());
    }

    // Ensure that a valid document root exists.
    std::shared_ptr<KerML::Entities::Element> ensureDocumentRootPackage(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::string& packageName) {
        using namespace KerML::Entities;
        std::set<boost::uuids::uuid> ids;
        std::vector<std::shared_ptr<TextualRepresentation>> blocks;
        for (const auto& element : elements) {
            if (!element || !ids.insert(element->getId()).second)
                throw std::invalid_argument("Null or duplicate element in document.");
            if (auto block = std::dynamic_pointer_cast<TextualRepresentation>(element))
                blocks.push_back(block);
        }

        auto root = findDocumentRootPackage(elements);
        const auto parsed = documentParsedElementIds(elements, root);
        blocks.erase(std::remove_if(blocks.begin(), blocks.end(), [&](const auto& block) {
            return parsed.count(block->getId()) != 0;
        }), blocks.end());
        if (!root) {
            // An empty root has no membership by which to identify it. Reuse only a unique, empty, unowned package with the expected name. Never select an arbitrary model package.
            for (const auto& element : elements) {
                if (element->getType() != "Package" || element->owner() || element->owningRelationship() ||
                    element->hasUnresolvedJsonReferences() || !element->ownedRelationship().empty() ||
                    !element->ownedElements().empty() || element->declaredName().value_or("") != packageName)
                    continue;
                if (root)
                    throw std::invalid_argument("Ambiguous empty document root package.");
                root = element;
            }
        }

        DocumentMemberships memberships;
        if (root)
            memberships = documentMemberships(root);
        std::set<boost::uuids::uuid> attached;
        for (const auto& membership : memberships) {
            requireContained(elements, membership);
            requireContained(elements, membership->memberElement());
            attached.insert(membership->memberElement()->getId());
        }
        // Validate before changing the document.
        for (const auto& block : blocks)
            if (!attached.count(block->getId()))
                requireUnowned(block);

        if (!root) {
            // Reuse the existing typed factory for a single new package, never for block copies.
            root = createDocumentStructure(packageName, {}).front();
            elements.push_back(root);
        }
        auto index = memberships.size();
        for (const auto& block : blocks)
            if (!attached.count(block->getId()))
                insertDocumentBlock(elements, root, block, index++);
        return root;
    }

    void moveDocumentBlock(const std::shared_ptr<KerML::Entities::Element>& root, std::size_t from, std::size_t to) {
        const auto previous = documentMemberships(root);
        if (from >= previous.size() || to >= previous.size())
            throw std::out_of_range("Invalid document block index.");
        if (from == to)
            return;
        auto ordered = previous;
        const auto moved = ordered[from];
        ordered.erase(ordered.begin() + from);
        ordered.insert(ordered.begin() + to, moved);
        updateDocumentMemberships(root, previous, ordered);
    }

    void insertDocumentBlock(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root,
        const std::shared_ptr<KerML::Entities::TextualRepresentation>& block,
        std::size_t index) {
        using namespace KerML::Entities;
        requireContained(elements, root);
        requireUnowned(block);
        const auto previous = documentMemberships(root);
        if (index > previous.size())
            throw std::out_of_range("Invalid document insertion index.");
        const auto existing = std::find_if(elements.begin(), elements.end(), [&block](const auto& element) {
            return element && element->getId() == block->getId();
        });
        if (existing != elements.end() && *existing != block)
            throw std::invalid_argument("A different block with the same UUID is already in Elements.");
        const bool alreadyContained = existing != elements.end();

        auto membership = std::make_shared<OwningMembership>();
        membership->setSource({root});
        membership->setTarget({block});
        membership->setOwningRelatedElement(root);
        membership->setOwnedRelatedElements({block});
        membership->setMemberElement(block);
        membership->setOwnedMemberElement(block);
        membership->setMembershipOwningNamespace(documentNamespace(root));
        membership->setOwner(root);
        membership->setOwnedElement({block});
        block->setOwner(root);
        block->setOwningRelationship(membership);

        auto ordered = previous;
        ordered.insert(ordered.begin() + index, membership);
        updateDocumentMemberships(root, previous, ordered);
        elements.push_back(membership);
        if (!alreadyContained)
            elements.push_back(block);
    }

    void removeDocumentBlock(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root,
        std::size_t index) {
        using namespace KerML::Entities;
        requireContained(elements, root);
        const auto previous = documentMemberships(root);
        if (index >= previous.size())
            throw std::out_of_range("Invalid document removal index.");
        const auto membership = previous[index];
        const auto block = membership->memberElement();
        requireContained(elements, membership);
        requireContained(elements, block);
        if (block->hasUnresolvedJsonReferences() || !block->ownedRelationship().empty() ||
            !block->ownedElements().empty() || !membership->ownedRelationship().empty())
            throw std::invalid_argument("Cannot remove a block with dependent elements yet.");

        // Plan the entire deletion before touching the document, including semantic dependents.
        auto removed = affectedSourceIds(documentParsedSources(elements, root), block->getId());
        removed.insert(block->getId());
        removed.insert(membership->getId());
        auto survivors = withoutIds(elements, removed);
        // The root's ordered membership references are updated below. It must not
        // reference removed parser objects, which are deliberately not owned by it.
        auto semanticRemoved = removed;
        semanticRemoved.erase(block->getId());
        semanticRemoved.erase(membership->getId());
        requireNoRemovedReferences({root}, semanticRemoved);
        survivors.erase(std::remove(survivors.begin(), survivors.end(), root), survivors.end());
        requireNoRemovedReferences(survivors, removed);

        auto ordered = previous;
        ordered.erase(ordered.begin() + index);
        updateDocumentMemberships(root, previous, ordered);
        disposeAndErase(elements, removed);
    }
}
