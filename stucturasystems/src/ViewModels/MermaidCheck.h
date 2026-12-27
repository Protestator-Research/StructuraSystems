//
// What the client needs to know about the text of a Mermaid card: the kind of diagram and its problems.
//

#ifndef STRUCTURASYSTEMS_MERMAIDCHECK_H
#define STRUCTURASYSTEMS_MERMAIDCHECK_H

#include <string>

#include <QList>
#include <QString>
#include <QVariantMap>

#include "ProblemListModel.h"

namespace StructuraSystems::Client {
    /** Result of reading the body of one Mermaid card. */
    struct MermaidInfo {
        enum class Kind {
            Empty,      ///< Nothing but white space
            Sequence,   ///< A sequence diagram, or a text that should be one (see Problems)
            Other       ///< Another kind of Mermaid diagram, which is not drawn yet
        };

        Kind Type = Kind::Empty;
        bool HasErrors = false;
        bool HasParticipants = false;   ///< There is something to draw
        QString Title;                  ///< accTitle, else the title of the diagram
        QString Description;            ///< accDescr
        /**
         * Errors (severity 3) and warnings (severity 2), only set for Kind::Sequence. Line (from 1) and column (code points
         * from 0) refer to the body as computeProblemMarks reads it: lines end at '\n'. Row, ElementId and DocumentTitle are
         * not set.
         */
        QList<Problem> Problems;

        /** For QML: {kind: "empty" | "sequence" | "other", errors, diagram, title, description}. */
        [[nodiscard]] QVariantMap toMap() const;
    };

    /** Reads the body of a Mermaid card. Never throws for broken input. */
    MermaidInfo checkMermaid(const std::string &body);
}

#endif //STRUCTURASYSTEMS_MERMAIDCHECK_H
