//
// Created by Moritz Herzog on 23.04.25.
//

#include "SettingsModel.h"

#include <QStandardPaths>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QUuid>
#include <algorithm>

#include "ServerKey.h"

namespace StructuraSystems::Client {
    namespace {
        std::string trimmed(const std::string &text) {
            return QString::fromStdString(text).trimmed().toStdString();
        }

        /** The name a remote gets if none is given: the host of its address. */
        std::string defaultName(const std::string &serverPath) {
            const auto address = QString::fromStdString(serverPath).trimmed();
            auto host = QUrl(address).host();
            if (host.isEmpty())
                host = QUrl(QStringLiteral("//") + address).host(); // An address without a scheme.
            const auto name = host.isEmpty() ? address : host;
            // A remote without an address (only a user name was stored) still needs a name to be shown.
            return (name.isEmpty() ? QStringLiteral("Remote") : name).toStdString();
        }
    }

    SettingsModel::SettingsModel(const QString &settingsFile, CredentialStore *credentials)
        : Credentials(credentials ? *credentials : OwnCredentials),
          Settings(settingsFile.isEmpty() ? std::make_unique<QSettings>()
                                          : std::make_unique<QSettings>(settingsFile, QSettings::IniFormat)) {
        readFromMemory();
    }

    SettingsModel::~SettingsModel() {

    }

    std::string SettingsModel::workingDirectory() {
        return WorkingDirectory;
    }

    void SettingsModel::setWorkingDirectory(std::string workingDirectory) {
        WorkingDirectory = workingDirectory;
    }

    const std::vector<std::unique_ptr<RemoteSettings>> &SettingsModel::remotes() const {
        return Remotes;
    }

    RemoteSettings *SettingsModel::findRemote(const std::string &id) const {
        for (const auto &remote : Remotes)
            if (remote->id() == id)
                return remote.get();
        return nullptr;
    }

    RemoteSettings *SettingsModel::activeRemote() const {
        return findRemote(ActiveRemoteId);
    }

    std::string SettingsModel::activeRemoteId() const {
        return ActiveRemoteId;
    }

    std::string SettingsModel::serverPath() {
        const auto *remote = activeRemote();
        return remote ? remote->serverPath() : std::string();
    }

    std::string SettingsModel::username() {
        const auto *remote = activeRemote();
        return remote ? remote->username() : std::string();
    }

    std::string SettingsModel::password() {
        auto *remote = activeRemote();
        return remote ? remote->password() : std::string();
    }

    bool SettingsModel::passwordLoaded() const {
        const auto *remote = activeRemote();
        return remote ? remote->passwordLoaded() : true;
    }

    bool SettingsModel::passwordLoading() const {
        const auto *remote = activeRemote();
        return remote && remote->passwordLoading();
    }

    void SettingsModel::setPasswordLoadingCallback(std::function<void()> callback) {
        PasswordLoadingCallback = std::move(callback);
    }

    bool SettingsModel::autoConnect() {
        return AutoConnect;
    }

    void SettingsModel::setAutoConnect(bool autoConnect) {
        AutoConnect = autoConnect;
    }

    bool SettingsModel::keychainAvailable() {
        return Credentials.isAvailable();
    }

    namespace {
        /** Marks a keychain access of the model as running, see SettingsModel::KeychainBusy. */
        struct KeychainGuard {
            explicit KeychainGuard(int &counter) : Counter(counter) { ++Counter; }
            ~KeychainGuard() { --Counter; }
            KeychainGuard(const KeychainGuard &) = delete;
            KeychainGuard &operator=(const KeychainGuard &) = delete;
            int &Counter;
        };
    }

    std::unique_ptr<RemoteSettings> SettingsModel::createRemote(std::string id) {
        auto remote = std::make_unique<RemoteSettings>(std::move(id), *Settings, Credentials);
        remote->setPasswordLoadingCallback([this]() {
            if (PasswordLoadingCallback)
                PasswordLoadingCallback();
        });
        return remote;
    }

    SettingsModel::RemoteError SettingsModel::validate(const std::string &serverPath, const std::string &username,
                                                       const std::string &ignoreId) const {
        if (serverPath.empty())
            return RemoteError::EmptyServer;
        const auto key = serverKey(QString::fromStdString(serverPath));
        for (const auto &remote : Remotes) {
            if (remote->id() == ignoreId)
                continue;
            // The keychain account is built from user name and address, so two such remotes would share an entry.
            if (remote->username() == username && serverKey(QString::fromStdString(remote->serverPath())) == key)
                return RemoteError::Duplicate;
        }
        return RemoteError::None;
    }

    SettingsModel::RemoteError SettingsModel::validateRemote(const std::string &serverPath, const std::string &username,
                                                             const std::string &ignoreId) const {
        return validate(trimmed(serverPath), username, ignoreId);
    }

    SettingsModel::RemoteResult SettingsModel::setAcceptedCertificate(const std::string &id, std::string sha256) {
        auto *remote = findRemote(id);
        if (!remote)
            return {RemoteError::NotFound, id};
        remote->setAcceptedCertificate(std::move(sha256));
        remote->storeAcceptedCertificate();
        return {RemoteError::None, id};
    }

    SettingsModel::RemoteResult SettingsModel::addRemote(std::string name, std::string serverPath, std::string username,
                                                         std::string password, bool rememberPassword,
                                                         std::string certificateSha256) {
        // A keychain access of another call is still running (it spins an event loop): the list must not change under it.
        if (KeychainBusy > 0)
            return {RemoteError::Busy, ""};
        const KeychainGuard guard(KeychainBusy);
        serverPath = trimmed(serverPath);
        name = trimmed(name);
        const auto error = validate(serverPath, username, std::string());
        if (error != RemoteError::None)
            return {error, ""};

        const auto id = QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
        auto remote = createRemote(id);
        remote->setName(name.empty() ? defaultName(serverPath) : name);
        remote->setServerPath(serverPath);
        remote->setAcceptedCertificate(std::move(certificateSha256));
        remote->setUsername(username);
        remote->setRememberPassword(rememberPassword);
        remote->setPassword(std::move(password));
        remote->store();
        remote->syncKeychain();
        Remotes.push_back(std::move(remote));
        storeRemoteOrder();
        if (ActiveRemoteId.empty() || !activeRemote()) {
            ActiveRemoteId = id;
            storeActiveRemote();
        }
        Settings->sync();
        return {RemoteError::None, id};
    }

    SettingsModel::RemoteResult SettingsModel::updateRemote(const std::string &id, std::string name, std::string serverPath,
                                                            std::string username, std::string password,
                                                            bool passwordEdited, bool rememberPassword,
                                                            std::string certificateSha256) {
        auto *remote = findRemote(id);
        if (!remote)
            return {RemoteError::NotFound, id};
        if (remote->passwordLoading() || KeychainBusy > 0)
            return {RemoteError::Busy, id};
        const KeychainGuard guard(KeychainBusy);
        serverPath = trimmed(serverPath);
        name = trimmed(name);
        const auto error = validate(serverPath, username, id);
        if (error != RemoteError::None)
            return {error, id};

        remote->setName(name.empty() ? defaultName(serverPath) : name);
        remote->setServerPath(serverPath); // discards the accepted certificate if this is another server
        if (!certificateSha256.empty())
            remote->setAcceptedCertificate(std::move(certificateSha256));
        remote->setUsername(username);
        remote->setRememberPassword(rememberPassword);
        if (passwordEdited)
            remote->setPassword(std::move(password));
        remote->store();
        remote->syncKeychain();
        return {RemoteError::None, id};
    }

    SettingsModel::RemoteResult SettingsModel::removeRemote(const std::string &id) {
        const auto iterator = std::find_if(Remotes.begin(), Remotes.end(),
                                           [&id](const auto &remote) { return remote->id() == id; });
        if (iterator == Remotes.end())
            return {RemoteError::NotFound, id};
        if ((*iterator)->passwordLoading() || KeychainBusy > 0)
            return {RemoteError::Busy, id};
        const KeychainGuard guard(KeychainBusy);

        (*iterator)->remove();
        Remotes.erase(iterator);
        storeRemoteOrder();
        if (ActiveRemoteId == id) {
            ActiveRemoteId = Remotes.empty() ? std::string() : Remotes.front()->id();
            storeActiveRemote();
        }
        Settings->sync();
        return {RemoteError::None, id};
    }

    bool SettingsModel::setActiveRemote(const std::string &id) {
        if (!findRemote(id))
            return false;
        if (ActiveRemoteId == id)
            return true;
        ActiveRemoteId = id;
        storeActiveRemote();
        Settings->sync();
        return true;
    }

    void SettingsModel::storeRemoteOrder() {
        QStringList order;
        for (const auto &remote : Remotes)
            order << QString::fromStdString(remote->id());
        if (order.isEmpty())
            Settings->remove(QString::fromStdString(REMOTES_ORDER_KEY));
        else
            Settings->setValue(QString::fromStdString(REMOTES_ORDER_KEY), order);
    }

    void SettingsModel::storeActiveRemote() {
        const auto key = QString::fromStdString(CONNECTION_SETTINGS_GROUP_NAME + "/" + ACTIVE_REMOTE_MAP_ENTRY);
        if (ActiveRemoteId.empty())
            Settings->remove(key);
        else
            Settings->setValue(key, QString::fromStdString(ActiveRemoteId));
    }

    void SettingsModel::migrateLegacyWorkingDirectory() {
        const auto newKey = QString::fromStdString(WORKSPACE_SETTINGS_GROUP_NAME + "/" + WORKING_DIRECTORY_MAP_ENTRY);
        const auto entry = QString::fromStdString(WORKING_DIRECTORY_MAP_ENTRY);
        // The old group "GENERAL" is the root section of an INI file, so the value ended up at the root level
        // (or, on other backends, below "GENERAL/").
        const QString oldKeys[] = {entry, QStringLiteral("GENERAL/") + entry};

        bool migrated = false;
        for (const auto &oldKey : oldKeys) {
            if (!Settings->contains(oldKey))
                continue;
            if (!Settings->contains(newKey)) {
                Settings->setValue(newKey, Settings->value(oldKey));
                migrated = true;
            }
            Settings->remove(oldKey);
        }
        if (migrated)
            Settings->sync();
    }

    void SettingsModel::migrateSingleConnection() {
        Settings->beginGroup(QStringLiteral("REMOTES"));
        const bool hasRemotes = !Settings->childKeys().isEmpty() || !Settings->childGroups().isEmpty();
        Settings->endGroup();
        if (hasRemotes)
            return;

        const auto prefix = QString::fromStdString(CONNECTION_SETTINGS_GROUP_NAME + "/");
        const auto serverKeyName = prefix + QString::fromStdString(SERVER_PATH_MAP_ENTRY);
        const auto usernameKeyName = prefix + QString::fromStdString(USERNAME_MAP_ENTRY);
        const auto rememberKeyName = prefix + QString::fromStdString(REMEMBER_PASSWORD_MAP_ENTRY);
        const auto passwordKeyName = prefix + QString::fromStdString(PASSWORD_MAP_ENTRY);
        const auto markerKeyName = prefix + QString::fromStdString(LEGACY_PASSWORD_REMOTE_MAP_ENTRY);

        const auto server = Settings->value(serverKeyName).toString();
        const auto user = Settings->value(usernameKeyName).toString();
        if (server.isEmpty() && user.isEmpty())
            return;

        const auto id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        const auto group = QStringLiteral("REMOTES/") + id + QLatin1Char('/');
        const auto serverAddress = server.trimmed().toStdString();
        Settings->setValue(group + QStringLiteral("NAME"), QString::fromStdString(defaultName(serverAddress)));
        Settings->setValue(group + QStringLiteral("SERVER_PATH"), server);
        Settings->setValue(group + QStringLiteral("USERNAME"), user);
        Settings->setValue(group + QStringLiteral("REMEMBER_PASSWORD"), Settings->value(rememberKeyName, true).toBool());
        Settings->setValue(QString::fromStdString(REMOTES_ORDER_KEY), QStringList{id});
        Settings->setValue(prefix + QString::fromStdString(ACTIVE_REMOTE_MAP_ENTRY), id);
        // The plaintext password moves into the keychain with the first load of this remote's password.
        if (Settings->contains(passwordKeyName))
            Settings->setValue(markerKeyName, id);
        Settings->remove(serverKeyName);
        Settings->remove(usernameKeyName);
        Settings->remove(rememberKeyName);
        Settings->sync();
    }

    void SettingsModel::loadRemotes() {
        Remotes.clear();
        Settings->beginGroup(QStringLiteral("REMOTES"));
        const auto storedOrder = Settings->value(QStringLiteral("ORDER")).toStringList();
        const auto groups = Settings->childGroups();
        Settings->endGroup();

        QStringList ids;
        for (const auto &id : storedOrder)
            if (groups.contains(id) && !ids.contains(id))
                ids << id;
        for (const auto &id : groups) // Groups that are missing in the order list are not lost.
            if (!ids.contains(id))
                ids << id;

        const auto prefix = QString::fromStdString(CONNECTION_SETTINGS_GROUP_NAME + "/");
        const auto legacyOwner = Settings->value(prefix + QString::fromStdString(LEGACY_PASSWORD_REMOTE_MAP_ENTRY)).toString();
        for (const auto &id : ids) {
            auto remote = createRemote(id.toStdString());
            remote->load();
            if (id == legacyOwner)
                remote->setLegacyPassword(prefix + QString::fromStdString(PASSWORD_MAP_ENTRY),
                                          prefix + QString::fromStdString(LEGACY_PASSWORD_REMOTE_MAP_ENTRY));
            Remotes.push_back(std::move(remote));
        }

        ActiveRemoteId = Settings->value(prefix + QString::fromStdString(ACTIVE_REMOTE_MAP_ENTRY)).toString().toStdString();
        if (!findRemote(ActiveRemoteId))
            ActiveRemoteId = Remotes.empty() ? std::string() : Remotes.front()->id();
    }

    void SettingsModel::readFromMemory() {
        migrateLegacyWorkingDirectory();
        Settings->beginGroup(QString::fromStdString(WORKSPACE_SETTINGS_GROUP_NAME));
        WorkingDirectory = Settings->value(QString::fromStdString(WORKING_DIRECTORY_MAP_ENTRY)).toString().toStdString();
        Settings->endGroup();
        Settings->beginGroup(QString::fromStdString(CONNECTION_SETTINGS_GROUP_NAME));
        AutoConnect = Settings->value(QString::fromStdString(AUTO_CONNECT_MAP_ENTRY), true).toBool();
        Settings->endGroup();
        migrateSingleConnection();
        loadRemotes();
        // The passwords themselves are loaded lazily, see RemoteSettings::ensurePasswordLoaded().
    }

    void SettingsModel::saveData() {
        Settings->beginGroup(QString::fromStdString(WORKSPACE_SETTINGS_GROUP_NAME));
        Settings->setValue(QString::fromStdString(WORKING_DIRECTORY_MAP_ENTRY), QString::fromStdString(WorkingDirectory));
        Settings->endGroup();
        Settings->beginGroup(QString::fromStdString(CONNECTION_SETTINGS_GROUP_NAME));
        Settings->setValue(QString::fromStdString(AUTO_CONNECT_MAP_ENTRY), AutoConnect);
        Settings->endGroup();

        // The remotes are persisted when they change; this only retries a keychain write that failed before.
        // Not while another keychain access is running; the next save tries again.
        if (KeychainBusy > 0)
            return;
        const KeychainGuard guard(KeychainBusy);
        for (const auto &remote : Remotes)
            remote->syncKeychain();
    }
}
