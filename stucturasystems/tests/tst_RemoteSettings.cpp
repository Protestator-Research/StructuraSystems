//
// SettingsModel / RemoteSettings: migration of the former single connection, add / update / remove of remotes,
// persistence in an INI file, the active remote, and the keychain handling (against an in-memory CredentialStore).
//

#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>
#include <map>

#include "../src/Models/SettingsModel.h"

using namespace StructuraSystems::Client;

namespace {
    /** In-memory keychain; never touches the OS keychain. */
    class FakeCredentialStore : public CredentialStore {
    public:
        ReadResult readPassword(const std::string &account) override {
            if (FailReads)
                return {ReadStatus::Error, ""};
            const auto iterator = Entries.find(account);
            if (iterator == Entries.end())
                return {ReadStatus::NotFound, ""};
            return {ReadStatus::Found, iterator->second};
        }

        bool writePassword(const std::string &account, const std::string &password) override {
            Entries[account] = password;
            return true;
        }

        bool deletePassword(const std::string &account) override {
            Entries.erase(account);
            return true;
        }

        [[nodiscard]] bool isAvailable() const override { return true; }

        std::map<std::string, std::string> Entries;
        bool FailReads = false;
    };

    std::string account(const std::string &user, const std::string &server) {
        return CredentialStore::accountKey(user, server);
    }
}

class RemoteSettingsTests : public QObject {
    Q_OBJECT

private slots:
    void migratesSingleConnection() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto file = dir.filePath("settings.ini");
        {
            QSettings raw(file, QSettings::IniFormat);
            raw.setValue("CONNECTION/SERVER_PATH", "https://sysml.example.org:9000/");
            raw.setValue("CONNECTION/USERNAME", "alice");
            raw.setValue("CONNECTION/REMEMBER_PASSWORD", true);
            raw.setValue("CONNECTION/PASSWORD", "plain");
            raw.setValue("CONNECTION/AUTO_CONNECT", false);
        }
        FakeCredentialStore store;
        std::string id;
        {
            SettingsModel model(file, &store);
            QCOMPARE(model.remotes().size(), size_t(1));
            auto *remote = model.activeRemote();
            QVERIFY(remote);
            id = remote->id();
            QCOMPARE(remote->name(), std::string("sysml.example.org"));
            QCOMPARE(remote->serverPath(), std::string("https://sysml.example.org:9000/"));
            QCOMPARE(remote->username(), std::string("alice"));
            QVERIFY(remote->rememberPassword());
            QVERIFY(!model.autoConnect());
            // Nothing touched the keychain yet.
            QVERIFY(store.Entries.empty());
            QCOMPARE(model.password(), std::string("plain"));
            QCOMPARE(store.Entries.at(account("alice", "https://sysml.example.org:9000/")), std::string("plain"));
        }
        QSettings raw(file, QSettings::IniFormat);
        QVERIFY(!raw.contains("CONNECTION/SERVER_PATH"));
        QVERIFY(!raw.contains("CONNECTION/USERNAME"));
        QVERIFY(!raw.contains("CONNECTION/REMEMBER_PASSWORD"));
        QVERIFY(!raw.contains("CONNECTION/PASSWORD"));
        QVERIFY(!raw.contains("CONNECTION/LEGACY_PASSWORD_REMOTE"));
        QVERIFY(raw.contains("CONNECTION/AUTO_CONNECT"));

        // Idempotent: a second start finds the same single remote and does not migrate again.
        SettingsModel again(file, &store);
        QCOMPARE(again.remotes().size(), size_t(1));
        QCOMPARE(again.activeRemote()->id(), id);
        QCOMPARE(again.password(), std::string("plain"));
    }

    void legacyPasswordSurvivesRestartBeforeFirstLoad() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        {
            QSettings raw(file, QSettings::IniFormat);
            raw.setValue("CONNECTION/SERVER_PATH", "http://host");
            raw.setValue("CONNECTION/USERNAME", "bob");
            raw.setValue("CONNECTION/PASSWORD", "secret");
        }
        FakeCredentialStore store;
        {
            SettingsModel model(file, &store); // Migrates, but the password is never loaded.
            QCOMPARE(model.remotes().size(), size_t(1));
        }
        QVERIFY(store.Entries.empty());
        SettingsModel again(file, &store);
        QCOMPARE(again.password(), std::string("secret"));
        QCOMPARE(store.Entries.at(account("bob", "http://host")), std::string("secret"));
    }

    void noConnectionMeansNoRemote() {
        QTemporaryDir dir;
        FakeCredentialStore store;
        SettingsModel model(dir.filePath("settings.ini"), &store);
        QVERIFY(model.remotes().empty());
        QVERIFY(!model.activeRemote());
        QCOMPARE(model.serverPath(), std::string());
        QCOMPARE(model.username(), std::string());
        QCOMPARE(model.password(), std::string());
    }

    void addUpdateRemoveAndReload() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        std::string firstId, secondId, thirdId;
        {
            SettingsModel model(file, &store);
            auto first = model.addRemote("Zulu", "http://z.example", "u1", "p1", true);
            auto second = model.addRemote("", "http://a.example/", "u2", "p2", true);
            auto third = model.addRemote("Mike", "http://m.example", "u3", "p3", false);
            QVERIFY(first.ok() && second.ok() && third.ok());
            firstId = first.Id;
            secondId = second.Id;
            thirdId = third.Id;
            QCOMPARE(model.activeRemote()->id(), firstId); // The first remote becomes active.
            QCOMPARE(model.findRemote(secondId)->name(), std::string("a.example")); // Default name: the host.
            QCOMPARE(store.Entries.size(), size_t(2)); // Remember off stores nothing.
            QVERIFY(model.setActiveRemote(secondId));
            QVERIFY(!model.setActiveRemote("nope"));

            auto updated = model.updateRemote(thirdId, "Mike 2", "http://m.example", "u3", "", false, false);
            QVERIFY(updated.ok());
        }
        SettingsModel model(file, &store);
        QCOMPARE(model.remotes().size(), size_t(3));
        // The order is the creation order, not the alphabetical order of the names or ids.
        QCOMPARE(model.remotes()[0]->id(), firstId);
        QCOMPARE(model.remotes()[1]->id(), secondId);
        QCOMPARE(model.remotes()[2]->id(), thirdId);
        QCOMPARE(model.remotes()[0]->name(), std::string("Zulu"));
        QCOMPARE(model.remotes()[2]->name(), std::string("Mike 2"));
        QVERIFY(!model.remotes()[2]->rememberPassword());
        QCOMPARE(model.activeRemote()->id(), secondId);
        QCOMPARE(model.serverPath(), std::string("http://a.example/"));
        QCOMPARE(model.username(), std::string("u2"));
        QCOMPARE(model.password(), std::string("p2"));
        QCOMPARE(model.findRemote(firstId)->password(), std::string("p1"));
    }

    void removingTheActiveRemoteActivatesTheFirstRemaining() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        std::string a, b, c;
        {
            SettingsModel model(file, &store);
            a = model.addRemote("A", "http://a", "u", "pa", true).Id;
            b = model.addRemote("B", "http://b", "u", "pb", true).Id;
            c = model.addRemote("C", "http://c", "u", "pc", true).Id;
            model.setActiveRemote(b);
            QVERIFY(model.removeRemote(b).ok());
            QCOMPARE(model.activeRemote()->id(), a);
            QVERIFY(!model.findRemote(b));
            QVERIFY(model.removeRemote("unknown").Error == SettingsModel::RemoteError::NotFound);
            QVERIFY(model.removeRemote(a).ok());
            QCOMPARE(model.activeRemote()->id(), c);
            QVERIFY(model.removeRemote(c).ok());
            QVERIFY(!model.activeRemote());
            QVERIFY(model.remotes().empty());
        }
        SettingsModel model(file, &store);
        QVERIFY(model.remotes().empty());
        QVERIFY(!model.activeRemote());
        QVERIFY(store.Entries.empty());
    }

    void passwordMovesWithServerOrUserChange() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        SettingsModel model(file, &store);
        const auto id = model.addRemote("R", "http://one", "alice", "pw", true).Id;
        QVERIFY(store.Entries.count(account("alice", "http://one")));

        // Not edited: the password is carried over to the new key (read from the old entry first).
        QVERIFY(model.updateRemote(id, "R", "http://two", "alice", "", false, true).ok());
        QVERIFY(!store.Entries.count(account("alice", "http://one")));
        QCOMPARE(store.Entries.at(account("alice", "http://two")), std::string("pw"));

        QVERIFY(model.updateRemote(id, "R", "http://two", "carol", "", false, true).ok());
        QVERIFY(!store.Entries.count(account("alice", "http://two")));
        QCOMPARE(store.Entries.at(account("carol", "http://two")), std::string("pw"));

        // Edited: the new password is written under the new key.
        QVERIFY(model.updateRemote(id, "R", "http://three", "carol", "new", true, true).ok());
        QCOMPARE(store.Entries.size(), size_t(1));
        QCOMPARE(store.Entries.at(account("carol", "http://three")), std::string("new"));
    }

    void rememberOffRemovesTheEntry() {
        QTemporaryDir dir;
        FakeCredentialStore store;
        SettingsModel model(dir.filePath("settings.ini"), &store);
        const auto id = model.addRemote("R", "http://one", "alice", "pw", true).Id;
        QCOMPARE(store.Entries.size(), size_t(1));
        QVERIFY(model.updateRemote(id, "R", "http://one", "alice", "", false, false).ok());
        QVERIFY(store.Entries.empty());
        // The password stays available in memory for this session.
        QCOMPARE(model.findRemote(id)->password(), std::string("pw"));
        QVERIFY(store.Entries.empty());
    }

    void rejectsDuplicatesAndEmptyAddress() {
        QTemporaryDir dir;
        FakeCredentialStore store;
        SettingsModel model(dir.filePath("settings.ini"), &store);
        const auto first = model.addRemote("A", "http://Host.example/", "alice", "pw", true);
        QVERIFY(first.ok());

        QVERIFY(model.addRemote("", "", "x", "", true).Error == SettingsModel::RemoteError::EmptyServer);
        QVERIFY(model.addRemote("B", "  http://host.example  ", "alice", "", true).Error == SettingsModel::RemoteError::Duplicate);
        // The same server with another user is fine.
        const auto other = model.addRemote("B", "http://host.example", "bob", "pw2", true);
        QVERIFY(other.ok());
        QCOMPARE(model.remotes().size(), size_t(2));
        // Changing it into a duplicate is rejected as well; keeping its own values is not.
        QVERIFY(model.updateRemote(other.Id, "B", "http://host.example", "alice", "", false, true).Error
                == SettingsModel::RemoteError::Duplicate);
        QVERIFY(model.updateRemote(other.Id, "B2", "http://host.example/", "bob", "", false, true).ok());
        QCOMPARE(model.findRemote(other.Id)->username(), std::string("bob"));
        // The rejected attempts did not touch the keychain entry of the first remote.
        QCOMPARE(store.Entries.at(account("alice", "http://Host.example/")), std::string("pw"));
    }

    void removingDeletesOnlyItsOwnEntry() {
        QTemporaryDir dir;
        FakeCredentialStore store;
        SettingsModel model(dir.filePath("settings.ini"), &store);
        const auto a = model.addRemote("A", "http://same", "alice", "pa", true).Id;
        const auto b = model.addRemote("B", "http://same", "bob", "pb", true).Id;
        const auto c = model.addRemote("C", "http://other", "alice", "pc", true).Id;
        QCOMPARE(store.Entries.size(), size_t(3));
        QVERIFY(model.removeRemote(b).ok());
        QCOMPARE(store.Entries.size(), size_t(2));
        QVERIFY(store.Entries.count(account("alice", "http://same")));
        QVERIFY(store.Entries.count(account("alice", "http://other")));
        QCOMPARE(model.findRemote(a)->password(), std::string("pa"));
        QCOMPARE(model.findRemote(c)->password(), std::string("pc"));
    }

    void failedKeychainReadNeverOverwritesOrDeletes() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        std::string id;
        {
            SettingsModel model(file, &store);
            id = model.addRemote("R", "http://one", "alice", "pw", true).Id;
        }
        const auto entries = store.Entries;
        QCOMPARE(entries.size(), size_t(1));

        SettingsModel model(file, &store);
        store.FailReads = true;
        // The password is not known: moving the remote must not write an empty value or delete the old entry.
        QVERIFY(model.updateRemote(id, "R", "http://two", "alice", "", false, true).ok());
        QCOMPARE(store.Entries, entries);
        // Saving later also leaves the keychain alone while the read keeps failing.
        model.saveData();
        QCOMPARE(store.Entries, entries);
        // A failed read also must not make the remote forget its new address.
        QCOMPARE(model.findRemote(id)->serverPath(), std::string("http://two"));
    }

    void rememberOffAfterRestartKeepsThePasswordForTheSession() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        std::string id;
        {
            SettingsModel model(file, &store);
            id = model.addRemote("R", "http://one", "alice", "pw", true).Id;
        }
        // The password was not read in this session when the flag is turned off: it has to be read before the entry goes.
        SettingsModel model(file, &store);
        QVERIFY(model.updateRemote(id, "R", "http://one", "alice", "", false, false).ok());
        QVERIFY(store.Entries.empty());
        QCOMPARE(model.findRemote(id)->password(), std::string("pw"));
    }

    void unfinishedMoveOfTheEntryIsMadeUpForAfterARestart() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        std::string id;
        {
            SettingsModel model(file, &store);
            id = model.addRemote("R", "http://one", "alice", "pw", true).Id;
        }
        {
            // The keychain cannot be read while the address changes: the entry stays under the old account.
            SettingsModel model(file, &store);
            store.FailReads = true;
            QVERIFY(model.updateRemote(id, "R", "http://two", "alice", "", false, true).ok());
            QVERIFY(store.Entries.count(account("alice", "http://one")));
        }
        store.FailReads = false;
        {
            // Next start: the password is still found (under the old account) ...
            SettingsModel model(file, &store);
            QCOMPARE(model.findRemote(id)->serverPath(), std::string("http://two"));
            QCOMPARE(model.findRemote(id)->password(), std::string("pw"));
            // ... and the next save moves the entry.
            model.saveData();
            QCOMPARE(store.Entries.size(), size_t(1));
            QCOMPARE(store.Entries.at(account("alice", "http://two")), std::string("pw"));
        }
        SettingsModel model(file, &store);
        QCOMPARE(model.findRemote(id)->password(), std::string("pw"));
        QSettings raw(file, QSettings::IniFormat);
        QVERIFY(!raw.contains(QString::fromStdString("REMOTES/" + id + "/KEYCHAIN_PENDING")));
    }

    void migratedRemoteFindsTheExistingKeychainEntry() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        {
            QSettings raw(file, QSettings::IniFormat);
            raw.setValue("CONNECTION/SERVER_PATH", "http://one/");
            raw.setValue("CONNECTION/USERNAME", "alice");
        }
        FakeCredentialStore store;
        store.Entries[account("alice", "http://one/")] = "pw";
        SettingsModel model(file, &store);
        QVERIFY(model.activeRemote());
        QCOMPARE(model.password(), std::string("pw"));
        QCOMPARE(store.Entries.size(), size_t(1));
    }

    void saveDataDoesNotTouchTheKeychainWithoutChanges() {
        QTemporaryDir dir;
        const auto file = dir.filePath("settings.ini");
        FakeCredentialStore store;
        {
            SettingsModel model(file, &store);
            model.addRemote("R", "http://one", "alice", "pw", true);
        }
        SettingsModel model(file, &store);
        store.FailReads = true; // Would turn into a failed read if saveData() loaded the password.
        model.setAutoConnect(false);
        model.saveData();
        QVERIFY(!model.passwordLoaded());
        QSettings raw(file, QSettings::IniFormat);
        QVERIFY(!raw.value("CONNECTION/AUTO_CONNECT").toBool());
    }
};

QTEST_GUILESS_MAIN(RemoteSettingsTests)
#include "tst_RemoteSettings.moc"
