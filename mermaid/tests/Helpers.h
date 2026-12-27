/**
 * Short access to parsed diagrams.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_TESTHELPERS_H
#define STRUCTURASYSTEMS_MERMAID_TESTHELPERS_H

#include "mermaid/Parser.h"
#include "TestFramework.h"

#include <string>
#include <vector>

namespace Testing {
    using namespace StructuraSystems::Mermaid;

    /** Parses the statements below a `sequenceDiagram` header (so the first statement is in line 2). */
    inline ParseResult diagram(const std::string &statements) {
        return parseSequenceDiagram("sequenceDiagram\n" + statements);
    }

    inline std::string describe(const ParseResult &result) {
        std::string text;
        for (const Problem &problem : result.Problems) {
            text += std::to_string(problem.Line) + ":" + std::to_string(problem.Column) + " " + problem.Message + "\n";
        }
        return text;
    }

    inline std::vector<Event> eventsOf(const ParseResult &result, EventKind kind) {
        std::vector<Event> events;
        for (const Event &event : result.Diagram.Events) {
            if (event.Kind == kind) events.push_back(event);
        }
        return events;
    }

    inline std::vector<Message> messagesOf(const ParseResult &result) {
        std::vector<Message> messages;
        for (const Event &event : eventsOf(result, EventKind::Message)) messages.push_back(event.Message);
        return messages;
    }

    /** "id>id" of a message. */
    inline std::string route(const ParseResult &result, const Message &message) {
        return result.Diagram.Participants[message.From].Id + ">" + result.Diagram.Participants[message.To].Id;
    }
}

#define CHECK_CLEAN(result)                                                                 \
    do {                                                                                    \
        if (!(result).Problems.empty()) Testing::fail(__FILE__, __LINE__, Testing::describe(result)); \
    } while (false)

#endif //STRUCTURASYSTEMS_MERMAID_TESTHELPERS_H
