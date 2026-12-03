//
// RecentProjectsModel: order, de-duplication, the cap of 10 entries, persistence in an INI file, entries with a missing
// path surviving a reload, dropping of invalid entries, remove and clear.
//

#include <QDir>
#include <QFile>
#include <QSettings>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

#include "../src/ViewModels/RecentProjectsModel.h"

using namespace StructuraSystems::Client;

class RecentProjectsTests : public QObject {
    Q_OBJECT

private:
    QString makeFolder(const QTemporaryDir &root, const QString &name) {
        const auto path = root.filePath(name);
        QDir().mkpath(path);
        return path;
    }

    QString makeFile(const QTemporaryDir &root, const QString &name) {
        const auto path = root.filePath(name);
        QFile file(path);
        if (file.open(QIODevice::WriteOnly))
            file.write("x");
        return path;
    }

private slots:
    void newestFirst() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        RecentProjectsModel model(nullptr, dir.filePath("recent.ini"));
        QCOMPARE(model.count(), 0);

        QSignalSpy countSpy(&model, &RecentProjectsModel::countChanged);
        model.add(RecentProjectsModel::Folder, "a", makeFolder(dir, "a"));
        model.add(RecentProjectsModel::File, "b.sysml", makeFile(dir, "b.sysml"));
        model.add(RecentProjectsModel::Online, "Online", "http://localhost:9000", "id-1");

        QCOMPARE(model.count(), 3);
        QCOMPARE(countSpy.count(), 3);
        QCOMPARE(model.entryAt(0).Title, QString("Online"));
        QCOMPARE(model.entryAt(0).EntryKind, RecentProjectsModel::Online);
        QCOMPARE(model.entryAt(0).ProjectId, QString("id-1"));
        QCOMPARE(model.entryAt(1).EntryKind, RecentProjectsModel::File);
        QCOMPARE(model.entryAt(2).EntryKind, RecentProjectsModel::Folder);
        QVERIFY(model.entryAt(0).LastOpened.isValid());
        QVERIFY(model.entryAt(3).Location.isEmpty());
        QVERIFY(model.entryAt(-1).Location.isEmpty());

        const auto first = model.index(0);
        QCOMPARE(model.data(first, RecentProjectsModel::KindRole).toInt(), int(RecentProjectsModel::Online));
        QCOMPARE(model.data(first, RecentProjectsModel::TitleRole).toString(), QString("Online"));
        QCOMPARE(model.data(first, RecentProjectsModel::SubtitleRole).toString(), QString("http://localhost:9000"));
        QVERIFY(model.data(first, RecentProjectsModel::LastOpenedRole).toDateTime().isValid());
        const auto names = model.roleNames();
        QCOMPARE(names.value(RecentProjectsModel::KindRole), QByteArray("kind"));
        QCOMPARE(names.value(RecentProjectsModel::SubtitleRole), QByteArray("subtitle"));
    }

    void sameEntryMovesToTheTop() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        RecentProjectsModel model(nullptr, dir.filePath("recent.ini"));
        const auto a = makeFolder(dir, "a");
        const auto b = makeFolder(dir, "b");
        model.add(RecentProjectsModel::Folder, "a", a);
        model.add(RecentProjectsModel::Folder, "b", b);

        QSignalSpy movedSpy(&model, &RecentProjectsModel::rowsMoved);
        QSignalSpy countSpy(&model, &RecentProjectsModel::countChanged);
        // The same folder written differently, with a new title
        model.add(RecentProjectsModel::Folder, "renamed", a + "/../a/");
        QCOMPARE(model.count(), 2);
        QCOMPARE(movedSpy.count(), 1);
        QCOMPARE(countSpy.count(), 0);
        QCOMPARE(model.entryAt(0).Title, QString("renamed"));
        QCOMPARE(model.entryAt(0).Location, QDir::cleanPath(a));
        QCOMPARE(model.entryAt(1).Title, QString("b"));

        // The top entry is only updated
        model.add(RecentProjectsModel::Folder, "again", a);
        QCOMPARE(model.count(), 2);
        QCOMPARE(model.entryAt(0).Title, QString("again"));
    }

    void kindIsPartOfTheIdentity() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        RecentProjectsModel model(nullptr, dir.filePath("recent.ini"));
        const auto path = makeFile(dir, "same");
        model.add(RecentProjectsModel::File, "file", path);
        model.add(RecentProjectsModel::Folder, "folder", path);
        QCOMPARE(model.count(), 2);

        // Online: the project id counts, and so does the server
        model.add(RecentProjectsModel::Online, "p1", "http://server", "1");
        model.add(RecentProjectsModel::Online, "p2", "http://server", "2");
        model.add(RecentProjectsModel::Online, "p1 other server", "http://other", "1");
        QCOMPARE(model.count(), 5);
        model.add(RecentProjectsModel::Online, "p1 again", "http://server/", "1");
        QCOMPARE(model.count(), 5);
        QCOMPARE(model.entryAt(0).Title, QString("p1 again"));
    }

    void capOfTen() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        RecentProjectsModel model(nullptr, dir.filePath("recent.ini"));
        for (int i = 0; i < 12; ++i)
            model.add(RecentProjectsModel::Folder, QString("f%1").arg(i), makeFolder(dir, QString("f%1").arg(i)));
        QCOMPARE(model.count(), RecentProjectsModel::MaxEntries);
        QCOMPARE(model.entryAt(0).Title, QString("f11"));
        QCOMPARE(model.entryAt(9).Title, QString("f2"));

        // An existing entry does not push another one out
        model.add(RecentProjectsModel::Folder, "f2", makeFolder(dir, "f2"));
        QCOMPARE(model.count(), RecentProjectsModel::MaxEntries);
        QCOMPARE(model.entryAt(0).Title, QString("f2"));
        QCOMPARE(model.entryAt(9).Title, QString("f3"));
    }

    void persistsAcrossInstances() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto settingsFile = dir.filePath("recent.ini");
        const auto folder = makeFolder(dir, "folder");
        const auto file = makeFile(dir, "model.sysml");
        QDateTime opened;
        {
            RecentProjectsModel model(nullptr, settingsFile);
            model.add(RecentProjectsModel::Folder, "folder", folder);
            model.add(RecentProjectsModel::File, "model.sysml", file);
            model.add(RecentProjectsModel::Online, "Remote", "http://server:9000", "abc");
            opened = model.entryAt(0).LastOpened;
        }
        RecentProjectsModel again(nullptr, settingsFile);
        QCOMPARE(again.count(), 3);
        QCOMPARE(again.entryAt(0).EntryKind, RecentProjectsModel::Online);
        QCOMPARE(again.entryAt(0).Title, QString("Remote"));
        QCOMPARE(again.entryAt(0).Location, QString("http://server:9000"));
        QCOMPARE(again.entryAt(0).ProjectId, QString("abc"));
        QCOMPARE(again.entryAt(0).LastOpened, opened);
        QCOMPARE(again.entryAt(1).Location, QDir::cleanPath(file));
        QCOMPARE(again.entryAt(2).Location, QDir::cleanPath(folder));
    }

    void missingLocalEntriesSurviveAReload() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto settingsFile = dir.filePath("recent.ini");
        const auto folder = makeFolder(dir, "folder");
        const auto file = makeFile(dir, "model.sysml");
        {
            RecentProjectsModel model(nullptr, settingsFile);
            model.add(RecentProjectsModel::Folder, "folder", folder);
            model.add(RecentProjectsModel::File, "model.sysml", file);
            model.add(RecentProjectsModel::Online, "Remote", "http://server", "abc");
        }
        // Like an unmounted drive: the paths are gone, the entries stay (openRecent() reports and removes them when clicked)
        QVERIFY(QFile::remove(file));
        QVERIFY(QDir(folder).removeRecursively());
        {
            RecentProjectsModel model(nullptr, settingsFile);
            QCOMPARE(model.count(), 3);
            QCOMPARE(model.entryAt(1).EntryKind, RecentProjectsModel::File);
            QCOMPARE(model.entryAt(1).Location, QDir::cleanPath(file));
            QCOMPARE(model.entryAt(2).EntryKind, RecentProjectsModel::Folder);
            QCOMPARE(model.entryAt(2).Location, QDir::cleanPath(folder));
        }
        // They are still stored
        RecentProjectsModel third(nullptr, settingsFile);
        QCOMPARE(third.count(), 3);
    }

    void invalidEntriesAreDropped() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto settingsFile = dir.filePath("recent.ini");
        const auto folder = makeFolder(dir, "folder");
        {
            QSettings settings(settingsFile, QSettings::IniFormat);
            settings.beginGroup("RECENT");
            settings.beginWriteArray("Projects", 6);
            const auto write = [&settings](int index, const QVariant &kind, const QString &location, const QString &projectId) {
                settings.setArrayIndex(index);
                settings.setValue("Kind", kind);
                settings.setValue("Title", "t");
                settings.setValue("Location", location);
                settings.setValue("ProjectId", projectId);
            };
            write(0, 7, folder, QString());                                       // unknown kind
            write(1, int(RecentProjectsModel::Folder), QString(), QString());     // no location
            write(2, int(RecentProjectsModel::Online), "http://server", QString()); // online without project id
            write(3, int(RecentProjectsModel::Folder), folder, QString());        // valid
            write(4, int(RecentProjectsModel::Online), "http://server", "abc");   // valid
            write(5, QString("abc"), folder, QString());                          // non-numeric kind
            settings.endArray();
            settings.endGroup();
        }
        {
            RecentProjectsModel model(nullptr, settingsFile);
            QCOMPARE(model.count(), 2);
            QCOMPARE(model.entryAt(0).EntryKind, RecentProjectsModel::Folder);
            QCOMPARE(model.entryAt(1).EntryKind, RecentProjectsModel::Online);
        }
        // The cleaned list was written back
        RecentProjectsModel again(nullptr, settingsFile);
        QCOMPARE(again.count(), 2);
    }

    void longStoredListIsCutToTen() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto settingsFile = dir.filePath("recent.ini");
        {
            QSettings settings(settingsFile, QSettings::IniFormat);
            settings.beginGroup("RECENT");
            settings.beginWriteArray("Projects", 12);
            for (int i = 0; i < 12; ++i) {
                settings.setArrayIndex(i);
                settings.setValue("Kind", int(RecentProjectsModel::Folder));
                settings.setValue("Title", QString("f%1").arg(i));
                settings.setValue("Location", makeFolder(dir, QString("f%1").arg(i)));
                settings.setValue("ProjectId", QString());
            }
            settings.endArray();
            settings.endGroup();
        }
        {
            RecentProjectsModel model(nullptr, settingsFile);
            QCOMPARE(model.count(), RecentProjectsModel::MaxEntries);
            QCOMPARE(model.count(), 10);
        }
        // The shortened list was written back
        RecentProjectsModel again(nullptr, settingsFile);
        QCOMPARE(again.count(), 10);
    }

    void removeAndClear() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto settingsFile = dir.filePath("recent.ini");
        RecentProjectsModel model(nullptr, settingsFile);
        model.add(RecentProjectsModel::Folder, "a", makeFolder(dir, "a"));
        model.add(RecentProjectsModel::Folder, "b", makeFolder(dir, "b"));
        model.add(RecentProjectsModel::Online, "c", "http://server", "id");

        QSignalSpy removedSpy(&model, &RecentProjectsModel::rowsRemoved);
        QSignalSpy countSpy(&model, &RecentProjectsModel::countChanged);
        model.remove(1);
        QCOMPARE(model.count(), 2);
        QCOMPARE(removedSpy.count(), 1);
        QCOMPARE(countSpy.count(), 1);
        QCOMPARE(model.entryAt(1).Title, QString("a"));
        model.remove(5);
        model.remove(-1);
        QCOMPARE(model.count(), 2);

        model.removeEntry(RecentProjectsModel::Online, "http://server/", "id");
        QCOMPARE(model.count(), 1);
        model.removeEntry(RecentProjectsModel::Online, "http://server", "id");
        QCOMPARE(model.count(), 1);

        {
            RecentProjectsModel reloaded(nullptr, settingsFile);
            QCOMPARE(reloaded.count(), 1);
            QCOMPARE(reloaded.entryAt(0).Title, QString("a"));
        }

        QSignalSpy resetSpy(&model, &RecentProjectsModel::modelReset);
        model.clear();
        QCOMPARE(model.count(), 0);
        QCOMPARE(resetSpy.count(), 1);
        model.clear();
        QCOMPARE(resetSpy.count(), 1);

        RecentProjectsModel empty(nullptr, settingsFile);
        QCOMPARE(empty.count(), 0);
    }

    void emptyLocationIsIgnored() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        RecentProjectsModel model(nullptr, dir.filePath("recent.ini"));
        model.add(RecentProjectsModel::Folder, "nothing", QString());
        QCOMPARE(model.count(), 0);
    }
};

QTEST_GUILESS_MAIN(RecentProjectsTests)

#include "tst_RecentProjects.moc"
