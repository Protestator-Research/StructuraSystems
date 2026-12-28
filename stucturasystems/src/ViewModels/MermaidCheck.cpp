//
// What the client needs to know about the text of a Mermaid card: the kind of diagram and its problems.
//

#include "MermaidCheck.h"

#include <algorithm>

#include <mermaid/Parser.h>

namespace StructuraSystems::Client {
    namespace {
        /**
         * The parser takes a single '\r' as line break, computeProblemMarks ends lines at '\n' only. Converts a position of
         * the parser into one of the latter. (A byte order mark is no issue: QString::fromStdString drops it, as the parser.)
         */
        void toBodyPosition(const QString &body, int &line, int &column) {
            qsizetype pos = 0;
            int currentLine = 1;
            int bodyLine = 1;
            int bodyColumn = 0;
            int currentColumn = 0;
            while (pos < body.size() && (currentLine < line || currentColumn < column)) {
                const QChar c = body.at(pos);
                const bool crlf = c == u'\r' && pos + 1 < body.size() && body.at(pos + 1) == u'\n';
                if (c == u'\n' || (c == u'\r' && !crlf)) {
                    if (currentLine == line)
                        break;
                    currentLine++;
                    currentColumn = 0;
                } else {
                    currentColumn++;
                }
                if (c == u'\n') {
                    bodyLine++;
                    bodyColumn = 0;
                } else {
                    bodyColumn++;
                }
                pos += c.isHighSurrogate() && pos + 1 < body.size() && body.at(pos + 1).isLowSurrogate() ? 2 : 1;
            }
            line = bodyLine;
            column = bodyColumn + std::max(0, column - currentColumn);
        }
    }

    QVariantMap MermaidInfo::toMap() const {
        const char *kind = "empty";
        switch (Type) {
            case Kind::Empty: break;
            case Kind::Sequence: kind = "sequence"; break;
            case Kind::Class: kind = "class"; break;
            case Kind::State: kind = "state"; break;
            case Kind::Flowchart: kind = "flowchart"; break;
            case Kind::Er: kind = "er"; break;
            case Kind::Other: kind = "other"; break;
        }
        return {{"kind", QString::fromLatin1(kind)},
                {"errors", HasErrors},
                {"diagram", HasDiagram},
                {"title", Title},
                {"description", Description}};
    }

    MermaidInfo checkMermaid(const std::string &body) {
        MermaidInfo info;
        const QString text = QString::fromStdString(body);
        if (QStringView(text).trimmed().isEmpty())
            return info;

        using StructuraSystems::Mermaid::DiagramType;
        const auto result = StructuraSystems::Mermaid::parseDiagram(body);
        switch (result.Type) {
            case DiagramType::Sequence: info.Type = MermaidInfo::Kind::Sequence; break;
            case DiagramType::Class: info.Type = MermaidInfo::Kind::Class; break;
            case DiagramType::State: info.Type = MermaidInfo::Kind::State; break;
            case DiagramType::Flowchart: info.Type = MermaidInfo::Kind::Flowchart; break;
            case DiagramType::Er: info.Type = MermaidInfo::Kind::Er; break;
            case DiagramType::Other:
                info.Type = MermaidInfo::Kind::Other;
                return info;
        }
        info.HasErrors = result.hasErrors();
        info.HasDiagram = result.HasContent;
        info.Title = QString::fromStdString(result.Title);
        info.Description = QString::fromStdString(result.Description);
        for (const auto &found : result.Problems) {
            Problem problem;
            problem.Message = QString::fromStdString(found.Message);
            problem.Line = found.Line;
            problem.Column = found.Column;
            problem.Severity = found.Level == StructuraSystems::Mermaid::Severity::Error ? 3 : 2;
            toBodyPosition(text, problem.Line, problem.Column);
            info.Problems.append(problem);
        }
        return info;
    }
}
