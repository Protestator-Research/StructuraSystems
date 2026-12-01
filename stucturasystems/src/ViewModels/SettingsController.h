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

#include "../Models/SettingsModel.h"

namespace StructuraSystems::Client {
    /**
     * QML facing wrapper around the SettingsModel. Changes of the properties are held in memory until save() is called.
     */
    class SettingsController : public QObject {
        Q_OBJECT
        QML_ELEMENT
        QML_UNCREATABLE("SettingsController is owned by AppController.")
        Q_PROPERTY(QString workingDirectory READ workingDirectory WRITE setWorkingDirectory NOTIFY workingDirectoryChanged)
        Q_PROPERTY(QUrl workingDirectoryUrl READ workingDirectoryUrl WRITE setWorkingDirectoryUrl NOTIFY workingDirectoryChanged)
        Q_PROPERTY(QString serverPath READ serverPath WRITE setServerPath NOTIFY serverPathChanged)
        Q_PROPERTY(QString username READ username WRITE setUsername NOTIFY usernameChanged)
        Q_PROPERTY(QString password READ password WRITE setPassword NOTIFY passwordChanged)
        /** If false the password is not stored in the keychain and only kept in memory. */
        Q_PROPERTY(bool rememberPassword READ rememberPassword WRITE setRememberPassword NOTIFY rememberPasswordChanged)
        /** If true the application connects to the backend automatically when the Online destination is opened. */
        Q_PROPERTY(bool autoConnect READ autoConnect WRITE setAutoConnect NOTIFY autoConnectChanged)
        /** true while the password is read from the keychain; saving and connecting must wait for it. */
        Q_PROPERTY(bool passwordLoading READ passwordLoading NOTIFY passwordLoadingChanged)
        /** false if the OS keychain could not be used; updated after saving. */
        Q_PROPERTY(bool keychainAvailable READ keychainAvailable NOTIFY keychainAvailableChanged)
        /** 0 = follow system, 1 = light, 2 = dark */
        Q_PROPERTY(int themeMode READ themeMode WRITE setThemeMode NOTIFY themeModeChanged)
    public:
        explicit SettingsController(QObject *parent = nullptr);
        ~SettingsController() override = default;

        [[nodiscard]] QString workingDirectory() const;
        void setWorkingDirectory(const QString &workingDirectory);

        [[nodiscard]] QUrl workingDirectoryUrl() const;
        void setWorkingDirectoryUrl(const QUrl &url);

        [[nodiscard]] QString serverPath() const;
        void setServerPath(const QString &serverPath);

        [[nodiscard]] QString username() const;
        void setUsername(const QString &username);

        [[nodiscard]] QString password() const;
        void setPassword(const QString &password);

        [[nodiscard]] bool rememberPassword() const;
        void setRememberPassword(bool rememberPassword);

        [[nodiscard]] bool autoConnect() const;
        void setAutoConnect(bool autoConnect);

        [[nodiscard]] bool keychainAvailable() const;

        [[nodiscard]] bool passwordLoading() const;
        /** true once password() does not access the keychain any more. */
        [[nodiscard]] bool passwordLoaded() const;

        [[nodiscard]] int themeMode() const;
        void setThemeMode(int themeMode);

        /** Persists all settings. */
        Q_INVOKABLE void save();

        /** Fills the working directory with the default location if none has been configured yet. */
        void initWithDefaultsIfEmpty();

    signals:
        void workingDirectoryChanged();
        void serverPathChanged();
        void usernameChanged();
        void passwordChanged();
        void rememberPasswordChanged();
        void autoConnectChanged();
        void keychainAvailableChanged();
        void passwordLoadingChanged();
        void themeModeChanged();
        /** Emitted after save() persisted the settings. */
        void saved();

    private:
        SettingsModel Settings;
        QSettings AppearanceSettings;
        int ThemeMode = 0;

        const QString APPEARANCE_SETTINGS_GROUP_NAME = "APPEARANCE";
        const QString THEME_MODE_ENTRY = "THEME_MODE";
    };
}

#endif //STRUCTURASYSTEMS_SETTINGSCONTROLLER_H
