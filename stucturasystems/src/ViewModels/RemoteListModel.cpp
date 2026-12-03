#include "RemoteListModel.h"

namespace StructuraSystems::Client {
    RemoteListModel::RemoteListModel(QObject *parent) : QAbstractListModel(parent) {
    }

    int RemoteListModel::rowCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return int(Remotes.size());
    }

    QVariant RemoteListModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid() || index.row() < 0 || index.row() >= Remotes.size())
            return {};

        const auto &remote = Remotes.at(index.row());
        switch (role) {
            case Qt::DisplayRole:
            case NameRole:
                return remote.Name;
            case RemoteIdRole:
                return remote.Id;
            case ServerPathRole:
                return remote.ServerPath;
            case UsernameRole:
                return remote.Username;
            case RememberPasswordRole:
                return remote.RememberPassword;
            case IsActiveRole:
                return !ActiveId.isEmpty() && remote.Id == ActiveId;
            default:
                return {};
        }
    }

    QHash<int, QByteArray> RemoteListModel::roleNames() const {
        return {
            {RemoteIdRole, "remoteId"},
            {NameRole, "name"},
            {ServerPathRole, "serverPath"},
            {UsernameRole, "username"},
            {RememberPasswordRole, "rememberPassword"},
            {IsActiveRole, "isActive"}
        };
    }

    int RemoteListModel::count() const {
        return int(Remotes.size());
    }

    QVariantMap RemoteListModel::get(const QString &remoteId) const {
        for (const auto &remote : Remotes) {
            if (remote.Id != remoteId)
                continue;
            return {{QStringLiteral("remoteId"), remote.Id},
                    {QStringLiteral("name"), remote.Name},
                    {QStringLiteral("serverPath"), remote.ServerPath},
                    {QStringLiteral("username"), remote.Username},
                    {QStringLiteral("rememberPassword"), remote.RememberPassword},
                    {QStringLiteral("isActive"), remote.Id == ActiveId}};
        }
        return {};
    }

    void RemoteListModel::setRemotes(QList<RemoteInfo> remotes, const QString &activeId) {
        const int oldCount = int(Remotes.size());
        beginResetModel();
        Remotes = std::move(remotes);
        ActiveId = activeId;
        endResetModel();
        if (oldCount != int(Remotes.size()))
            emit countChanged();
    }
}
