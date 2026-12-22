#include "RemoteSettings.h"

#include <QDebug>

#include "ServerKey.h"

namespace StructuraSystems::Client {
    RemoteSettings::RemoteSettings(std::string id, QSettings &settings, CredentialStore &credentials)
        : Id(std::move(id)), Settings(settings), Credentials(credentials) {
    }

    const std::string &RemoteSettings::id() const {
        return Id;
    }

    const std::string &RemoteSettings::name() const {
        return Name;
    }

    void RemoteSettings::setName(std::string name) {
        Name = std::move(name);
    }

    const std::string &RemoteSettings::serverPath() const {
        return ServerPath;
    }

    void RemoteSettings::setServerPath(std::string serverPath) {
        // A certificate that was accepted for another server must never be used for this one.
        if (!AcceptedCertificate.empty() &&
            serverKey(QString::fromStdString(ServerPath)) != serverKey(QString::fromStdString(serverPath)))
            AcceptedCertificate.clear();
        ServerPath = std::move(serverPath);
    }

    const std::string &RemoteSettings::acceptedCertificate() const {
        return AcceptedCertificate;
    }

    void RemoteSettings::setAcceptedCertificate(std::string sha256) {
        AcceptedCertificate = std::move(sha256);
    }

    void RemoteSettings::storeAcceptedCertificate() {
        if (AcceptedCertificate.empty())
            Settings.remove(key("CERTIFICATE_SHA256"));
        else
            Settings.setValue(key("CERTIFICATE_SHA256"), QString::fromStdString(AcceptedCertificate));
        Settings.sync();
    }

    const std::string &RemoteSettings::username() const {
        return Username;
    }

    void RemoteSettings::setUsername(std::string username) {
        Username = std::move(username);
    }

    std::string RemoteSettings::password() {
        ensurePasswordLoaded();
        return Password;
    }

    void RemoteSettings::setPassword(std::string password) {
        if (PasswordLoading)
            return; // The real value is not known yet, it must not be replaced (and later written) by a guess.
        if (PasswordLoaded && PasswordKnown && Password == password)
            return;
        Password = std::move(password);
        PasswordLoaded = true;
        PasswordKnown = true;
        PasswordDirty = true;
    }

    bool RemoteSettings::passwordLoaded() const {
        return PasswordLoaded;
    }

    bool RemoteSettings::passwordLoading() const {
        return PasswordLoading;
    }

    void RemoteSettings::setPasswordLoadingCallback(std::function<void()> callback) {
        PasswordLoadingCallback = std::move(callback);
    }

    bool RemoteSettings::rememberPassword() const {
        return RememberPassword;
    }

    void RemoteSettings::setRememberPassword(bool rememberPassword) {
        RememberPassword = rememberPassword;
    }

    void RemoteSettings::setLegacyPassword(const QString &passwordKey, const QString &markerKey) {
        LegacyPasswordKey = passwordKey;
        LegacyMarkerKey = markerKey;
    }

    QString RemoteSettings::key(const char *entry) const {
        return QStringLiteral("REMOTES/") + QString::fromStdString(Id) + QLatin1Char('/') + QLatin1String(entry);
    }

    std::string RemoteSettings::loadedAccount() const {
        if (LoadedUsername.empty() && LoadedServerPath.empty())
            return "";
        return CredentialStore::accountKey(LoadedUsername, LoadedServerPath);
    }

    void RemoteSettings::load() {
        // Full keys instead of beginGroup(): the keychain access spins an event loop and the QSettings object is shared.
        Name = Settings.value(key("NAME")).toString().toStdString();
        ServerPath = Settings.value(key("SERVER_PATH")).toString().toStdString();
        Username = Settings.value(key("USERNAME")).toString().toStdString();
        AcceptedCertificate = Settings.value(key("CERTIFICATE_SHA256")).toString().toStdString();
        RememberPassword = Settings.value(key("REMEMBER_PASSWORD"), true).toBool();
        LoadedUsername = Username;
        LoadedServerPath = ServerPath;
        LoadedRememberPassword = RememberPassword;
        // A move of the keychain entry that did not finish in an earlier session: the keychain still holds the old account.
        if (Settings.contains(key("KEYCHAIN_PENDING"))) {
            LoadedUsername = Settings.value(key("KEYCHAIN_USERNAME")).toString().toStdString();
            LoadedServerPath = Settings.value(key("KEYCHAIN_SERVER_PATH")).toString().toStdString();
            LoadedRememberPassword = Settings.value(key("KEYCHAIN_REMEMBER_PASSWORD"), true).toBool();
        }
        // The password itself is loaded lazily, see ensurePasswordLoaded().
    }

    void RemoteSettings::storeKeychainState(bool pending) {
        if (!pending) {
            if (!Settings.contains(key("KEYCHAIN_PENDING")))
                return;
            for (const auto *entry : {"KEYCHAIN_PENDING", "KEYCHAIN_USERNAME", "KEYCHAIN_SERVER_PATH", "KEYCHAIN_REMEMBER_PASSWORD"})
                Settings.remove(key(entry));
        } else {
            Settings.setValue(key("KEYCHAIN_PENDING"), true);
            Settings.setValue(key("KEYCHAIN_USERNAME"), QString::fromStdString(LoadedUsername));
            Settings.setValue(key("KEYCHAIN_SERVER_PATH"), QString::fromStdString(LoadedServerPath));
            Settings.setValue(key("KEYCHAIN_REMEMBER_PASSWORD"), LoadedRememberPassword);
        }
        Settings.sync();
    }

    void RemoteSettings::store() {
        Settings.setValue(key("NAME"), QString::fromStdString(Name));
        Settings.setValue(key("SERVER_PATH"), QString::fromStdString(ServerPath));
        Settings.setValue(key("USERNAME"), QString::fromStdString(Username));
        Settings.setValue(key("REMEMBER_PASSWORD"), RememberPassword);
        if (AcceptedCertificate.empty())
            Settings.remove(key("CERTIFICATE_SHA256"));
        else
            Settings.setValue(key("CERTIFICATE_SHA256"), QString::fromStdString(AcceptedCertificate));
        Settings.sync();
    }

    void RemoteSettings::remove() {
        // The entry the keychain currently holds, not the one of a not yet saved edit.
        const auto account = loadedAccount();
        if (!account.empty() && !Credentials.deletePassword(account))
            qWarning() << "Could not delete the keychain entry of the removed remote.";
        Settings.remove(QStringLiteral("REMOTES/") + QString::fromStdString(Id));
        removeLegacyPassword();
        Settings.sync();
    }

    void RemoteSettings::removeLegacyPassword() {
        bool changed = false;
        for (const auto &legacyKey : {LegacyPasswordKey, LegacyMarkerKey}) {
            if (legacyKey.isEmpty() || !Settings.contains(legacyKey))
                continue;
            Settings.remove(legacyKey);
            changed = true;
        }
        if (changed)
            Settings.sync();
    }

    void RemoteSettings::ensurePasswordLoaded() {
        // The keychain read spins an event loop, so this can be entered again meanwhile. While loading, the
        // password reads as empty and passwordLoading() is true; nothing is written to the keychain in that time.
        if (PasswordLoaded || PasswordLoading)
            return;
        PasswordLoading = true;
        if (PasswordLoadingCallback)
            PasswordLoadingCallback();
        loadPassword();
        PasswordLoaded = true;
        PasswordLoading = false;
        if (PasswordLoadingCallback)
            PasswordLoadingCallback();
    }

    void RemoteSettings::loadPassword() {
        Password = "";

        const bool hasLegacy = !LegacyPasswordKey.isEmpty() && Settings.contains(LegacyPasswordKey);
        const auto legacyPassword = hasLegacy ? Settings.value(LegacyPasswordKey).toString().toStdString() : std::string();
        const auto account = loadedAccount();

        // What the keychain reflects decides, not a remember flag that was just changed and is not saved to the keychain yet:
        // otherwise turning the flag off would drop a password that was never read.
        if (LoadedRememberPassword && !account.empty()) {
            const auto result = Credentials.readPassword(account);
            if (result.Status == CredentialStore::ReadStatus::Found) {
                // The keychain is newer than a legacy plaintext entry that might still exist.
                Password = result.Password;
                PasswordKnown = true;
                if (hasLegacy)
                    removeLegacyPassword();
                return;
            }
            if (result.Status == CredentialStore::ReadStatus::Error) {
                // A failed read is not "no password": it must never lead to an entry being overwritten or deleted.
                if (hasLegacy && !legacyPassword.empty()) {
                    Password = legacyPassword;
                    PasswordKnown = true;
                    // Not dirty: the keychain may hold a newer entry that is only unreadable right now, a stale
                    // plaintext value must not overwrite it with the next save.
                } else {
                    PasswordKnown = false;
                }
                return;
            }
        }

        // No keychain entry (or the keychain is not used): only a legacy plaintext password can be left.
        PasswordKnown = true;
        if (!hasLegacy)
            return;
        if (legacyPassword.empty()) {
            removeLegacyPassword();
            return;
        }
        Password = legacyPassword;
        if (!RememberPassword) {
            // The password must not be persisted: keep it in memory only.
            removeLegacyPassword();
        } else if (account.empty()) {
            // Nothing to attach the password to yet; the legacy entry stays until a save with a username / server.
            PasswordDirty = true;
        } else if (Credentials.writePassword(account, legacyPassword)) {
            removeLegacyPassword();
        } else {
            qWarning() << "Could not migrate the stored password to the keychain, keeping the legacy entry.";
            PasswordDirty = true;
        }
    }

    void RemoteSettings::syncKeychain() {
        const auto oldAccount = loadedAccount();
        const auto newAccount = Username.empty() && ServerPath.empty() ? std::string()
                                                                       : CredentialStore::accountKey(Username, ServerPath);
        const bool accountChanged = oldAccount != newAccount;
        const bool rememberChanged = RememberPassword != LoadedRememberPassword;
        if (PasswordLoading) {
            // Do not write or delete anything based on a value that is not loaded yet; the move is made up for later.
            if (accountChanged || rememberChanged)
                storeKeychainState(true);
            return;
        }
        if (!PasswordDirty && !accountChanged && !rememberChanged)
            return; // Nothing changed: do not touch the keychain.

        // Until the keychain follows, the settings remember which account it still holds: if the move fails or the
        // application is closed meanwhile, the next start finds the password under the old account and tries again.
        if (accountChanged || rememberChanged)
            storeKeychainState(true);

        // The current value has to be known before it is moved to another account.
        ensurePasswordLoaded();

        bool newAccountDone = true;
        if (!newAccount.empty()) {
            if (!RememberPassword)
                newAccountDone = Credentials.deletePassword(newAccount);
            else if (!PasswordKnown)
                newAccountDone = false; // The read failed: leave the stored entries alone, retry later.
            else if (!Password.empty())
                newAccountDone = Credentials.writePassword(newAccount, Password);
            else if (PasswordDirty)
                newAccountDone = Credentials.deletePassword(newAccount);
        }

        bool allDone = newAccountDone;
        // The entry of the previous username / server must not stay behind.
        if (newAccountDone && !oldAccount.empty() && accountChanged)
            allDone = Credentials.deletePassword(oldAccount);

        if (newAccountDone && !newAccount.empty())
            removeLegacyPassword(); // An old plaintext value must never overwrite the keychain at the next start.
        if (allDone) {
            LoadedUsername = Username;
            LoadedServerPath = ServerPath;
            LoadedRememberPassword = RememberPassword;
            PasswordDirty = false;
            storeKeychainState(false);
        }
    }
}
