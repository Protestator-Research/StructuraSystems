//
// Created by Moritz Herzog on 07.10.26.
//

#ifndef STRUCTURASYSTEMS_SETTINGSCONTROLLER_H
#define STRUCTURASYSTEMS_SETTINGSCONTROLLER_H

#include <QObject>
#include <QSettings>
#include <QString>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

#include "RemoteListModel.h"
#include "../Models/SettingsModel.h"

namespace StructuraSystems::Client {
    /**
     * QML facing wrapper around the SettingsModel. Changes of the properties are held in memory until save() is called;
     * the saved remotes are the exception: adding, changing, removing and activating one persists it right away.
     */
    class SettingsController : public QObject {
        Q_OBJECT
        QML_ELEMENT
        QML_UNCREATABLE("SettingsController is owned by AppController.")
        Q_PROPERTY(QString workingDirectory READ workingDirectory WRITE setWorkingDirectory NOTIFY workingDirectoryChanged)
        Q_PROPERTY(QUrl workingDirectoryUrl READ workingDirectoryUrl WRITE setWorkingDirectoryUrl NOTIFY workingDirectoryChanged)
        /** The saved remotes (backend servers); one of them is the active one. */
        Q_PROPERTY(StructuraSystems::Client::RemoteListModel *remotes READ remotes CONSTANT)
        /** Id of the active remote, empty if there is none. */
        Q_PROPERTY(QString activeRemoteId READ activeRemoteId NOTIFY activeRemoteChanged)
        /** Name of the active remote, empty if there is none. */
        Q_PROPERTY(QString activeRemoteName READ activeRemoteName NOTIFY activeRemoteChanged)
        /** If true the application connects to the backend automatically when the Online destination is opened. */
        Q_PROPERTY(bool autoConnect READ autoConnect WRITE setAutoConnect NOTIFY autoConnectChanged)
        /** true while the password is read from the keychain; saving and connecting must wait for it. */
        Q_PROPERTY(bool passwordLoading READ passwordLoading NOTIFY passwordLoadingChanged)
        /** false if the OS keychain could not be used; updated after saving. */
        Q_PROPERTY(bool keychainAvailable READ keychainAvailable NOTIFY keychainAvailableChanged)
        /** 0 = follow system, 1 = light, 2 = dark */
        Q_PROPERTY(int themeMode READ themeMode WRITE setThemeMode NOTIFY themeModeChanged)
        /** 0 = last used, 1 = local projects, 2 = online projects */
        Q_PROPERTY(int startView READ startView WRITE setStartView NOTIFY startViewChanged)
    public:
        explicit SettingsController(QObject *parent = nullptr);
        ~SettingsController() override = default;

        [[nodiscard]] QString workingDirectory() const;
        void setWorkingDirectory(const QString &workingDirectory);

        [[nodiscard]] QUrl workingDirectoryUrl() const;
        void setWorkingDirectoryUrl(const QUrl &url);

        [[nodiscard]] RemoteListModel *remotes() const;
        [[nodiscard]] QString activeRemoteId() const;
        [[nodiscard]] QString activeRemoteName() const;

        /** Adds a remote and makes it the active one if it is the first. @return an empty string or the error text. */
        Q_INVOKABLE QString addRemote(const QString &name, const QString &serverPath, const QString &username,
                                      const QString &password, bool rememberPassword);
        /**
         * Changes a remote. The password is only replaced if passwordEdited is true, so the dialog never has to read it.
         * @return an empty string or the error text.
         */
        Q_INVOKABLE QString updateRemote(const QString &id, const QString &name, const QString &serverPath,
                                         const QString &username, const QString &password, bool passwordEdited,
                                         bool rememberPassword);
        /** Removes a remote including its keychain entry. @return an empty string or the error text. */
        Q_INVOKABLE QString removeRemote(const QString &id);
        /** Makes the remote the active one. Connecting is up to the caller (AppController::selectRemote). */
        Q_INVOKABLE bool setActiveRemote(const QString &id);

        /** @return true if there is a remote with this id. */
        [[nodiscard]] bool hasRemote(const QString &id) const;
        /** Id of the remote whose server address is the same server (see serverKey()), the active one preferred; empty if none. */
        [[nodiscard]] QString remoteIdForServer(const QString &serverAddress) const;

        /* The values of the active remote, empty if there is none. */
        [[nodiscard]] QString serverPath() const;
        [[nodiscard]] QString username() const;
        /** Loads the password from the keychain on first use, see RemoteSettings::password(). */
        [[nodiscard]] QString password() const;

        [[nodiscard]] bool autoConnect() const;
        void setAutoConnect(bool autoConnect);

        [[nodiscard]] bool keychainAvailable() const;

        [[nodiscard]] bool passwordLoading() const;
        /** true once password() does not access the keychain any more. */
        [[nodiscard]] bool passwordLoaded() const;

        [[nodiscard]] int themeMode() const;
        void setThemeMode(int themeMode);

        [[nodiscard]] int startView() const;
        void setStartView(int startView);

        /** Persists all settings. */
        Q_INVOKABLE void save();

        /** Fills the working directory with the default location if none has been configured yet. */
        void initWithDefaultsIfEmpty();

    signals:
        void workingDirectoryChanged();
        /** The active remote or one of its shown values changed. */
        void activeRemoteChanged();
        /** A remote was added, changed, removed or activated. */
        void remotesChanged();
        void autoConnectChanged();
        void keychainAvailableChanged();
        void passwordLoadingChanged();
        void themeModeChanged();
        void startViewChanged();
        /** Emitted after save() persisted the settings. */
        void saved();

    private:
        /** Refreshes the list model and notifies after the remotes changed. */
        void remotesUpdated();
        [[nodiscard]] static QString remoteErrorText(SettingsModel::RemoteError error);

        SettingsModel Settings;
        RemoteListModel *Remotes;
        QSettings AppearanceSettings;
        int ThemeMode = 0;
        int StartView = 0;

        const QString APPEARANCE_SETTINGS_GROUP_NAME = "APPEARANCE";
        const QString THEME_MODE_ENTRY = "THEME_MODE";
        const QString STARTUP_SETTINGS_GROUP_NAME = "STARTUP";
        const QString START_VIEW_ENTRY = "START_VIEW";
    };
}

#endif //STRUCTURASYSTEMS_SETTINGSCONTROLLER_H
