//
// Created by Moritz Herzog on 23.04.25.
//

#ifndef STRUCTURASYSTEMS_SETTINGSMODEL_H
#define STRUCTURASYSTEMS_SETTINGSMODEL_H

#include <QSettings>
#include <QString>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "RemoteSettings.h"
#include "../Services/CredentialStore.h"

namespace StructuraSystems::Client {
    class SettingsModel {
    public:
        /** Why adding or changing a remote was refused. */
        enum class RemoteError {
            None,
            /** The server address is empty. */
            EmptyServer,
            /** Another remote has the same server address and user name (they would share one keychain entry). */
            Duplicate,
            /** There is no remote with this id. */
            NotFound,
            /** The password of the remote is being read from the keychain right now. */
            Busy
        };

        struct RemoteResult {
            RemoteError Error = RemoteError::None;
            /** Id of the added / changed remote. */
            std::string Id;
            [[nodiscard]] bool ok() const { return Error == RemoteError::None; }
        };

        /**
         * @param settingsFile INI file to use instead of the application settings (tests).
         * @param credentials keychain access to use instead of the real one (tests); must outlive the model.
         */
        explicit SettingsModel(const QString &settingsFile = QString(), CredentialStore *credentials = nullptr);
        ~SettingsModel();

        std::string workingDirectory();
        void setWorkingDirectory(std::string workingDirectory);

        /** The saved remotes in their stable order. */
        [[nodiscard]] const std::vector<std::unique_ptr<RemoteSettings>> &remotes() const;
        /** @return the active remote, nullptr if there is none. */
        [[nodiscard]] RemoteSettings *activeRemote() const;
        [[nodiscard]] RemoteSettings *findRemote(const std::string &id) const;
        [[nodiscard]] std::string activeRemoteId() const;

        /**
         * Adds a remote and persists it (settings and keychain). The first remote ever added becomes the active one.
         * An empty name defaults to the host of the address.
         */
        RemoteResult addRemote(std::string name, std::string serverPath, std::string username, std::string password,
                               bool rememberPassword, std::string certificateSha256 = std::string());
        /**
         * Changes a remote and persists it. The password is only touched if passwordEdited is true.
         * The accepted certificate stays when only name, user or password change; it is discarded if the address becomes another
         * server (serverKey()). A non-empty certificateSha256 replaces it (after that discarding).
         */
        RemoteResult updateRemote(const std::string &id, std::string name, std::string serverPath, std::string username,
                                  std::string password, bool passwordEdited, bool rememberPassword,
                                  std::string certificateSha256 = std::string());
        /**
         * Stores (or, with an empty value, deletes) the certificate the user accepted for a remote and persists only that.
         * No keychain access.
         */
        RemoteResult setAcceptedCertificate(const std::string &id, std::string sha256);
        /** What adding or changing a remote with these values would be refused for (RemoteError::None if nothing); ignoreId is the remote that is changed. */
        [[nodiscard]] RemoteError validateRemote(const std::string &serverPath, const std::string &username,
                                                 const std::string &ignoreId = std::string()) const;
        /**
         * Removes the remote including its keychain entry. If it was the active one, the first remaining remote becomes
         * active (or none).
         */
        RemoteResult removeRemote(const std::string &id);
        /** Makes the remote the active one and persists that. @return false if there is no such remote. */
        bool setActiveRemote(const std::string &id);

        /* The values of the active remote, empty if there is none. */
        std::string serverPath();
        std::string username();

        /**
         * The password of the active remote. It is loaded lazily: the first call reads it from the OS keychain (and
         * migrates a legacy plaintext entry), so constructing the model never touches the keychain.
         */
        std::string password();
        /** true once the password has been loaded or set, i.e. password() will not access the keychain anymore. */
        bool passwordLoaded() const;
        /**
         * true while password() reads the keychain. The read spins an event loop, so password() can be called
         * re-entrantly; it then returns an empty string that must not be treated as the real password.
         */
        bool passwordLoading() const;
        /** Called whenever passwordLoading() of any remote changes. */
        void setPasswordLoadingCallback(std::function<void()> callback);

        /** If true the application connects to the backend automatically when the Online destination is opened. */
        bool autoConnect();
        void setAutoConnect(bool autoConnect);

        /** false if the OS keychain could not be used by the last access. */
        bool keychainAvailable();

        void saveData();
    private:
        void readFromMemory();
        /** Moves the working directory from the legacy "GENERAL" group (INI root section) to WORKSPACE. */
        void migrateLegacyWorkingDirectory();
        /** Turns the former single connection (CONNECTION/SERVER_PATH, ...) into a remote. */
        void migrateSingleConnection();
        void loadRemotes();
        void storeRemoteOrder();
        void storeActiveRemote();
        /** Creates the remote object (not yet in the list) and wires its callback. */
        std::unique_ptr<RemoteSettings> createRemote(std::string id);
        /** Validation shared by add and update; ignoreId is the remote that is being changed. */
        [[nodiscard]] RemoteError validate(const std::string &serverPath, const std::string &username,
                                           const std::string &ignoreId) const;

        std::string WorkingDirectory;
        bool AutoConnect = true;
        std::string ActiveRemoteId;
        /**
         * Number of running calls that change remotes and access the keychain. Such an access spins an event loop, so the
         * user can trigger another change meanwhile; that one is refused (RemoteError::Busy).
         */
        int KeychainBusy = 0;
        std::vector<std::unique_ptr<RemoteSettings>> Remotes;
        std::function<void()> PasswordLoadingCallback;

        CredentialStore OwnCredentials;
        CredentialStore &Credentials;

        std::unique_ptr<QSettings> Settings;
        const std::string WORKSPACE_SETTINGS_GROUP_NAME = "WORKSPACE";
        const std::string WORKING_DIRECTORY_MAP_ENTRY = "WORKING_DIR";
        const std::string CONNECTION_SETTINGS_GROUP_NAME = "CONNECTION";
        /** Entries of the former single connection, only read for the migration to remotes. */
        const std::string SERVER_PATH_MAP_ENTRY = "SERVER_PATH";
        const std::string USERNAME_MAP_ENTRY = "USERNAME";
        const std::string REMEMBER_PASSWORD_MAP_ENTRY = "REMEMBER_PASSWORD";
        /** Legacy plaintext entry, only read for the migration to the keychain. */
        const std::string PASSWORD_MAP_ENTRY = "PASSWORD";
        /** Id of the remote that the legacy plaintext password belongs to, removed together with the password. */
        const std::string LEGACY_PASSWORD_REMOTE_MAP_ENTRY = "LEGACY_PASSWORD_REMOTE";
        const std::string AUTO_CONNECT_MAP_ENTRY = "AUTO_CONNECT";
        const std::string ACTIVE_REMOTE_MAP_ENTRY = "ACTIVE_REMOTE";
        /** Ids of the remotes in their display order (QSettings sorts child groups alphabetically). */
        const std::string REMOTES_ORDER_KEY = "REMOTES/ORDER";
    };
}

#endif //STRUCTURASYSTEMS_SETTINGSMODEL_H
