#ifndef STRUCTURASYSTEMS_REMOTESETTINGS_H
#define STRUCTURASYSTEMS_REMOTESETTINGS_H

#include <QSettings>
#include <QString>
#include <functional>
#include <string>

#include "../Services/CredentialStore.h"

namespace StructuraSystems::Client {
    /**
     * One saved backend server: name, address, user name and password. The values are persisted in the QSettings group
     * "REMOTES/<id>", the password lives in the OS keychain (see CredentialStore). Owned by SettingsModel.
     */
    class RemoteSettings {
    public:
        /** Both references must outlive the object. */
        RemoteSettings(std::string id, QSettings &settings, CredentialStore &credentials);

        [[nodiscard]] const std::string &id() const;

        [[nodiscard]] const std::string &name() const;
        void setName(std::string name);

        [[nodiscard]] const std::string &serverPath() const;
        void setServerPath(std::string serverPath);

        [[nodiscard]] const std::string &username() const;
        void setUsername(std::string username);

        /**
         * The password is loaded lazily: the first call reads it from the OS keychain (and migrates a legacy
         * plaintext entry), so constructing the object never touches the keychain.
         */
        std::string password();
        void setPassword(std::string password);
        /** true once the password has been loaded or set, i.e. password() will not access the keychain anymore. */
        [[nodiscard]] bool passwordLoaded() const;
        /**
         * true while password() reads the keychain. The read spins an event loop, so password() can be called
         * re-entrantly; it then returns an empty string that must not be treated as the real password.
         */
        [[nodiscard]] bool passwordLoading() const;
        /** Called whenever passwordLoading() changes. */
        void setPasswordLoadingCallback(std::function<void()> callback);

        /** If false the password is only kept in memory and removed from the keychain on save. */
        [[nodiscard]] bool rememberPassword() const;
        void setRememberPassword(bool rememberPassword);

        /**
         * Marks the legacy plaintext password (a QSettings key) as belonging to this remote: it is moved into the
         * keychain with the first password load. markerKey, if not empty, is removed together with it.
         */
        void setLegacyPassword(const QString &passwordKey, const QString &markerKey);

        /** Reads the values from the settings; the keychain is not touched. */
        void load();
        /** Writes the values to the settings. */
        void store();
        /** Writes / deletes the keychain entry so it matches the in-memory state. Does nothing if nothing changed. */
        void syncKeychain();
        /** Deletes the keychain entry and the settings group of this remote. */
        void remove();

    private:
        [[nodiscard]] QString key(const char *entry) const;
        /** Loads the password from the keychain on first use, including the migration of the legacy plaintext entry. */
        void ensurePasswordLoaded();
        /** Does the actual work of ensurePasswordLoaded(); runs with PasswordLoading set. */
        void loadPassword();
        /** Removes the legacy plaintext password from QSettings. */
        void removeLegacyPassword();
        /**
         * Records (pending) or forgets the account the keychain still holds while it differs from the stored username /
         * server, so that an unfinished move of the entry survives a restart.
         */
        void storeKeychainState(bool pending);
        /** Account key of the entry that was loaded from / last written to the keychain. */
        [[nodiscard]] std::string loadedAccount() const;

        std::string Id;
        std::string Name;
        std::string ServerPath;
        std::string Username;
        std::string Password;
        bool RememberPassword = true;

        QSettings &Settings;
        CredentialStore &Credentials;
        QString LegacyPasswordKey;
        QString LegacyMarkerKey;

        /** Username, server path and remember flag the keychain currently reflects (last load / successful save). */
        std::string LoadedUsername;
        std::string LoadedServerPath;
        bool LoadedRememberPassword = true;
        /** The password was loaded or set. */
        bool PasswordLoaded = false;
        /** A keychain read is in progress. */
        bool PasswordLoading = false;
        std::function<void()> PasswordLoadingCallback;
        /** Password is trustworthy: not the result of a failed keychain read. Only then it may overwrite or delete entries. */
        bool PasswordKnown = false;
        /** The password was changed in memory and still has to be written to the keychain. */
        bool PasswordDirty = false;
    };
}

#endif //STRUCTURASYSTEMS_REMOTESETTINGS_H
