//
// Created by Moritz Herzog on 07.10.26.
//

#include "SettingsController.h"

#include <QStandardPaths>

#include "../Models/ServerKey.h"

namespace StructuraSystems::Client {
    SettingsController::SettingsController(QObject *parent) : QObject(parent), Remotes(new RemoteListModel(this)) {
        AppearanceSettings.beginGroup(APPEARANCE_SETTINGS_GROUP_NAME);
        ThemeMode = qBound(0, AppearanceSettings.value(THEME_MODE_ENTRY, 0).toInt(), 2);
        AppearanceSettings.endGroup();
        AppearanceSettings.beginGroup(STARTUP_SETTINGS_GROUP_NAME);
        StartView = qBound(0, AppearanceSettings.value(START_VIEW_ENTRY, 0).toInt(), 2);
        AppearanceSettings.endGroup();
        Settings.setPasswordLoadingCallback([this]() { emit passwordLoadingChanged(); });
        remotesUpdated();
    }

    QString SettingsController::workingDirectory() const {
        // SettingsModel getters are not const.
        return QString::fromStdString(const_cast<SettingsModel &>(Settings).workingDirectory());
    }

    void SettingsController::setWorkingDirectory(const QString &workingDirectory) {
        if (workingDirectory == this->workingDirectory())
            return;
        Settings.setWorkingDirectory(workingDirectory.toStdString());
        emit workingDirectoryChanged();
    }

    QUrl SettingsController::workingDirectoryUrl() const {
        const auto directory = workingDirectory();
        return directory.isEmpty() ? QUrl() : QUrl::fromLocalFile(directory);
    }

    void SettingsController::setWorkingDirectoryUrl(const QUrl &url) {
        setWorkingDirectory(url.isLocalFile() ? url.toLocalFile() : url.toString());
    }

    RemoteListModel *SettingsController::remotes() const {
        return Remotes;
    }

    QString SettingsController::activeRemoteId() const {
        return QString::fromStdString(Settings.activeRemoteId());
    }

    QString SettingsController::activeRemoteName() const {
        const auto *remote = Settings.activeRemote();
        return remote ? QString::fromStdString(remote->name()) : QString();
    }

    QString SettingsController::remoteErrorText(SettingsModel::RemoteError error) {
        switch (error) {
            case SettingsModel::RemoteError::None:
                return {};
            case SettingsModel::RemoteError::EmptyServer:
                return tr("Please enter the server address.");
            case SettingsModel::RemoteError::Duplicate:
                return tr("A remote with this server address and user name already exists.");
            case SettingsModel::RemoteError::NotFound:
                return tr("This remote does not exist any more.");
            case SettingsModel::RemoteError::Busy:
                return tr("The password of this remote is being read from the keychain. Please try again in a moment.");
        }
        return {};
    }

    void SettingsController::remotesUpdated() {
        QList<RemoteInfo> infos;
        for (const auto &remote : Settings.remotes())
            infos.append({QString::fromStdString(remote->id()), QString::fromStdString(remote->name()),
                          QString::fromStdString(remote->serverPath()), QString::fromStdString(remote->username()),
                          remote->rememberPassword()});
        Remotes->setRemotes(std::move(infos), activeRemoteId());
        emit activeRemoteChanged();
        emit remotesChanged();
    }

    QString SettingsController::addRemote(const QString &name, const QString &serverPath, const QString &username,
                                          const QString &password, bool rememberPassword, const QString &certificateSha256) {
        const auto keychainWasAvailable = keychainAvailable();
        const auto result = Settings.addRemote(name.toStdString(), serverPath.toStdString(), username.toStdString(),
                                               password.toStdString(), rememberPassword, certificateSha256.toStdString());
        if (keychainWasAvailable != keychainAvailable())
            emit keychainAvailableChanged();
        if (!result.ok())
            return remoteErrorText(result.Error);
        remotesUpdated();
        return {};
    }

    QString SettingsController::updateRemote(const QString &id, const QString &name, const QString &serverPath,
                                             const QString &username, const QString &password, bool passwordEdited,
                                             bool rememberPassword, const QString &certificateSha256) {
        const auto keychainWasAvailable = keychainAvailable();
        const auto result = Settings.updateRemote(id.toStdString(), name.toStdString(), serverPath.toStdString(),
                                                  username.toStdString(), password.toStdString(), passwordEdited,
                                                  rememberPassword, certificateSha256.toStdString());
        if (keychainWasAvailable != keychainAvailable())
            emit keychainAvailableChanged();
        if (!result.ok())
            return remoteErrorText(result.Error);
        remotesUpdated();
        return {};
    }

    QString SettingsController::remoteProblem(const QString &id, const QString &serverPath, const QString &username) const {
        if (!id.isEmpty() && !hasRemote(id))
            return remoteErrorText(SettingsModel::RemoteError::NotFound);
        return remoteErrorText(Settings.validateRemote(serverPath.toStdString(), username.toStdString(), id.toStdString()));
    }

    bool SettingsController::remoteAddressChanged(const QString &id, const QString &serverPath) const {
        const auto *remote = Settings.findRemote(id.toStdString());
        return remote == nullptr || serverKey(QString::fromStdString(remote->serverPath())) != serverKey(serverPath);
    }

    QString SettingsController::acceptedCertificate(const QString &id) const {
        const auto *remote = Settings.findRemote(id.toStdString());
        return remote ? QString::fromStdString(remote->acceptedCertificate()) : QString();
    }

    QString SettingsController::remoteServerPath(const QString &id) const {
        const auto *remote = Settings.findRemote(id.toStdString());
        return remote ? QString::fromStdString(remote->serverPath()) : QString();
    }

    bool SettingsController::setAcceptedCertificate(const QString &id, const QString &sha256) {
        return Settings.setAcceptedCertificate(id.toStdString(), sha256.toStdString()).ok();
    }

    QString SettingsController::removeRemote(const QString &id) {
        const auto keychainWasAvailable = keychainAvailable();
        const auto result = Settings.removeRemote(id.toStdString());
        if (keychainWasAvailable != keychainAvailable())
            emit keychainAvailableChanged();
        if (!result.ok())
            return remoteErrorText(result.Error);
        remotesUpdated();
        return {};
    }

    bool SettingsController::setActiveRemote(const QString &id) {
        if (id == activeRemoteId())
            return Settings.findRemote(id.toStdString()) != nullptr;
        if (!Settings.setActiveRemote(id.toStdString()))
            return false;
        remotesUpdated();
        return true;
    }

    bool SettingsController::hasRemote(const QString &id) const {
        return Settings.findRemote(id.toStdString()) != nullptr;
    }

    QString SettingsController::remoteIdForServer(const QString &serverAddress) const {
        const auto key = serverKey(serverAddress);
        QString found;
        for (const auto &remote : Settings.remotes()) {
            if (serverKey(QString::fromStdString(remote->serverPath())) != key)
                continue;
            const auto id = QString::fromStdString(remote->id());
            if (id == activeRemoteId())
                return id;
            if (found.isEmpty())
                found = id;
        }
        return found;
    }

    QString SettingsController::serverPath() const {
        return QString::fromStdString(const_cast<SettingsModel &>(Settings).serverPath());
    }

    QString SettingsController::username() const {
        return QString::fromStdString(const_cast<SettingsModel &>(Settings).username());
    }

    QString SettingsController::password() const {
        // The first access loads the password from the keychain (lazily, see RemoteSettings::password()). QML is
        // notified afterwards, because that access can also change the keychain availability.
        auto &model = const_cast<SettingsModel &>(Settings);
        const auto wasLoaded = model.passwordLoaded();
        const auto wasAvailable = model.keychainAvailable();
        const auto result = QString::fromStdString(model.password());
        // A re-entrant call during the keychain read returns early (still loading); only the call that finished the
        // load notifies.
        if (!wasLoaded && model.passwordLoaded()) {
            auto *self = const_cast<SettingsController *>(this);
            if (wasAvailable != model.keychainAvailable())
                emit self->keychainAvailableChanged();
        }
        return result;
    }

    bool SettingsController::autoConnect() const {
        return const_cast<SettingsModel &>(Settings).autoConnect();
    }

    void SettingsController::setAutoConnect(bool autoConnect) {
        if (autoConnect == this->autoConnect())
            return;
        Settings.setAutoConnect(autoConnect);
        emit autoConnectChanged();
    }

    bool SettingsController::passwordLoading() const {
        return Settings.passwordLoading();
    }

    bool SettingsController::passwordLoaded() const {
        return Settings.passwordLoaded();
    }

    bool SettingsController::keychainAvailable() const {
        return const_cast<SettingsModel &>(Settings).keychainAvailable();
    }

    int SettingsController::themeMode() const {
        return ThemeMode;
    }

    void SettingsController::setThemeMode(int themeMode) {
        themeMode = qBound(0, themeMode, 2);
        if (themeMode == ThemeMode)
            return;
        ThemeMode = themeMode;
        emit themeModeChanged();
    }

    int SettingsController::startView() const {
        return StartView;
    }

    void SettingsController::setStartView(int startView) {
        startView = qBound(0, startView, 2);
        if (startView == StartView)
            return;
        StartView = startView;
        emit startViewChanged();
    }

    void SettingsController::save() {
        const auto keychainWasAvailable = keychainAvailable();
        Settings.saveData();
        if (keychainWasAvailable != keychainAvailable())
            emit keychainAvailableChanged();

        AppearanceSettings.beginGroup(APPEARANCE_SETTINGS_GROUP_NAME);
        AppearanceSettings.setValue(THEME_MODE_ENTRY, ThemeMode);
        AppearanceSettings.endGroup();
        AppearanceSettings.beginGroup(STARTUP_SETTINGS_GROUP_NAME);
        AppearanceSettings.setValue(START_VIEW_ENTRY, StartView);
        AppearanceSettings.endGroup();
        AppearanceSettings.sync();

        emit saved();
    }

    void SettingsController::initWithDefaultsIfEmpty() {
        if (!workingDirectory().isEmpty())
            return;
        // Only the working directory is defaulted, so already configured connection data is not lost.
        setWorkingDirectory(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
    }
}
