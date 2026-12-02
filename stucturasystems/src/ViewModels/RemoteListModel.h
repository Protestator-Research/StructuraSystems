#ifndef STRUCTURASYSTEMS_REMOTELISTMODEL_H
#define STRUCTURASYSTEMS_REMOTELISTMODEL_H

#include <QAbstractListModel>
#include <QList>
#include <QString>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

namespace StructuraSystems::Client {
    /**
     * Plain data of one saved remote as shown in the lists. The password is never part of it.
     */
    struct RemoteInfo {
        QString Id;
        QString Name;
        QString ServerPath;
        QString Username;
        bool RememberPassword = true;
    };

    /**
     * The saved remotes in their stable order, one of them marked as the active one.
     */
    class RemoteListModel : public QAbstractListModel {
        Q_OBJECT
        QML_ELEMENT
        QML_UNCREATABLE("RemoteListModel instances are owned by SettingsController.")
        Q_PROPERTY(int count READ count NOTIFY countChanged)
    public:
        enum Roles {
            RemoteIdRole = Qt::UserRole + 1,
            NameRole,
            ServerPathRole,
            UsernameRole,
            RememberPasswordRole,
            /** True for the remote the application connects to. */
            IsActiveRole
        };
        Q_ENUM(Roles)

        explicit RemoteListModel(QObject *parent = nullptr);
        ~RemoteListModel() override = default;

        int rowCount(const QModelIndex &parent = QModelIndex()) const override;
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        [[nodiscard]] int count() const;

        /** The values of a remote (keys as the role names), an empty map if there is no remote with the id. */
        [[nodiscard]] Q_INVOKABLE QVariantMap get(const QString &remoteId) const;

        /** Replaces the content; activeId marks the active remote. */
        void setRemotes(QList<RemoteInfo> remotes, const QString &activeId);

    signals:
        void countChanged();

    private:
        QList<RemoteInfo> Remotes;
        QString ActiveId;
    };
}

#endif //STRUCTURASYSTEMS_REMOTELISTMODEL_H
