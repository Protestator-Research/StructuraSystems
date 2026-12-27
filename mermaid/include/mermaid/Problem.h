/**
 * Problems found while reading a diagram.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_PROBLEM_H
#define STRUCTURASYSTEMS_MERMAID_PROBLEM_H

#include <string>

namespace StructuraSystems::Mermaid {
    enum class Severity {
        Warning,  ///< The diagram can be drawn as written, but something is probably not meant like that.
        Error     ///< A part of the text is not understood or not possible; the diagram is incomplete there.
    };

    /** One problem with its place in the original text. */
    struct Problem {
        Severity Level = Severity::Error;
        int Line = 1;       ///< From 1.
        int Column = 0;     ///< From 0, counted in Unicode code points.
        int Length = 0;     ///< Code points.
        std::string Message;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_PROBLEM_H
