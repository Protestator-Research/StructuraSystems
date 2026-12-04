#pragma once

#include <cstddef>
#include <memory>
#include <vector>
#include <string>
#include <set>
#include <boost/uuid/uuid.hpp>


namespace KerML::Entities{
    /*
    Element, Forward declaration for Base class for KerML elements.
    TextualRepresentation, Forward declaration for Class representing textual document blocks (Markdown, SysML,...).
    */
    class Element;
    class TextualRepresentation;
}

namespace StructuraSystems::Client{
    /** Plain worker thread data. Doesnt contain a pointer into the parser workspace. */
    struct ParsedElementSnapshot {
        std::string CardId;
        std::string ElementId;
        std::string Json;
    };

    /** A view of a persisted source association, not a second model container. */
    struct ParsedSource {
        std::shared_ptr<KerML::Entities::TextualRepresentation> Card;
        std::shared_ptr<KerML::Entities::Element> Link;
        std::vector<std::shared_ptr<KerML::Entities::Element>> Elements; ///< Root namespace first
    };

    /**
     * @brief Retrieves the parsed-source graphs associated with the document blocks.
     *
     * Identifies persisted StructuraParsedSource dependencies linking parser
     * namespaces to their corresponding TextualRepresentations. Collects the
     * owned parser elements and validates their associations and ownership.
     *
     * @param elements All elements of the document.
     * @param root The root package of the document.
     * @return Parsed sources in document-block order.
     * @throws std::invalid_argument If a parsed-source association is invalid,
     * unresolved, ambiguous or has overlapping ownership.
     */
    std::vector<ParsedSource> documentParsedSources(
        const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root);

    /** UUIDs of parser elements and their provenance dependencies, derived on demand. */
    std::set<boost::uuids::uuid> documentParsedElementIds(
        const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root);

    /** Replaces only the previous parser generation. The document and unrelated models retain their objects.
     * @param activeCards UUIDs of the current code cards. Missing sources and their dependents are skipped.
     */
    void replaceDocumentParsedSources(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root,
        const std::vector<ParsedElementSnapshot>& snapshots,
        const std::set<std::string>& activeCards);

    /** Removes the selected source graph and its transitive dependents; refuses external references. */
    void removeDocumentParsedSource(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root,
        const boost::uuids::uuid& cardId);

    /** Removes all managed source graphs and their provenance dependencies, not unrelated elements. */
    void clearDocumentParsedSources(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root);

    /** Refuses removal if a surviving element still references any of the removed UUIDs. */
    void requireNoRemovedReferences(
        const std::vector<std::shared_ptr<KerML::Entities::Element>>& survivors,
        const std::set<boost::uuids::uuid>& removed);

    /**
     * @brief Returns the textual document blocks in document order.
     * @param elements All elements of the document.
     * @param warnings Optional container for warnings.
     * @return Ordered textual representations.
     */
    std::vector<std::shared_ptr<KerML::Entities::TextualRepresentation>> orderedDocumentBlocks(
        const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, std::vector<std::string>* warnings = nullptr
    );
    /**
     * @brief Finds a root package that owns document blocks, not an unrelated model package.
     * @param elements Elements of the downloaded document.
     * @return Root package, or nullptr if no document root is identifiable.
     */
    std::shared_ptr<KerML::Entities::Element> findDocumentRootPackage(
        const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements
    );
    /**
     * @brief Creates or rebuilds the local document structure in block order.
     * @param packageName Name of a newly created root package.
     * @param blocks Textual representations in document order.
     * @param previousRoot Optional existing document root; its UUID and the memberships of surviving blocks are reused.
     * @return Root package, owning memberships and linked copies of the blocks. An empty document still has a local root package.
     * @throws std::invalid_argument If a block is null or duplicated.
     */
    std::vector<std::shared_ptr<KerML::Entities::Element>>
    createDocumentStructure(
        const std::string& packageName,
        const std::vector<std::shared_ptr<KerML::Entities::TextualRepresentation>>& blocks,
        const std::shared_ptr<KerML::Entities::Element>& previousRoot = nullptr
    );

    /**
     * @brief Finds or creates the document root and attaches unowned blocks in document order.
     * @param elements The authoritative element container, modified in place.
     * @param packageName Name of a new root; also used to recognize an empty document root.
     * @return The existing or newly created root package, including for an empty document.
     * @note Does not mark the document modified or perform a commit.
     * @throws std::invalid_argument If the document contains ambiguous or unsupported ownership.
     */
    std::shared_ptr<KerML::Entities::Element> ensureDocumentRootPackage(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::string& packageName);

    /**
     * @brief Moves an existing document membership to a new block index (zero-based).
     * @note No model elements are recreated. Non-document relationships are retained.
     * @throws std::out_of_range If either block index is invalid.
     */
    void moveDocumentBlock(const std::shared_ptr<KerML::Entities::Element>& root,
                           std::size_t from, std::size_t to);

    /**
     * @brief Adds an unowned block and its owning membership at the given block index.
     * @param elements The authoritative element container, containing the root.
     * @param root The document root package.
     * @param block The actual block object, possibly already in elements (legacy document).
     * @param index Zero-based insertion index, including the end of the document.
     */
    void insertDocumentBlock(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root,
        const std::shared_ptr<KerML::Entities::TextualRepresentation>& block,
        std::size_t index);

    /**
     * @brief Removes a document block and its owning membership from the graph and container.
     * @note Also removes managed parser graphs of the card and its transitive dependents.
     * Refuses removal if an unrelated element still references a removed object.
     * The root is retained even after removing the last block.
     */
    void removeDocumentBlock(
        std::vector<std::shared_ptr<KerML::Entities::Element>>& elements,
        const std::shared_ptr<KerML::Entities::Element>& root,
        std::size_t index);
}
