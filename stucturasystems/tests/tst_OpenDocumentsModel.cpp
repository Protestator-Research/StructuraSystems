//
// OpenDocumentsModel: the last-used counter of the entries (the tab bar keeps the most recently used tabs visible), touch() and the
// consistency of the values after an entry is removed. The order of the entries never changes.
//

#include <memory>
#include <vector>

#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <kerml/root/elements/Element.h>
#include <nlohmann/json.hpp>
#include <sysmlv2/rest/entities/Project.h>
#include <sysmlv2/rest/serialization/SysMLv2Deserializer.h>

#include <QSignalSpy>
#include <QtTest>

#include "../src/ViewModels/DocumentModel.h"
#include "../src/ViewModels/OpenDocumentsModel.h"

using namespace StructuraSystems::Client;
using nlohmann::json;

namespace {
    std::string newId() {
        return boost::uuids::to_string(boost::uuids::random_generator()());
    }

    /** An empty online document (no server needed). */
    DocumentModel *newDocument() {
        const json source = {{"@id", newId()}, {"@type", "Project"}, {"name", "New"}, {"description", ""}, {"defaultBranch", {{"@id", newId()}}}};
        const auto project = std::dynamic_pointer_cast<SysMLv2::REST::Project>(SysMLv2::SysMLv2Deserializer::deserializeJsonString(source.dump()));
        return new DocumentModel(project, nullptr, std::vector<std::shared_ptr<KerML::Entities::Element>>{});
    }

    quint64 lastUsed(const OpenDocumentsModel &model, int row) {
        return model.data(model.index(row), OpenDocumentsModel::LastUsedRole).toULongLong();
    }
}

class OpenDocumentsModelTests : public QObject {
    Q_OBJECT

private slots:
    void roleIsExposedToQml() {
        OpenDocumentsModel model;
        QCOMPARE(model.roleNames().value(OpenDocumentsModel::LastUsedRole), QByteArray("lastUsed"));
    }

    void appendAssignsIncreasingValues() {
        OpenDocumentsModel model;
        model.append("a", newDocument());
        model.append("b", newDocument());
        model.append("c", newDocument());
        QCOMPARE(model.count(), 3);
        QVERIFY(lastUsed(model, 0) > 0);
        QVERIFY(lastUsed(model, 0) < lastUsed(model, 1));
        QVERIFY(lastUsed(model, 1) < lastUsed(model, 2));
    }

    void touchMakesEntryMostRecentAndKeepsOrder() {
        OpenDocumentsModel model;
        auto *first = newDocument();
        auto *second = newDocument();
        auto *third = newDocument();
        model.append("a", first);
        model.append("b", second);
        model.append("c", third);

        QSignalSpy spy(&model, &QAbstractItemModel::dataChanged);
        model.touch(0);
        QCOMPARE(spy.count(), 1);
        const auto arguments = spy.takeFirst();
        QCOMPARE(arguments.at(0).value<QModelIndex>().row(), 0);
        QCOMPARE(arguments.at(1).value<QModelIndex>().row(), 0);
        QVERIFY(arguments.at(2).value<QList<int>>().contains(OpenDocumentsModel::LastUsedRole));

        QVERIFY(lastUsed(model, 0) > lastUsed(model, 2));
        QVERIFY(lastUsed(model, 2) > lastUsed(model, 1));
        // The order of the entries (the tab indices) is unchanged.
        QCOMPARE(model.at(0), first);
        QCOMPARE(model.at(1), second);
        QCOMPARE(model.at(2), third);
        QCOMPARE(model.indexOfKey("b"), 1);
    }

    void touchOfTheMostRecentEntryDoesNothing() {
        OpenDocumentsModel model;
        model.append("a", newDocument());
        model.append("b", newDocument());
        const auto before = lastUsed(model, 1);

        QSignalSpy spy(&model, &QAbstractItemModel::dataChanged);
        model.touch(1);
        QCOMPARE(spy.count(), 0);
        QCOMPARE(lastUsed(model, 1), before);
    }

    void touchWithInvalidIndexDoesNothing() {
        OpenDocumentsModel model;
        model.append("a", newDocument());
        const auto before = lastUsed(model, 0);

        QSignalSpy spy(&model, &QAbstractItemModel::dataChanged);
        model.touch(-1);
        model.touch(1);
        QCOMPARE(spy.count(), 0);
        QCOMPARE(lastUsed(model, 0), before);
    }

    void removeKeepsTheRemainingValues() {
        OpenDocumentsModel model;
        model.append("a", newDocument());
        model.append("b", newDocument());
        model.append("c", newDocument());
        model.touch(0);
        const auto a = lastUsed(model, 0);
        const auto c = lastUsed(model, 2);

        model.remove(1);
        QCOMPARE(model.count(), 2);
        QCOMPARE(lastUsed(model, 0), a);
        QCOMPARE(lastUsed(model, 1), c);

        // A new entry is more recent than everything that is left, and touch keeps working after the removal.
        model.append("d", newDocument());
        QVERIFY(lastUsed(model, 2) > a);
        model.touch(1);
        QVERIFY(lastUsed(model, 1) > lastUsed(model, 2));
    }
};

QTEST_GUILESS_MAIN(OpenDocumentsModelTests)
#include "tst_OpenDocumentsModel.moc"
