//
// The search in a document: the text hits and the element hits (plain functions), and DocumentSearchModel, which keeps the hits up to date
// while the DocumentModel changes.
//

#include <memory>
#include <string>
#include <vector>

#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <kerml/root/elements/Element.h>
#include <nlohmann/json.hpp>
#include <sysmlv2/rest/entities/Project.h>
#include <sysmlv2/rest/serialization/SysMLv2Deserializer.h>

#include <QSignalSpy>
#include <QtTest>

#include "../src/Models/Libraries/DocumentWorkspace.h"
#include "../src/ViewModels/DocumentModel.h"
#include "../src/ViewModels/DocumentSearch.h"
#include "../src/ViewModels/DocumentSearchModel.h"

using namespace StructuraSystems::Client;
using nlohmann::json;

namespace {
    std::string newId() {
        return boost::uuids::to_string(boost::uuids::random_generator()());
    }

    std::shared_ptr<KerML::Entities::Element> elementOf(const json &source) {
        return std::dynamic_pointer_cast<KerML::Entities::Element>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(source.dump()));
    }

    /** A document with one row per body; @p language is the language of all rows ("sysml" or "markdown"). */
    DocumentModel *newDocument(const QStringList &bodies, const std::string &language = "markdown") {
        const json projectSource = {{"@id", newId()}, {"@type", "Project"}, {"name", "New"}, {"description", ""}, {"defaultBranch", {{"@id", newId()}}}};
        const auto project = std::dynamic_pointer_cast<SysMLv2::REST::Project>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(projectSource.dump()));
        std::vector<std::shared_ptr<KerML::Entities::Element>> elements;
        for (const auto &body : bodies)
            elements.push_back(elementOf({{"@id", newId()}, {"@type", "TextualRepresentation"}, {"language", language}, {"body", body.toStdString()}}));
        return new DocumentModel(project, nullptr, elements);
    }

    /** A workspace whose standard library is one small package, so that parsing stays fast. */
    std::shared_ptr<DocumentWorkspace> smallWorkspace() {
        auto library = std::make_shared<std::vector<StandardSource>>();
        library->push_back({"Lib.sysml", "library package Lib { part def Base; attribute def Num; }", false});
        return std::make_shared<DocumentWorkspace>(nullptr, QString(), library);
    }

    QList<int> starts(const QList<SearchHit> &hits) {
        QList<int> result;
        for (const auto &hit : hits)
            result.append(hit.Start);
        return result;
    }

    QList<int> nodes(const QList<SearchHit> &hits) {
        QList<int> result;
        for (const auto &hit : hits)
            result.append(hit.NodeIndex);
        return result;
    }

    /** The rows of the hits of the model, in the order of the model. */
    QList<int> rowsOf(const DocumentSearchModel &model) {
        QList<int> rows;
        for (int i = 0; i < model.count(); ++i)
            rows.append(model.data(model.index(i), DocumentSearchModel::RowRole).toInt());
        return rows;
    }
}

class DocumentSearchTests : public QObject {
    Q_OBJECT

private slots:
    // ---------------------------------------------------------------- text hits
    void emptyQueryHasNoHits() {
        QVERIFY(searchText(0, QStringLiteral("some text"), QString(), {}).isEmpty());
        QVERIFY(searchText(0, QString(), QStringLiteral("x"), {}).isEmpty());
        QVERIFY(searchElements(0, {{"Part", "x", -1}}, QString(), {}).isEmpty());
    }

    void hitHasPositionAndRow() {
        const auto hits = searchText(7, QStringLiteral("find the needle here"), QStringLiteral("needle"), {});
        QCOMPARE(hits.size(), 1);
        QCOMPARE(hits.at(0).Row, 7);
        QCOMPARE(hits.at(0).HitKind, SearchHit::Text);
        QCOMPARE(hits.at(0).Start, 9);
        QCOMPARE(hits.at(0).Length, 6);
        QCOMPARE(hits.at(0).Line, 1);
    }

    void caseIsIgnoredByDefault() {
        const QString body = QStringLiteral("Part part PART");
        QCOMPARE(starts(searchText(0, body, QStringLiteral("part"), {})), (QList<int>{0, 5, 10}));
        QCOMPARE(starts(searchText(0, body, QStringLiteral("part"), {true, false})), (QList<int>{5}));
        QCOMPARE(starts(searchText(0, body, QStringLiteral("PART"), {true, false})), (QList<int>{10}));
    }

    void wholeWordsAreDelimitedByNonWordCharacters() {
        const QString body = QStringLiteral("cat concat cat_x cat. (cat) 1cat cat");
        SearchOptions words;
        words.WholeWords = true;
        // "cat" at the start, in "cat.", in "(cat)" and at the end; not in "concat", "cat_x" (underscore) and "1cat" (digit).
        QCOMPARE(starts(searchText(0, body, QStringLiteral("cat"), words)), (QList<int>{0, 17, 23, 33}));
        QCOMPARE(searchText(0, body, QStringLiteral("cat"), {}).size(), 7);
    }

    void wholeWordsAtTheEdgesOfTheBody() {
        SearchOptions words;
        words.WholeWords = true;
        QCOMPARE(searchText(0, QStringLiteral("cat"), QStringLiteral("cat"), words).size(), 1);
        QCOMPARE(searchText(0, QStringLiteral("cats"), QStringLiteral("cat"), words).size(), 0);
        QCOMPARE(searchText(0, QStringLiteral("a cat\ncat"), QStringLiteral("cat"), words).size(), 2);
    }

    void severalHitsPerRowDoNotOverlap() {
        QCOMPARE(starts(searchText(0, QStringLiteral("aaaa"), QStringLiteral("aa"), {})), (QList<int>{0, 2}));
        QCOMPARE(starts(searchText(0, QStringLiteral("aaaaa"), QStringLiteral("aa"), {})), (QList<int>{0, 2}));
        QCOMPARE(starts(searchText(0, QStringLiteral("abab ab"), QStringLiteral("ab"), {})), (QList<int>{0, 2, 5}));
    }

    void multiLineHitsHaveLineAndPreview() {
        const QString body = QStringLiteral("first line\n  second hit here  \r\nthird hit\n\nlast");
        const auto hits = searchText(0, body, QStringLiteral("hit"), {});
        QCOMPARE(hits.size(), 2);
        QCOMPARE(hits.at(0).Line, 2);
        // The preview is made on demand, not for every hit of the search.
        QVERIFY(hits.at(0).Preview.isEmpty());
        QCOMPARE(textPreview(body, hits.at(0).Start, hits.at(0).Length), QStringLiteral("second hit here"));
        QCOMPARE(hits.at(1).Line, 3);
        QCOMPARE(textPreview(body, hits.at(1).Start, hits.at(1).Length), QStringLiteral("third hit"));
        QCOMPARE(hits.at(1).Start, int(body.indexOf(QStringLiteral("third hit"))) + 6);

        const auto last = searchText(0, body, QStringLiteral("last"), {});
        QCOMPARE(last.size(), 1);
        QCOMPARE(last.at(0).Line, 5);
        QCOMPARE(textPreview(body, last.at(0).Start, last.at(0).Length), QStringLiteral("last"));
    }

    void longLinesAreShortenedAroundTheHit() {
        const QString line = QString(200, QLatin1Char('x')) + QStringLiteral("NEEDLE") + QString(200, QLatin1Char('y'));
        const auto hits = searchText(0, line, QStringLiteral("needle"), {});
        QCOMPARE(hits.size(), 1);
        const QString preview = textPreview(line, hits.at(0).Start, hits.at(0).Length);
        QVERIFY(preview.contains(QStringLiteral("NEEDLE")));
        QVERIFY(preview.startsWith(QChar(0x2026)));
        QVERIFY(preview.endsWith(QChar(0x2026)));
        QVERIFY(preview.size() <= 125);

        // A hit at the start of a long line is only cut at the end.
        const QString longLine = QStringLiteral("needle ") + QString(300, QLatin1Char('z'));
        const auto first = searchText(0, longLine, QStringLiteral("needle"), {});
        const QString firstPreview = textPreview(longLine, first.at(0).Start, first.at(0).Length);
        QVERIFY(firstPreview.startsWith(QStringLiteral("needle")));
        QVERIFY(firstPreview.endsWith(QChar(0x2026)));
    }

    void unicodeText() {
        const QString body = QStringLiteral("Äpfel äpfel ÄPFEL über");
        QCOMPARE(starts(searchText(0, body, QStringLiteral("äpfel"), {})), (QList<int>{0, 6, 12}));
        QCOMPARE(starts(searchText(0, body, QStringLiteral("äpfel"), {true, false})), (QList<int>{6}));

        SearchOptions words;
        words.WholeWords = true;
        // The umlaut is a letter: "bergang" is not a whole word in "Übergang".
        QCOMPARE(searchText(0, QStringLiteral("Übergang"), QStringLiteral("bergang"), words).size(), 0);
        QCOMPARE(searchText(0, QStringLiteral("Übergang"), QStringLiteral("bergang"), {}).size(), 1);
        QCOMPARE(searchText(0, QStringLiteral("Straße, Straßenbahn"), QStringLiteral("Straße"), words).size(), 1);
        // A character outside the basic multilingual plane (surrogate pair) is part of the text.
        const QString emoji = QStringLiteral("a \U0001F600 b \U0001F600");
        QCOMPARE(starts(searchText(0, emoji, QStringLiteral("\U0001F600"), {})), (QList<int>{2, 7}));
    }

    void wholeWordsDecodeSurrogatePairsAndMarks() {
        SearchOptions words;
        words.WholeWords = true;
        // U+1D400 (mathematical bold capital A) is a letter outside the basic multilingual plane: a word character.
        QCOMPARE(searchText(0, QStringLiteral("\U0001D400cat"), QStringLiteral("cat"), words).size(), 0);
        QCOMPARE(searchText(0, QStringLiteral("cat\U0001D400"), QStringLiteral("cat"), words).size(), 0);
        QCOMPARE(searchText(0, QStringLiteral("\U0001D400cat"), QStringLiteral("cat"), {}).size(), 1);
        // An emoji is no word character.
        QCOMPARE(searchText(0, QStringLiteral("\U0001F600cat\U0001F600"), QStringLiteral("cat"), words).size(), 1);
        // A combining accent belongs to its letter: "cafe" is not a whole word in the decomposed "cafe + accent".
        const QString decomposed = QStringLiteral("cafe\u0301 au lait");
        QCOMPARE(searchText(0, decomposed, QStringLiteral("cafe"), words).size(), 0);
        QCOMPARE(searchText(0, decomposed, QStringLiteral("cafe"), {}).size(), 1);
        QCOMPARE(searchText(0, QStringLiteral("cafe au lait"), QStringLiteral("cafe"), words).size(), 1);
        // The composed letter is one other letter.
        QCOMPARE(searchText(0, QStringLiteral("caf\u00e9 au lait"), QStringLiteral("cafe"), {}).size(), 0);
        // A mark in front of the hit belongs to the word in front of it.
        QCOMPARE(searchText(0, QStringLiteral("e\u0301cat"), QStringLiteral("cat"), words).size(), 0);
    }

    void normalizedBodyHasSingleLineBreaks() {
        QCOMPARE(normalizedBody(QStringLiteral("a\r\nb\rc\nd")), QStringLiteral("a\nb\nc\nd"));
        const QString plain = QStringLiteral("no line break\nat all");
        QCOMPARE(normalizedBody(plain), plain);
        // The hits of a CRLF body are positions in the text of an editor, where every break is one character.
        const QString body = QStringLiteral("one\r\ntwo hit\r\nthree hit");
        const auto hits = searchText(0, normalizedBody(body), QStringLiteral("hit"), {});
        QCOMPARE(starts(hits), (QList<int>{8, 18}));
        QCOMPARE(hits.at(0).Line, 2);
        QCOMPARE(hits.at(1).Line, 3);
    }

    // ---------------------------------------------------------------- element hits
    void elementHitsInNameAndType() {
        const QList<ElementTreeNode> tree = {
            {"Package", "Vehicles", -1},
            {"PartDefinition", "Car", 0},
            {"PartUsage", "engine", 1},
            {"AttributeUsage", "", 2},
        };
        // Name
        auto hits = searchElements(3, tree, QStringLiteral("vehic"), {});
        QCOMPARE(nodes(hits), (QList<int>{0}));
        QCOMPARE(hits.at(0).Row, 3);
        QCOMPARE(hits.at(0).HitKind, SearchHit::Element);
        QCOMPARE(hits.at(0).ElementName, QStringLiteral("Vehicles"));
        QCOMPARE(hits.at(0).ElementType, QStringLiteral("Package"));
        QCOMPARE(hits.at(0).Preview, QStringLiteral("Package Vehicles"));
        // Type: one hit for a node whose type matches, also without a name.
        hits = searchElements(0, tree, QStringLiteral("usage"), {});
        QCOMPARE(nodes(hits), (QList<int>{2, 3}));
        QCOMPARE(hits.at(1).Preview, QStringLiteral("AttributeUsage"));
        QVERIFY(hits.at(1).ElementName.isEmpty());
        // Name and type match: still one hit for the node.
        hits = searchElements(0, tree, QStringLiteral("part"), {});
        QCOMPARE(nodes(hits), (QList<int>{1, 2}));
        QCOMPARE(searchElements(0, tree, QStringLiteral("engine"), {}).size(), 1);
        QCOMPARE(searchElements(0, {{"PartUsage", "partner", -1}}, QStringLiteral("part"), {}).size(), 1);
    }

    void elementHitsRespectTheOptions() {
        const QList<ElementTreeNode> tree = {{"PartUsage", "Wheel", -1}, {"PartUsage", "wheelbase", 0}};
        QCOMPARE(nodes(searchElements(0, tree, QStringLiteral("wheel"), {})), (QList<int>{0, 1}));
        QCOMPARE(nodes(searchElements(0, tree, QStringLiteral("wheel"), {true, false})), (QList<int>{1}));
        SearchOptions words;
        words.WholeWords = true;
        QCOMPARE(nodes(searchElements(0, tree, QStringLiteral("wheel"), words)), (QList<int>{0}));
    }

    void nodesWithoutNameAreFoundByType() {
        const QList<ElementTreeNode> tree = {{"Namespace", "", -1}, {"Package", "P", 0}};
        QCOMPARE(nodes(searchElements(0, tree, QStringLiteral("space"), {})), (QList<int>{0}));
        QVERIFY(searchElements(0, tree, QStringLiteral("zzz"), {}).isEmpty());
    }

    // ---------------------------------------------------------------- model
    void modelFindsHitsInAllRowsInOrder() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("foo bar foo"), QStringLiteral("nothing"), QStringLiteral("a foo")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        QCOMPARE(model.count(), 0);
        QCOMPARE(model.currentIndex(), -1);
        QCOMPARE(model.currentRow(), -1);

        QSignalSpy counts(&model, &DocumentSearchModel::countChanged);
        QSignalSpy queryApplied(&model, &DocumentSearchModel::queryApplied);
        QSignalSpy navigated(&model, &DocumentSearchModel::navigated);
        model.setQuery(QStringLiteral("foo"));
        QCOMPARE(model.count(), 3);
        QCOMPARE(counts.count(), 1);
        // A new query is no step of the user: the editor shows its hit when the typing stopped.
        QCOMPARE(queryApplied.count(), 1);
        QCOMPARE(navigated.count(), 0);
        QCOMPARE(rowsOf(model), (QList<int>{0, 0, 2}));
        QCOMPARE(model.data(model.index(1), DocumentSearchModel::StartRole).toInt(), 8);
        QCOMPARE(model.data(model.index(2), DocumentSearchModel::LineRole).toInt(), 1);
        QCOMPARE(model.data(model.index(2), DocumentSearchModel::PreviewRole).toString(), QStringLiteral("a foo"));
        QCOMPARE(model.data(model.index(0), DocumentSearchModel::KindRole).toInt(), int(DocumentSearchModel::Text));
        // A fresh query selects the first hit.
        QCOMPARE(model.currentIndex(), 0);
        QCOMPARE(model.currentRow(), 0);
        QCOMPARE(model.currentKind(), int(DocumentSearchModel::Text));
        QCOMPARE(model.currentStart(), 0);
        QCOMPARE(model.currentLength(), 3);

        // The hits of a row for the highlights.
        const auto row0 = model.hitsForRow(0);
        QCOMPARE(row0.size(), 2);
        QCOMPARE(row0.at(1).toMap().value("start").toInt(), 8);
        QCOMPARE(row0.at(1).toMap().value("length").toInt(), 3);
        QVERIFY(model.hitsForRow(1).isEmpty());
        QCOMPARE(model.hitsForRow(2).size(), 1);
        QVERIFY(model.hitsForRow(99).isEmpty());

        model.setQuery(QString());
        QCOMPARE(model.count(), 0);
        QCOMPARE(model.currentIndex(), -1);
    }

    void optionsChangeTheHits() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("Foo foo food")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("foo"));
        QCOMPARE(model.count(), 3);
        model.setCaseSensitive(true);
        QCOMPARE(model.count(), 2);
        model.setWholeWords(true);
        QCOMPARE(model.count(), 1);
        model.setCaseSensitive(false);
        QCOMPARE(model.count(), 2);
    }

    void nextAndPreviousWrapAround() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("x"), QStringLiteral("x"), QStringLiteral("x")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("x"));
        QCOMPARE(model.count(), 3);
        QCOMPARE(model.currentIndex(), 0);

        QSignalSpy navigated(&model, &DocumentSearchModel::navigated);
        QSignalSpy current(&model, &DocumentSearchModel::currentChanged);
        model.next();
        QCOMPARE(model.currentIndex(), 1);
        QCOMPARE(model.currentRow(), 1);
        model.next();
        QCOMPARE(model.currentIndex(), 2);
        model.next();
        QCOMPARE(model.currentIndex(), 0);
        model.previous();
        QCOMPARE(model.currentIndex(), 2);
        model.previous();
        QCOMPARE(model.currentIndex(), 1);
        QCOMPARE(navigated.count(), 5);
        QCOMPARE(current.count(), 5);
    }

    void nextWithoutHitsDoesNothing() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("abc")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("zzz"));
        QSignalSpy navigated(&model, &DocumentSearchModel::navigated);
        model.next();
        model.previous();
        QCOMPARE(model.currentIndex(), -1);
        QCOMPARE(navigated.count(), 0);
    }

    void singleHitIsSteppedOntoAgain() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("only one")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("one"));
        QSignalSpy navigated(&model, &DocumentSearchModel::navigated);
        model.next();
        QCOMPARE(model.currentIndex(), 0);
        QCOMPARE(navigated.count(), 1);
    }

    void searchesAgainAfterSetBody() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("alpha"), QStringLiteral("beta")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("alpha"));
        QCOMPARE(model.count(), 1);

        QSignalSpy results(&model, &DocumentSearchModel::resultsChanged);
        QSignalSpy navigated(&model, &DocumentSearchModel::navigated);
        const int revision = model.revision();
        document->setBody(1, QStringLiteral("more alpha and alpha"));
        // Debounced: not yet.
        QCOMPARE(model.count(), 1);
        QTRY_COMPARE(model.count(), 3);
        QVERIFY(model.revision() > revision);
        QVERIFY(results.count() >= 1);
        QCOMPARE(rowsOf(model), (QList<int>{0, 1, 1}));
        // Updating after an edit is not a navigation.
        QCOMPARE(navigated.count(), 0);

        document->setBody(0, QStringLiteral("gone"));
        QTRY_COMPARE(model.count(), 2);
        QCOMPARE(rowsOf(model), (QList<int>{1, 1}));
    }

    void crlfBodyHitsArePositionsInTheTextDocument() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("one\r\ntwo needle\r\nthree needle")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("needle"));
        QCOMPARE(model.count(), 2);
        QCOMPARE(model.data(model.index(0), DocumentSearchModel::StartRole).toInt(), 8);
        QCOMPARE(model.data(model.index(1), DocumentSearchModel::StartRole).toInt(), 21);
        QCOMPARE(model.data(model.index(0), DocumentSearchModel::LineRole).toInt(), 2);
        QCOMPARE(model.data(model.index(1), DocumentSearchModel::LineRole).toInt(), 3);
        QCOMPARE(model.data(model.index(1), DocumentSearchModel::PreviewRole).toString(), QStringLiteral("three needle"));
        QCOMPARE(model.hitsForRow(0).at(1).toMap().value("start").toInt(), 21);
        // The stored body keeps its line breaks.
        QVERIFY(document->data(document->index(0), DocumentModel::BodyRole).toString().contains(QStringLiteral("\r\n")));
        // The text of a text document holds the same text at these positions.
        const QString text = normalizedBody(document->data(document->index(0), DocumentModel::BodyRole).toString());
        QCOMPARE(text.mid(21, 6), QStringLiteral("needle"));
    }

    void documentSwitchDoesNotNavigate() {
        std::unique_ptr<DocumentModel> first(newDocument({QStringLiteral("foo"), QStringLiteral("foo"), QStringLiteral("foo")}));
        std::unique_ptr<DocumentModel> second(newDocument({QStringLiteral("a"), QStringLiteral("b foo")}));
        DocumentSearchModel model;
        model.setDocument(first.get());
        model.setQuery(QStringLiteral("foo"));
        model.next();
        model.next();
        QCOMPARE(model.currentRow(), 2);

        QSignalSpy navigated(&model, &DocumentSearchModel::navigated);
        QSignalSpy queryApplied(&model, &DocumentSearchModel::queryApplied);
        model.setDocument(second.get());
        QCOMPARE(model.count(), 1);
        QCOMPARE(model.currentIndex(), 0);
        QCOMPARE(model.currentRow(), 1);
        model.setDocument(nullptr);
        QCOMPARE(navigated.count(), 0);
        QCOMPARE(queryApplied.count(), 0);
    }

    void newQueryStaysAtTheCurrentHit() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("ab"), QStringLiteral("abc"), QStringLiteral("abc"), QStringLiteral("abd")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("a"));
        QCOMPARE(model.count(), 4);
        model.next();
        model.next();
        QCOMPARE(model.currentRow(), 2);

        // Typing on: the current hit does not jump back to the first one.
        QSignalSpy queryApplied(&model, &DocumentSearchModel::queryApplied);
        model.setQuery(QStringLiteral("ab"));
        QCOMPARE(model.count(), 4);
        QCOMPARE(model.currentRow(), 2);
        model.setQuery(QStringLiteral("abc"));
        QCOMPARE(rowsOf(model), (QList<int>{1, 2}));
        QCOMPARE(model.currentRow(), 2);
        // The old hit is gone: the first hit behind it.
        model.setQuery(QStringLiteral("abd"));
        QCOMPARE(model.currentRow(), 3);
        // Nothing behind it: back to the first one.
        model.setQuery(QStringLiteral("abc"));
        QCOMPARE(model.currentRow(), 1);
        QCOMPARE(queryApplied.count(), 4);
    }

    void newQueryWithoutCurrentHitStartsAtTheAnchorRow() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("x"), QStringLiteral("x"), QStringLiteral("x"), QStringLiteral("x")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setAnchorRow(2);
        model.setQuery(QStringLiteral("x"));
        QCOMPARE(model.currentRow(), 2);
        QCOMPARE(model.currentIndex(), 2);

        // Nothing at or behind the anchor: the first hit.
        model.setQuery(QString());
        model.setAnchorRow(10);
        model.setQuery(QStringLiteral("x"));
        QCOMPARE(model.currentRow(), 0);

        // Also without a current hit after the bar was closed and opened again.
        model.setQuery(QString());
        model.setAnchorRow(1);
        model.setQuery(QStringLiteral("x"));
        QCOMPARE(model.currentRow(), 1);
    }

    void nextAfterAPendingChangeDoesNotSkipAHit() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("foo"), QStringLiteral("foo"), QStringLiteral("foo")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("foo"));
        model.next();
        QCOMPARE(model.currentRow(), 1);

        // The current hit vanishes; the search is still pending when the user steps on.
        document->setBody(1, QStringLiteral("bar"));
        QCOMPARE(model.count(), 3);
        model.next();
        // The hit that followed the old one is where the user lands, not the one behind it.
        QCOMPARE(model.count(), 2);
        QCOMPARE(model.currentRow(), 2);

    }

    void previousAfterAPendingChangeGoesBeforeTheOldPosition() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("foo"), QStringLiteral("foo"), QStringLiteral("foo")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("foo"));
        model.next();
        QCOMPARE(model.currentRow(), 1);
        document->setBody(1, QStringLiteral("bar"));
        model.previous();
        QCOMPARE(model.currentRow(), 0);
    }

    void searchesAgainWhenRowsChange() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("key")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("key"));
        QCOMPARE(model.count(), 1);

        document->insertElement(0, QStringLiteral("Markdown"));
        document->setBody(0, QStringLiteral("key"));
        QTRY_COMPARE(model.count(), 2);
        QCOMPARE(rowsOf(model), (QList<int>{0, 1}));

        document->moveRow(0, 1);
        document->setBody(0, QStringLiteral("other"));
        QTRY_COMPARE(model.count(), 1);
        QCOMPARE(rowsOf(model), (QList<int>{1}));

        document->removeElement(1);
        QTRY_COMPARE(model.count(), 0);
    }

    void currentHitStaysAfterEditInOtherRow() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("foo"), QStringLiteral("foo"), QStringLiteral("foo")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("foo"));
        model.next();
        model.next();
        QCOMPARE(model.currentIndex(), 2);
        QCOMPARE(model.currentRow(), 2);

        // The hit in front of the current one disappears: the index moves, the current hit stays the same.
        document->setBody(0, QStringLiteral("bar"));
        QTRY_COMPARE(model.count(), 2);
        QCOMPARE(model.currentIndex(), 1);
        QCOMPARE(model.currentRow(), 2);

        // A hit appears behind the current one: nothing changes for the current hit.
        document->setBody(1, QStringLiteral("foo foo"));
        QTRY_COMPARE(model.count(), 3);
        QCOMPARE(model.currentRow(), 2);
        QCOMPARE(model.currentIndex(), 2);
    }

    void currentHitMovesOnWhenItIsRemoved() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("foo"), QStringLiteral("foo"), QStringLiteral("foo")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("foo"));
        model.next();
        QCOMPARE(model.currentRow(), 1);

        // The first hit at or after the old one is the new current one.
        document->setBody(1, QStringLiteral("bar"));
        QTRY_COMPARE(model.count(), 2);
        QCOMPARE(model.currentRow(), 2);

        // Nothing at or after it: wrap to the first one.
        document->setBody(2, QStringLiteral("bar"));
        QTRY_COMPARE(model.count(), 1);
        QCOMPARE(model.currentRow(), 0);
        QCOMPARE(model.currentIndex(), 0);
    }

    void documentSetToNullClearsTheHits() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("foo")}));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("foo"));
        QCOMPARE(model.count(), 1);

        QSignalSpy changed(&model, &DocumentSearchModel::documentChanged);
        model.setDocument(nullptr);
        QCOMPARE(changed.count(), 1);
        QVERIFY(model.document() == nullptr);
        QCOMPARE(model.count(), 0);
        QCOMPARE(model.currentIndex(), -1);
        // Changes of the old document are not followed any more.
        document->setBody(0, QStringLiteral("foo foo"));
        QTest::qWait(300);
        QCOMPARE(model.count(), 0);
        // The query is kept: the next document is searched with it.
        std::unique_ptr<DocumentModel> other(newDocument({QStringLiteral("foo and foo")}));
        model.setDocument(other.get());
        QCOMPARE(model.count(), 2);
    }

    void deletedDocumentClearsTheHits() {
        auto *document = newDocument({QStringLiteral("foo"), QStringLiteral("foo")});
        DocumentSearchModel model;
        model.setDocument(document);
        model.setQuery(QStringLiteral("foo"));
        QCOMPARE(model.count(), 2);

        // A pending search must not touch the deleted document.
        document->setBody(0, QStringLiteral("foo foo"));
        delete document;
        QVERIFY(model.document() == nullptr);
        QCOMPARE(model.count(), 0);
        QCOMPARE(model.currentIndex(), -1);
        QTest::qWait(300);
        QCOMPARE(model.count(), 0);
        model.next();
        QVERIFY(model.hitsForRow(0).isEmpty());
    }

    void deleteLaterOfTheDocumentIsHandled() {
        auto *document = newDocument({QStringLiteral("foo")});
        DocumentSearchModel model;
        model.setDocument(document);
        model.setQuery(QStringLiteral("foo"));
        document->deleteLater();
        QTRY_VERIFY(model.document() == nullptr);
        QCOMPARE(model.count(), 0);
    }

    void elementHitsComeAfterTheTextHitsOfTheRow() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("package P { part def Vehicle; part car : Vehicle; }"), QStringLiteral("package Q { part def Truck; } // vehicle in a comment")}, "sysml"));
        document->adoptWorkspace(smallWorkspace());
        const auto problems = document->parse();
        QVERIFY2(problems.isEmpty(), "the test document must parse without problems");

        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("vehicle"));
        // Row 0: two text hits and the element "Vehicle" (part def); row 1: the text hit in the comment (no element).
        QCOMPARE(model.count() >= 3, true);
        QList<int> kinds;
        for (int i = 0; i < model.count(); ++i)
            kinds.append(model.data(model.index(i), DocumentSearchModel::KindRole).toInt());
        const int firstElement = int(kinds.indexOf(int(DocumentSearchModel::Element)));
        QVERIFY(firstElement >= 0);
        // All text hits of the row in front of its element hits, ordered by row.
        QCOMPARE(kinds.mid(0, 2), (QList<int>{int(DocumentSearchModel::Text), int(DocumentSearchModel::Text)}));
        QCOMPARE(model.data(model.index(firstElement), DocumentSearchModel::RowRole).toInt(), 0);
        QCOMPARE(model.data(model.index(firstElement), DocumentSearchModel::ElementNameRole).toString(), QStringLiteral("Vehicle"));
        QVERIFY(model.data(model.index(firstElement), DocumentSearchModel::NodeIndexRole).toInt() >= 0);
        const QList<int> rows = rowsOf(model);
        QVERIFY(std::is_sorted(rows.begin(), rows.end()));
        QCOMPARE(rows.last(), 1);

        // The current hit is the element: its data is available to the card.
        while (model.currentKind() != int(DocumentSearchModel::Element))
            model.next();
        QCOMPARE(model.currentRow(), 0);
        QCOMPARE(model.currentStart(), -1);
        QVERIFY(model.currentNodeIndex() >= 0);

        // The elements can be switched off.
        const int withElements = model.count();
        model.setIncludeElements(false);
        QVERIFY(model.count() < withElements);
        for (int i = 0; i < model.count(); ++i)
            QCOMPARE(model.data(model.index(i), DocumentSearchModel::KindRole).toInt(), int(DocumentSearchModel::Text));
    }

    void elementHitsFollowTheParserRun() {
        std::unique_ptr<DocumentModel> document(newDocument({QStringLiteral("package P { part def Vehicle; }")}, "sysml"));
        DocumentSearchModel model;
        model.setDocument(document.get());
        model.setQuery(QStringLiteral("PartDefinition"));
        // Not parsed yet: there is no element tree, and "PartDefinition" is not in the text.
        QCOMPARE(model.count(), 0);

        document->adoptWorkspace(smallWorkspace());
        document->parse();
        QTRY_VERIFY(model.count() > 0);
        QCOMPARE(model.data(model.index(0), DocumentSearchModel::KindRole).toInt(), int(DocumentSearchModel::Element));
    }
};

QTEST_MAIN(DocumentSearchTests)
#include "tst_DocumentSearch.moc"
