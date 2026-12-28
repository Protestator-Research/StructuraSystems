//
// Tests of the Mermaid cards of the DocumentModel: language, round trip through the Markdown file, problems and their
// places, other diagram types, and that nothing of it reaches the SysML / KerML parser.
//

#include <memory>
#include <string>
#include <vector>

#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <kerml/root/annotations/TextualRepresentation.h>
#include <kerml/root/elements/Element.h>
#include <nlohmann/json.hpp>
#include <sysml/model/ElementFactory.h>
#include <sysmlv2/rest/entities/Project.h>
#include <sysmlv2/rest/serialization/SysMLv2Deserializer.h>

#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

#include "../src/Models/Libraries/CodeScanner.h"
#include "../src/Models/Parser/StructuraSystemsParser.h"
#include "../src/ViewModels/DocumentModel.h"

using namespace StructuraSystems::Client;
using nlohmann::json;

namespace {
    using Elements = std::vector<std::shared_ptr<KerML::Entities::Element>>;

    std::string newId() {
        return boost::uuids::to_string(boost::uuids::random_generator()());
    }

    std::shared_ptr<SysMLv2::REST::Project> project(const std::string &name = "Mermaid") {
        const json source = {{"@id", newId()}, {"@type", "Project"}, {"name", name}, {"description", ""},
                             {"defaultBranch", {{"@id", newId()}}}};
        return std::dynamic_pointer_cast<SysMLv2::REST::Project>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(source.dump()));
    }

    std::shared_ptr<KerML::Entities::Element> textual(const std::string &language, const std::string &body) {
        return std::make_shared<KerML::Entities::TextualRepresentation>(language, body);
    }

    QVariant role(const DocumentModel &document, int row, DocumentModel::Roles value) {
        return document.data(document.index(row), value);
    }

    /** Language and body of the TextualRepresentations that are no Markdown, as they are stored. */
    QStringList blocks(const Elements &elements) {
        QStringList result;
        for (const auto &element : elements) {
            const auto text = std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(element);
            if (text != nullptr && text->language() != "Markdown")
                result << QString::fromStdString(text->language() + "|" + text->body());
        }
        return result;
    }

    const auto Valid = QStringLiteral("sequenceDiagram\n  Alice->>Bob: Hi\n");
}

class MermaidTests : public QObject {
    Q_OBJECT

private slots:
    void normalization_data() {
        QTest::addColumn<QString>("language");
        QTest::addColumn<QString>("normalized");
        QTest::newRow("lower") << "mermaid" << "Mermaid";
        QTest::newRow("mixed") << " MerMaid " << "Mermaid";
        QTest::newRow("more words") << "mermaid {theme: dark}" << "Mermaid";
        QTest::newRow("tab") << "mermaid\ttitle" << "Mermaid";
        QTest::newRow("longer word") << "mermaidx" << "Markdown";
        QTest::newRow("second word") << "text mermaid" << "Markdown";
        QTest::newRow("sysml stays") << "SysML" << "SysMLv2";
    }

    void normalization() {
        QFETCH(QString, language);
        QFETCH(QString, normalized);
        QCOMPARE(DocumentModel::normalizeLanguage(language), normalized);
    }

    void storedAsLowerCase() {
        DocumentModel document(project(), nullptr, Elements{});
        document.insertElement(0, QStringLiteral("Mermaid"));
        QCOMPARE(std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(
                         orderedDocumentBlocks(document.documentStructure()).front())->language(), std::string("mermaid"));
        document.insertElement(1, QStringLiteral("Markdown"));
        document.setLanguage(1, QStringLiteral("Mermaid"));
        QCOMPARE(role(document, 1, DocumentModel::LanguageRole).toString(), QStringLiteral("Mermaid"));
        QCOMPARE(orderedDocumentBlocks(document.documentStructure()).at(1)->language(), std::string("mermaid"));
    }

    void neverParsedAsSysML() {
        DocumentModel document(project(), nullptr, Elements{textual("mermaid", Valid.toStdString())});
        QVERIFY(document.parseInputs().isEmpty());
        QVERIFY(CodeScanner::codeLanguage(QStringLiteral("mermaid")).isEmpty());
        QVERIFY(document.tableOfContents().isEmpty());
        QCOMPARE(document.outline()->count(), 0);
        QVERIFY(!document.modified());
    }

    void roundTripThroughTheMarkdownFile() {
        QTemporaryDir folder;
        const auto path = folder.filePath(QStringLiteral("diagrams.md"));
        {
            QFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write("# Title\n\n"
                       "```mermaid\nsequenceDiagram\n  Alice->>Bob: Grüße 😀\n\n  Bob-->>Alice: ok\n```\n\n"
                       "```mermaid {theme: x}\nflowchart LR\n  A-->B\n```\n\n"
                       "```mermaid\n```\n\n"
                       "````mermaid\nsequenceDiagram\n```\n  A->>B: x\n````\n");
        }
        StructuraSystemsParser parser;
        const auto original = blocks(parser.readFile(path));
        QCOMPARE(original.size(), qsizetype(4));
        QCOMPARE(original.at(1), QStringLiteral("mermaid {theme: x}|flowchart LR\n  A-->B\n"));

        for (int round = 0; round < 2; round++) {
            DocumentModel document(project("diagrams.md"), nullptr, parser.readFile(path));
            QCOMPARE(role(document, 1, DocumentModel::LanguageRole).toString(), QStringLiteral("Mermaid"));
            QCOMPARE(role(document, 2, DocumentModel::LanguageRole).toString(), QStringLiteral("Mermaid"));
            QVERIFY(document.save(folder.path()));
            QCOMPARE(blocks(parser.readFile(path)), original);
        }
    }

    void openingAnOnlineDocumentIsNoChange() {
        const auto source = json{{"@id", newId()}, {"@type", "TextualRepresentation"}, {"language", "mermaid"},
                                 {"body", "sequenceDiagram\nbroken"}};
        const auto element = [&source] {
            return std::dynamic_pointer_cast<KerML::Entities::Element>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(source.dump()));
        };
        DocumentModel first(project(), nullptr, Elements{element()});
        // The base is a copy of the document structure, as it is on the server after a commit.
        std::vector<std::string> jsons;
        for (const auto &entry : first.documentStructure())
            jsons.push_back(entry->serializeToJson());
        const auto base = SysMLv2::Entities::createElementsFromJson(jsons);
        DocumentModel reopened(project(), nullptr, SysMLv2::Entities::createElementsFromJson(jsons));
        QVERIFY(!reopened.modified());
        QVERIFY(!reopened.problems().isEmpty());
        QVERIFY(reopened.commitDelta(base).empty());
    }

    void problemsFollowTheCards() {
        DocumentModel document(project(), nullptr, Elements{textual("Markdown", "text"), textual("mermaid", Valid.toStdString())});
        QVERIFY(document.problems().isEmpty());
        QVERIFY(role(document, 0, DocumentModel::MermaidRole).toMap().isEmpty());

        QSignalSpy rows(&document, &DocumentModel::problemRowsChanged);
        document.setBody(1, QStringLiteral("sequenceDiagram\n  Alice->>Bob\n"));
        QCOMPARE(rows.count(), 1);
        QCOMPARE(document.problems().size(), qsizetype(1));
        auto problem = document.problems().first();
        QCOMPARE(problem.Severity, 3);
        QCOMPARE(problem.Row, 1);
        QCOMPARE(problem.Line, 2);
        QCOMPARE(problem.DocumentTitle, QStringLiteral("Mermaid"));
        QCOMPARE(role(document, 1, DocumentModel::ProblemCountRole).toInt(), 1);
        QCOMPARE(role(document, 1, DocumentModel::ProblemMarksRole).toList().size(), qsizetype(1));
        QCOMPARE(role(document, 1, DocumentModel::MermaidRole).toMap().value("errors").toBool(), true);

        // F5 replaces the problems of the parser, not these.
        document.applyParseResult(ParseResult{});
        QCOMPARE(document.problems().size(), qsizetype(1));
        QCOMPARE(role(document, 1, DocumentModel::ProblemMarksRole).toList().size(), qsizetype(1));
        document.clearParseResults();
        QCOMPARE(document.problems().size(), qsizetype(1));

        document.moveRow(1, 0);
        QCOMPARE(document.problems().first().Row, 0);
        document.insertElement(0, QStringLiteral("Markdown"));
        QCOMPARE(document.problems().first().Row, 1);
        document.removeElement(0);
        QCOMPARE(document.problems().first().Row, 0);

        document.setLanguage(0, QStringLiteral("Markdown"));
        QVERIFY(document.problems().isEmpty());
        QCOMPARE(role(document, 0, DocumentModel::ProblemCountRole).toInt(), 0);
        QVERIFY(role(document, 0, DocumentModel::ProblemMarksRole).toList().isEmpty());
        document.setLanguage(0, QStringLiteral("Mermaid"));
        QCOMPARE(document.problems().size(), qsizetype(1));
        document.removeElement(0);
        QVERIFY(document.problems().isEmpty());
    }

    void markPositions_data() {
        QTest::addColumn<QString>("body");
        QTest::addColumn<QString>("marked");
        // The deactivation of a participant that is not active: an error at that statement.
        const QString text = QStringLiteral("sequenceDiagram\n  A->>B: 😀\n  deactivate B\n");
        QTest::newRow("lf") << text << "deactivate";
        QTest::newRow("crlf") << QString(text).replace("\n", "\r\n") << "deactivate";
        QTest::newRow("cr") << QString(text).replace("\n", "\r") << "deactivate";
        QTest::newRow("byte order mark") << QChar(0xFEFF) + text << "deactivate";
        QTest::newRow("byte order mark, first line") << QChar(0xFEFF) + QStringLiteral("sequenceDiagram; deactivate B\n") << "deactivate";
        QTest::newRow("same line, after an emoji") << QStringLiteral("sequenceDiagram\n  A->>B: 😀; deactivate B\n") << "deactivate";
    }

    void markPositions() {
        QFETCH(QString, body);
        QFETCH(QString, marked);
        DocumentModel document(project(), nullptr, Elements{textual("mermaid", body.toStdString())});
        const auto marks = role(document, 0, DocumentModel::ProblemMarksRole).toList();
        QCOMPARE(marks.size(), qsizetype(1));
        const auto mark = marks.first().toMap();
        QString normalized = body;
        normalized.remove(QChar(0xFEFF)).replace("\r\n", "\n").replace('\r', '\n');
        // The column is the one of the statement or of the participant it names.
        const auto found = normalized.mid(mark.value("start").toInt(), mark.value("length").toInt());
        QVERIFY2(found == marked || found == QStringLiteral("B"),
                 qPrintable(QStringLiteral("'%1' at %2: %3").arg(found).arg(mark.value("start").toInt()).arg(mark.value("message").toString())));
        const auto lineStart = normalized.lastIndexOf('\n', mark.value("start").toInt()) + 1;
        QVERIFY(normalized.mid(lineStart).section('\n', 0, 0).contains(QStringLiteral("deactivate")));
    }

    void otherDiagramsAndEmptyBodies_data() {
        QTest::addColumn<QString>("body");
        QTest::addColumn<QString>("kind");
        QTest::newRow("empty") << "" << "empty";
        QTest::newRow("blank") << " \n\t\n" << "empty";
        QTest::newRow("swimlane") << "swimlane-beta\n  A-->B\n" << "other";
        QTest::newRow("sankey") << "%% c\nsankey-beta\n  a,b,1\n" << "other";
        for (const char *type : {"architecture-beta", "gantt", "pie", "journey", "gitGraph", "mindmap", "timeline",
                                 "quadrantChart", "requirementDiagram", "C4Context", "xychart-beta", "block-beta"})
            QTest::newRow(type) << QString::fromLatin1(type) + "\n  x\n" << "other";
    }

    void otherDiagramsAndEmptyBodies() {
        QFETCH(QString, body);
        QFETCH(QString, kind);
        DocumentModel document(project(), nullptr, Elements{textual("mermaid", body.toStdString())});
        QCOMPARE(role(document, 0, DocumentModel::MermaidRole).toMap().value("kind").toString(), kind);
        QVERIFY(document.problems().isEmpty());
        QVERIFY(role(document, 0, DocumentModel::ProblemMarksRole).toList().isEmpty());
    }

    void whatTheCardShows() {
        DocumentModel document(project(), nullptr, Elements{textual("mermaid",
                "sequenceDiagram\n  accTitle: Greeting\n  accDescr: Two people\n  A->>B: x\n")});
        auto info = role(document, 0, DocumentModel::MermaidRole).toMap();
        QCOMPARE(info.value("kind").toString(), QStringLiteral("sequence"));
        QCOMPARE(info.value("errors").toBool(), false);
        QCOMPARE(info.value("diagram").toBool(), true);
        QCOMPARE(info.value("title").toString(), QStringLiteral("Greeting"));
        QCOMPARE(info.value("description").toString(), QStringLiteral("Two people"));

        document.setBody(0, QStringLiteral("sequenceDiagram\n"));
        info = role(document, 0, DocumentModel::MermaidRole).toMap();
        QCOMPARE(info.value("diagram").toBool(), false);

        document.setBody(0, QStringLiteral("sequenceDiagramm\n  A->>B: x\n"));
        info = role(document, 0, DocumentModel::MermaidRole).toMap();
        QCOMPARE(info.value("errors").toBool(), true);
    }

    // A pipeline with a database, umlauts and `+` in a label: read and drawn without any problem.
    void flowchartWithDatabaseAndLabels() {
        const auto body = QStringLiteral(
                "flowchart LR\n"
                "    C[MQTT-Clients] --> B[Rust: Broker und Hub]\n"
                "    B -->|update_variable + Ankunftszeit| M[C++: Modell]\n"
                "    M -->|Änderungssatz| Q[C++: Warteschlange]\n"
                "    Q --> W[C++: Schreiber-Thread]\n"
                "    W --> DB[(PostgreSQL)]\n"
                "    DB --> R[Rust: REST-API, nur lesend]\n");
        DocumentModel document(project(), nullptr, Elements{textual("mermaid", body.toStdString())});
        const auto info = role(document, 0, DocumentModel::MermaidRole).toMap();
        QCOMPARE(info.value("kind").toString(), QStringLiteral("flowchart"));
        QCOMPARE(info.value("errors").toBool(), false);
        QCOMPARE(info.value("diagram").toBool(), true);
        QVERIFY(document.problems().isEmpty());
        QVERIFY(role(document, 0, DocumentModel::ProblemMarksRole).toList().isEmpty());
    }

    void classAndStateDiagrams_data() {
        QTest::addColumn<QString>("body");
        QTest::addColumn<QString>("kind");
        QTest::addColumn<QString>("broken");
        QTest::newRow("class") << "classDiagram\n  accTitle: Zoo\n  Animal <|-- Duck\n" << "class"
                               << "classDiagram\n  Animal <|-- Duck\n  class Fish {\n";
        QTest::newRow("class v2") << "classDiagram-v2\n  accTitle: Zoo\n  class Duck\n" << "class"
                                  << "classDiagram-v2\n  class Duck\n  <|--\n";
        QTest::newRow("state") << "stateDiagram\n  accTitle: Zoo\n  [*] --> Idle\n" << "state"
                               << "stateDiagram\n  [*] --> Idle\n  state Busy {\n";
        QTest::newRow("state v2") << "stateDiagram-v2\n  accTitle: Zoo\n  Idle --> Busy\n" << "state"
                                  << "stateDiagram-v2\n  Idle --> Busy\n  -->\n";
        QTest::newRow("flowchart") << "flowchart LR\n  accTitle: Zoo\n  A-->B\n" << "flowchart"
                                   << "flowchart LR\n  A-->B\n  C[open\n";
        QTest::newRow("graph") << "graph TD;\n  accTitle: Zoo\n  A-->B;\n" << "flowchart"
                               << "graph TD;\n  A-->B;\n  -->\n";
        QTest::newRow("er") << "erDiagram\n  accTitle: Zoo\n  ANIMAL ||--o{ FOOD : eats\n" << "er"
                            << "erDiagram\n  ANIMAL ||--o{ FOOD : eats\n  ANIMAL ||--o{ PEN\n";
    }

    void classAndStateDiagrams() {
        QFETCH(QString, body);
        QFETCH(QString, kind);
        QFETCH(QString, broken);
        DocumentModel document(project(), nullptr, Elements{textual("mermaid", body.toStdString())});
        auto info = role(document, 0, DocumentModel::MermaidRole).toMap();
        QCOMPARE(info.value("kind").toString(), kind);
        QCOMPARE(info.value("errors").toBool(), false);
        QCOMPARE(info.value("diagram").toBool(), true);
        QCOMPARE(info.value("title").toString(), QStringLiteral("Zoo"));
        QVERIFY(document.problems().isEmpty());

        // Errors are listed and marked without a parser run, what can be read is still drawn.
        document.setBody(0, broken);
        info = role(document, 0, DocumentModel::MermaidRole).toMap();
        QCOMPARE(info.value("kind").toString(), kind);
        QCOMPARE(info.value("errors").toBool(), true);
        QCOMPARE(info.value("diagram").toBool(), true);
        QVERIFY(!document.problems().isEmpty());
        QCOMPARE(document.problems().first().Row, 0);
        QCOMPARE(document.problems().first().Severity, 3);
        QVERIFY(document.problems().first().Line >= 3);
        QVERIFY(role(document, 0, DocumentModel::ProblemCountRole).toInt() > 0);
        QVERIFY(!role(document, 0, DocumentModel::ProblemMarksRole).toList().isEmpty());

        document.setBody(0, body);
        QVERIFY(document.problems().isEmpty());
    }
};

QTEST_GUILESS_MAIN(MermaidTests)
#include "tst_Mermaid.moc"
