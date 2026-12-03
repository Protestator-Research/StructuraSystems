//
// Created by Moritz Herzog on 30.11.26.
//

#ifndef STRUCTURASYSTEMS_RECENTPROJECTSMODEL_H
#define STRUCTURASYSTEMS_RECENTPROJECTSMODEL_H

#include <memory>

#include <QAbstractListModel>
#include <QDateTime>
#include <QList>
#include <QSettings>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace StructuraSystems::Client {
    /**
     * The recently opened projects (folders, files and online projects), the most recent first. The list is kept in the
     * application settings (group RECENT) and written on every change. Entries are not checked against the file system when the
     * list is loaded (an unmounted drive must not make them vanish); AppController::openRecent() reports an entry whose folder
     * or file is gone and removes it. Invalid entries (unknown kind, no location, online without project id) and entries beyond
     * MaxEntries are dropped on load.
     */
    class RecentProjectsModel : public QAbstractListModel {
        Q_OBJECT
        QML_ELEMENT
        QML_UNCREATABLE("RecentProjectsModel instances are owned by AppController.")
        Q_PROPERTY(int count READ count NOTIFY countChanged)
    public:
        /** What an entry opens. The numeric values are used by the QML side (role kind). */
        enum Kind {
            Folder = 0,     ///< A folder with projects
            File = 1,       ///< A single project file
            Online = 2      ///< A project on the server
        };
        Q_ENUM(Kind)

        enum Roles {
            KindRole = Qt::UserRole + 1,
            TitleRole,
            /** The path (folder, file) or the server address (online project). */
            SubtitleRole,
            LastOpenedRole
        };
        Q_ENUM(Roles)

        /** One entry of the list. An entry without a location is invalid. */
        struct Entry {
            Kind EntryKind = Folder;
            QString Title;
            /** Absolute path for folders and files, the server address for online projects. */
            QString Location;
            /** Only for online projects. */
            QString ProjectId;
            QDateTime LastOpened;
        };

        /** The list never holds more entries, the oldest ones are dropped. */
        static constexpr int MaxEntries = 10;

        /**
         * @param settingsFile INI file the list is stored in; empty uses the normal settings of the application.
         */
        explicit RecentProjectsModel(QObject *parent = nullptr, const QString &settingsFile = QString());
        ~RecentProjectsModel() override = default;

        int rowCount(const QModelIndex &parent = QModelIndex()) const override;
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        [[nodiscard]] int count() const;
        /** @return the entry of the row, or an entry with an empty location if the row does not exist. */
        [[nodiscard]] Entry entryAt(int row) const;

        /**
         * Puts a project at the top of the list. An entry with the same identity (kind and path for folders and files; kind,
         * server and project id for online projects) is moved up and gets the new title and time, otherwise one is inserted.
         * @param location Path or server address, an empty one is ignored.
         * @param projectId Only for online projects.
         */
        void add(Kind kind, const QString &title, const QString &location, const QString &projectId = QString());
        /** Removes the entry with the identity, if there is one. */
        void removeEntry(Kind kind, const QString &location, const QString &projectId = QString());
        Q_INVOKABLE void remove(int row);
        Q_INVOKABLE void clear();

    signals:
        void countChanged();

    private:
        [[nodiscard]] int indexOfEntry(Kind kind, const QString &location, const QString &projectId) const;
        void load();
        void save();

        std::unique_ptr<QSettings> Settings;
        QList<Entry> Entries;
    };
}

#endif //STRUCTURASYSTEMS_RECENTPROJECTSMODEL_H
