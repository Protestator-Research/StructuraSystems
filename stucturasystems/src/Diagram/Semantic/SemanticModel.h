//
// Semantic layer of the diagram editor: the SysML v2 element tree plus the relationships
// drawn as edges. Contains no layout information and has no Qt dependency, so the
// diagram editor (graphic -> text) and a later importer (text -> graphic) can share it.
//

#ifndef STRUCTURASYSTEMS_DIAGRAM_SEMANTICMODEL_H
#define STRUCTURASYSTEMS_DIAGRAM_SEMANTICMODEL_H

#include "SysMLElement.h"

#include <functional>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace StructuraSystems::Diagram {

    /// Thrown when a modification would violate the RelationshipRules or reference unknown ids.
    class ModelError : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
    };

    struct ModelChange {
        enum class Type {
            ElementAdded,
            ElementRemoved,
            ElementChanged,
            ElementReparented,
            RelationshipAdded,
            RelationshipRemoved,
            RelationshipChanged
        };

        Type ChangeType;
        std::uint64_t Id; ///< ElementId or RelationshipId, depending on ChangeType
    };

    class SemanticModel {
    public:
        using Listener = std::function<void(const ModelChange &)>;
        using ListenerToken = std::size_t;

        SemanticModel() = default;

        // --- elements -------------------------------------------------------------------
        /// Names must be unique among the siblings; Textual elements may have an empty name and are not checked,
        /// as are unnamed constraints and requirements (mayBeUnnamed: "require constraint { ... }", "objective").
        ElementId addElement(ElementKind kind, const std::string &name, ElementId owner = RootId);
        /// Removes the element, all owned elements (recursively) and every relationship touching them.
        void removeElement(ElementId id);
        void rename(ElementId id, const std::string &name);
        void setTypeName(ElementId id, const std::string &typeName);
        void setMultiplicity(ElementId id, std::optional<Multiplicity> multiplicity);
        void setPerformStyle(ElementId id, PerformStyle style);
        /// "perform a.b;": the name of a reference perform is the dotted path of the performed action.
        void setPerformsPath(ElementId id, bool path);
        /// Words before the keyword, e.g. {"derived", "#measurable"} (each a non-empty single word).
        void setPrefixes(ElementId id, std::vector<std::string> prefixes);
        /// Value of a part or attribute; empty expression removes it. op: "=", ":=", "default", "default =", ...
        void setValue(ElementId id, const std::string &op, const std::string &expression);
        /// References after ":>" that are not elements of the model (written as they are).
        void setExternalSpecializations(ElementId id, std::vector<std::string> references);
        /// ":>" (empty), "subsets" for a usage or "specializes" for a definition.
        void setSpecializationKeyword(ElementId id, const std::string &keyword);
        /// "references x" / "::> x" of a usage (empty reference: none).
        void setReferencedFeature(ElementId id, const std::string &keyword, const std::string &reference);
        /// Constraint/calc only: body expression (empty removes it).
        void setExpression(ElementId id, const std::string &expression);
        /// Keyword as written instead of the default one of the kind (std::nullopt = default), e.g. "function",
        /// "assert constraint", "feature", "" (parameter without keyword). Letters and single spaces only.
        void setDeclaredKeyword(ElementId id, std::optional<std::string> keyword);
        /// "ordered", "nonunique", "ordered nonunique" after the multiplicity of a usage (empty removes them).
        void setMultiplicityQualifiers(ElementId id, const std::string &qualifiers);
        /// Short name (id) written between < >: a basic name ("R1") or a quoted one ("'1.2'"); empty removes it.
        void setShortName(ElementId id, const std::string &shortName);
        /// Usages: features redefined (as written, e.g. "eng", "Vehicle::mass") after keyword ":>>" or "redefines";
        /// no references removes them. nameFromRedefinition: written without a name of its own ("part :>> cyl[4];"),
        /// the element must then be named like the last segment of the first reference.
        void setRedefinitions(ElementId id, const std::string &keyword, std::vector<std::string> references,
                              bool nameFromRedefinition);
        /// Action usage only: send / accept / assign / terminate / if / while / loop / for and what follows the keyword
        /// (one line, no ';', '{', '}' outside of strings; empty only for loop and terminate). Plain clears it.
        void setActionForm(ElementId id, ActionForm form, const std::string &clause);
        /// loop / while: condition after "until" (empty removes it).
        void setUntilCondition(ElementId id, const std::string &condition);
        /// Action usage owned by an if action: its else branch (at most one per if).
        void setElseBranch(ElementId id, bool elseBranch);
        /// if / while / loop / for / else branch: "loop action name { ... }" instead of "action name loop { ... }".
        void setNamedInBody(ElementId id, bool namedInBody);
        /// Action usage / control node: written as "then action b;" behind the source of its succession.
        void setDeclaredWithThen(ElementId id, bool declaredWithThen);
        /// import / alias / expose / render / filter: what follows the keyword, as written (one line, no ';', '{', '}'
        /// outside of strings, not empty).
        void setTarget(ElementId id, const std::string &target);
        /// Metadata usage: the annotated elements after "about" as written (empty: about its owner).
        void setAbout(ElementId id, std::vector<std::string> references);
        /// An empty line in front of the element (kept from the text it was read from).
        void setBlankLineBefore(ElementId id, bool blankLine);
        /// State usage / definition: "parallel" (concurrent nested states).
        void setParallel(ElementId id, bool parallel);
        /// Textual only: statement text, its keywords and its name (may be empty).
        void setText(ElementId id, const std::string &text, const std::string &keyword, const std::string &name);
        /// Composition: moves the element below a new owner (appended as last child).
        void reparent(ElementId id, ElementId newOwner);
        /// Moves the element to another place among its siblings (0 = first; larger values = last).
        void setChildIndex(ElementId id, std::size_t index);

        [[nodiscard]] bool contains(ElementId id) const;
        [[nodiscard]] const SysMLElement &element(ElementId id) const;
        /// Children of an owner in their textual order. RootId returns the top-level elements.
        [[nodiscard]] const std::vector<ElementId> &children(ElementId owner) const;
        /// e.g. "vehicle::engine::cylinders"
        [[nodiscard]] std::string qualifiedName(ElementId id) const;
        /// Ids from the top-level element down to id (inclusive).
        [[nodiscard]] std::vector<ElementId> ownershipPath(ElementId id) const;
        /// true if ancestor owns descendant directly or indirectly.
        [[nodiscard]] bool isAncestor(ElementId ancestor, ElementId descendant) const;
        [[nodiscard]] std::size_t elementCount() const { return Elements.size(); }

        // --- relationships --------------------------------------------------------------
        RelationshipId addRelationship(RelationshipKind kind, ElementId source, ElementId target);
        /// The same, also if a relationship of this kind between source and target exists (n-ary ones next to binary).
        RelationshipId addFurtherRelationship(RelationshipKind kind, ElementId source, ElementId target);
        /// "connect tank.fuelOut to engine.fuelIn": the ends are tank and engine, the features those of their
        /// definitions that are connected (checked with RelationshipRules::canRelate with features).
        RelationshipId addRelationship(RelationshipKind kind, ElementId source, ElementId target,
                                       const std::string &sourceFeature, const std::string &targetFeature);
        void removeRelationship(RelationshipId id);
        /// Name and type of a connection, flow or interface (empty = none); a flow's type is its item ("flow of T").
        void setRelationshipLabel(RelationshipId id, const std::string &name, const std::string &typeName);
        /// Guard of a succession; trigger, guard and effect of a transition (empty = none).
        void setBehaviorDetails(RelationshipId id, const std::string &guard, const std::string &trigger,
                                const std::string &effect);
        /// Flow only: flow definition after ':' ("flow : FuelFlow of Fuel from a to b;"), empty = none.
        void setFlowDefinition(RelationshipId id, const std::string &definition);
        /// Connection, flow, interface, binding: the features of the ends meant ("fuel", "a.b"; empty = the end).
        void setEndFeatures(RelationshipId id, const std::string &sourceFeature, const std::string &targetFeature);
        /// Further ends of an n-ary connection (targets only) or dependency (clients and suppliers); nary: a connection
        /// written "connect (a, b, ...)".
        void setExtraEnds(RelationshipId id, std::vector<ElementId> sources, std::vector<ElementId> targets, bool nary);
        /// "[0..1]", "[1]" (or empty) at the ends of a binary connection or interface.
        void setEndMultiplicities(RelationshipId id, const std::string &source, const std::string &target);
        /// Flow only: written as "succession flow ..." (after the source ends, before the target starts).
        void setSuccessionFlow(RelationshipId id, bool successionFlow);
        /// Where the relationship is written in its body (see Relationship::After).
        void setRelationshipAfter(RelationshipId id, std::optional<ElementId> after);
        /// Message only: written as "then message ..." (true) or "message ..." (false).
        void setSequenced(RelationshipId id, bool sequenced);
        /// Allocation only: the allocation this one refines (written in its body); std::nullopt = top level.
        /// Removing an allocation removes the allocations that refine it.
        void setParentRelationship(RelationshipId id, std::optional<RelationshipId> parent);
        /// Message, allocation, dependency: the body it is declared in (RootId = top level); std::nullopt = the
        /// innermost element owning both ends. Reset when that element is removed.
        /// Satisfy: its source ("satisfy r;" in the body of the satisfying view or part) or std::nullopt
        /// ("satisfy r by s;" in the innermost common owner).
        void setRelationshipContext(RelationshipId id, std::optional<ElementId> context);
        /// Moves the relationship to another place in the order of all relationships (the order of the text;
        /// 0 = first, larger values = last).
        void setRelationshipIndex(RelationshipId id, std::size_t index);
        [[nodiscard]] bool containsRelationship(RelationshipId id) const;
        [[nodiscard]] const Relationship &relationship(RelationshipId id) const;
        /// All relationships in creation order.
        [[nodiscard]] const std::vector<Relationship> &relationships() const { return Relationships; }

        // --- change notification (later bridged to Qt signals by the editor model) ------
        ListenerToken addListener(Listener listener);
        void removeListener(ListenerToken token);

    private:
        /// Every element on the way from where the relationship is written to each of its ends has a name.
        [[nodiscard]] bool referenceable(const Relationship &relationship) const;
        SysMLElement &mutableElement(ElementId id);
        std::vector<ElementId> &mutableChildren(ElementId owner);
        void ensureUniqueSiblingName(ElementId owner, const std::string &name, ElementId ignore, ElementKind kind) const;
        void notify(ModelChange::Type type, std::uint64_t id) const;

        std::map<ElementId, SysMLElement> Elements;
        std::vector<ElementId> RootElements;
        std::vector<Relationship> Relationships;
        std::map<ListenerToken, Listener> Listeners;

        ElementId NextElementId = 1;
        RelationshipId NextRelationshipId = 1;
        ListenerToken NextListenerToken = 1;
    };
}

#endif //STRUCTURASYSTEMS_DIAGRAM_SEMANTICMODEL_H
