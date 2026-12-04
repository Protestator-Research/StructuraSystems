//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <algorithm>
#include <map>
#include <set>
#include <boost/uuid/uuid.hpp>
#include <nlohmann/json.hpp>
#include <kerml/root/elements/Element.h>
#include <kerml/root/elements/Relationship.h>
#include <kerml/root/namespaces/Membership.h>
#include <sysmlv2/rest/entities/CommitRequest.h>
#include <sysmlv2/rest/entities/DataIdentity.h>
#include <sysmlv2/rest/entities/DataVersion.h>
#include <sysmlv2/rest/entities/JSONEntities.h>
#include <sysmlv2/rest/serialization/SysMLv2Deserializer.h>

//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include "CommitDelta.h"
#include "DocumentStructure.h"

namespace StructuraSystems::Client {
    namespace {
        bool isTextualRepresentation(const std::shared_ptr<KerML::Entities::Element> &element) {
            auto type = element->getType();
            std::transform(type.begin(), type.end(), type.begin(), ::tolower);
            return type == SysMLv2::REST::TEXTUAL_REPRESENTATION_TYPE;
        }

        // The normalizer may represent unresolved references differently. Compare
        // resolved ownership and relationship order explicitly as well.
        bool ownershipChanged(const std::shared_ptr<KerML::Entities::Element> &before,
                              const std::shared_ptr<KerML::Entities::Element> &after) {
            if (before->hasUnresolvedJsonReferences() || after->hasUnresolvedJsonReferences())
                return false; // the JSON comparison handles unresolved references
            const auto id = [](const auto &element) {
                return element ? element->getId() : boost::uuids::uuid{};
            };
            if (id(before->owner()) != id(after->owner()) ||
                id(before->owningRelationship()) != id(after->owningRelationship()))
                return true;
            const auto left = before->ownedRelationship();
            const auto right = after->ownedRelationship();
            return !std::equal(left.begin(), left.end(), right.begin(), right.end(),
                               [&](const auto &a, const auto &b) { return id(a) == id(b); });
        }

        bool deletedDocumentMembership(
            const std::shared_ptr<KerML::Entities::Element> &element,
            const std::map<boost::uuids::uuid, std::shared_ptr<KerML::Entities::Element>> &baseById,
            const std::map<boost::uuids::uuid, std::shared_ptr<KerML::Entities::Element>> &currentById) {
            using namespace KerML::Entities;
            if (element->getType() != "OwningMembership" || element->hasUnresolvedJsonReferences())
                return false;
            const auto membership = std::dynamic_pointer_cast<Membership>(element);
            const auto relationship = std::dynamic_pointer_cast<Relationship>(element);
            if (!membership || !relationship)
                return false;
            const auto root = relationship->owningRelatedElement();
            const auto block = membership->memberElement();
            const auto owned = relationship->ownedRelatedElement();
            if (!root || root->getType() != "Package" || root->owner() || root->owningRelationship() ||
                root->hasUnresolvedJsonReferences() || !block || !isTextualRepresentation(block) ||
                owned.size() != 1 || owned.front() != block || block->owner() != root ||
                block->owningRelationship() != relationship || !baseById.count(block->getId()) ||
                currentById.count(block->getId()))
                return false;
            const auto baseRelationships = root->ownedRelationship();
            if (std::find(baseRelationships.begin(), baseRelationships.end(), relationship) == baseRelationships.end())
                return false;
            const auto currentRoot = currentById.find(root->getId());
            if (currentRoot == currentById.end() || currentRoot->second->hasUnresolvedJsonReferences())
                return false;
            const auto currentRelationships = currentRoot->second->ownedRelationship();
            return std::none_of(currentRelationships.begin(), currentRelationships.end(), [&](const auto &entry) {
                return entry && entry->getId() == element->getId();
            });
        }

        /**
         * The serialization as JSON value, so that the order of the keys and the formatting do not matter. The text is read
         * and written once more by the deserializer of the sysmllib, the way the elements from the server were created, so
         * that an element of the document and the same element from the server have the same form.
         */
        nlohmann::json serialized(const std::shared_ptr<KerML::Entities::Element> &element) {
            std::string text = element->serializeToJson();
            try {
                if (const auto reread = std::dynamic_pointer_cast<KerML::Entities::Element>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(text)))
                    text = reread->serializeToJson();
            } catch (const std::exception &) {
                // The text of the element itself is compared.
            }
            auto json = nlohmann::json::parse(text, nullptr, false);
            // An element that cannot be serialized is treated as changed, so that the server can reject it.
            return json.is_discarded() ? nlohmann::json(nullptr) : json;
        }
    }

    CommitDelta computeCommitDelta(const std::vector<std::shared_ptr<KerML::Entities::Element>> &base,
                                   const std::vector<std::shared_ptr<KerML::Entities::Element>> &document) {
        CommitDelta delta;

        std::map<boost::uuids::uuid, std::shared_ptr<KerML::Entities::Element>> baseById;
        for (const auto &element : base)
            if (element != nullptr)
                baseById[element->getId()] = element;

        std::set<boost::uuids::uuid> inDocument;
        std::map<boost::uuids::uuid, std::shared_ptr<KerML::Entities::Element>> currentById;
        std::vector<std::shared_ptr<SysMLv2::REST::DataVersion>> updates;
        for (const auto &element : document) {
            if (element == nullptr || !inDocument.insert(element->getId()).second)
                continue;

            currentById.emplace(element->getId(), element);
            const auto baseElement = baseById.find(element->getId());
            if (baseElement == baseById.end()) {
                delta.Changes.push_back(std::make_shared<SysMLv2::REST::DataVersion>(element));
                ++delta.Created;
            } else if (const auto current = serialized(element); current.is_null() || ownershipChanged(baseElement->second, element) || serialized(baseElement->second) != current) {
                auto identity = std::make_shared<SysMLv2::REST::DataIdentity>(element->getId());
                updates.push_back(std::make_shared<SysMLv2::REST::DataVersion>(element, identity));
                ++delta.Updated;
            }
        }
        delta.Changes.insert(delta.Changes.end(), updates.begin(), updates.end());

        // Only previously identified, complete parsed-source graphs may be removed. An unrelated server element remains protected even if absent from the client vector.
        const auto managed = documentParsedElementIds(base, findDocumentRootPackage(base));
        // Validating by intern calling documentParsedSources() by their memberships and dependecies. 
        documentParsedElementIds(document, findDocumentRootPackage(document));
        std::set<boost::uuids::uuid> removedSemantic;
        for (const auto &id : managed)
            if (!inDocument.count(id))
                removedSemantic.insert(id);
        if (!removedSemantic.empty()) {
            auto survivors = document;
            for (const auto &element : base) {
                if (!element || inDocument.count(element->getId()) || removedSemantic.count(element->getId()) ||
                    isTextualRepresentation(element) || deletedDocumentMembership(element, baseById, currentById))
                    continue;
                survivors.push_back(element);
            }
            // Checking Dangling References 
            requireNoRemovedReferences(survivors, removedSemantic);
        }

        // Deletions in the order of the base.
        for (const auto &element : base) {
            if (element == nullptr || inDocument.count(element->getId()) != 0 ||
                (!isTextualRepresentation(element) && !removedSemantic.count(element->getId()) &&
                  !deletedDocumentMembership(element, baseById, currentById)))
                continue;
            auto identity = std::make_shared<SysMLv2::REST::DataIdentity>(element->getId());
            delta.Changes.push_back(std::make_shared<SysMLv2::REST::DataVersion>(nullptr, identity));
            ++delta.Deleted;
        }
        return delta;
    }

    std::shared_ptr<SysMLv2::REST::CommitRequest> buildCommitRequest(const std::string &description, const CommitDelta &delta) {
        return std::make_shared<SysMLv2::REST::CommitRequest>(description, delta.Changes);
    }

    std::string commitEndpoint(const std::string &projectId, const std::string &branchId) {
        return "projects/" + projectId + "/commits?branchId=" + branchId;
    }
}
