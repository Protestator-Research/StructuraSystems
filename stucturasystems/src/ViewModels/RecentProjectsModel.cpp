//
// Created by Moritz Herzog on 30.11.26.
//

#include "RecentProjectsModel.h"

#include <QDir>

namespace StructuraSystems::Client {
    namespace {
        const auto RECENT_GROUP_NAME = QStringLiteral("RECENT");
        const auto RECENT_ARRAY_NAME = QStringLiteral("Projects");
        const auto KIND_ENTRY = QStringLiteral("Kind");
        const auto TITLE_ENTRY = QStringLiteral("Title");
        const auto LOCATION_ENTRY = QStringLiteral("Location");
        const auto PROJECT_ID_ENTRY = QStringLiteral("ProjectId");
        const auto LAST_OPENED_ENTRY = QStringLiteral("LastOpened");

        /** Paths are compared in their clean form, server addresses without surrounding whitespace and trailing slashes. */
        QString normalizedLocation(RecentProjectsModel::Kind kind, const QString &location) {
            if (kind == RecentProjectsModel::Online) {
                auto address = location.trimmed();
                while (address.endsWith(QLatin1Char('/')))
                    address.chop(1);
                return address;
            }
            return location.trimmed().isEmpty() ? QString() : QDir::cleanPath(location);
        }
    }

    RecentProjectsModel::RecentProjectsModel(QObject *parent, const QString &settingsFile) :
        QAbstractListModel(parent),
        Settings(settingsFile.isEmpty() ? std::make_unique<QSettings>()
                                        : std::make_unique<QSettings>(settingsFile, QSettings::IniFormat)) {
        load();
    }

    int RecentProjectsModel::rowCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return int(Entries.size());
    }

    QVariant RecentProjectsModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid() || index.row() < 0 || index.row() >= Entries.size())
            return {};

        const auto &entry = Entries.at(index.row());
        switch (role) {
            case Qt::DisplayRole:
            case TitleRole:
                return entry.Title;
            case KindRole:
                return int(entry.EntryKind);
            case SubtitleRole:
                return entry.Location;
            case LastOpenedRole:
                return entry.LastOpened;
            default:
                return {};
        }
    }

    QHash<int, QByteArray> RecentProjectsModel::roleNames() const {
        return {
            {KindRole, "kind"},
            {TitleRole, "title"},
            {SubtitleRole, "subtitle"},
            {LastOpenedRole, "lastOpened"}
        };
    }

    int RecentProjectsModel::count() const {
        return int(Entries.size());
    }

    RecentProjectsModel::Entry RecentProjectsModel::entryAt(int row) const {
        if (row < 0 || row >= Entries.size())
            return {};
        return Entries.at(row);
    }

    int RecentProjectsModel::indexOfEntry(Kind kind, const QString &location, const QString &projectId) const {
        const auto wanted = normalizedLocation(kind, location);
        for (int i = 0; i < Entries.size(); ++i) {
            const auto &entry = Entries.at(i);
            if (entry.EntryKind != kind)
                continue;
            const auto existing = normalizedLocation(kind, entry.Location);
            if (kind == Online) {
                if (existing.compare(wanted, Qt::CaseInsensitive) == 0 && entry.ProjectId == projectId)
                    return i;
            } else if (existing == wanted) {
                return i;
            }
        }
        return -1;
    }

    void RecentProjectsModel::add(Kind kind, const QString &title, const QString &location, const QString &projectId) {
        const auto normalized = normalizedLocation(kind, location);
        if (normalized.isEmpty())
            return;

        Entry entry;
        entry.EntryKind = kind;
        entry.Title = title.isEmpty() ? normalized : title;
        entry.Location = normalized;
        entry.ProjectId = kind == Online ? projectId : QString();
        entry.LastOpened = QDateTime::currentDateTime();

        const int oldCount = int(Entries.size());
        const int existing = indexOfEntry(kind, normalized, entry.ProjectId);
        if (existing >= 0) {
            if (existing > 0) {
                beginMoveRows(QModelIndex(), existing, existing, QModelIndex(), 0);
                Entries.move(existing, 0);
                endMoveRows();
            }
            Entries[0] = entry;
            emit dataChanged(index(0), index(0));
        } else {
            if (Entries.size() >= MaxEntries) {
                const int last = int(Entries.size()) - 1;
                beginRemoveRows(QModelIndex(), last, last);
                Entries.removeLast();
                endRemoveRows();
            }
            beginInsertRows(QModelIndex(), 0, 0);
            Entries.prepend(entry);
            endInsertRows();
        }
        save();
        if (oldCount != int(Entries.size()))
            emit countChanged();
    }

    void RecentProjectsModel::removeEntry(Kind kind, const QString &location, const QString &projectId) {
        remove(indexOfEntry(kind, location, kind == Online ? projectId : QString()));
    }

    void RecentProjectsModel::remove(int row) {
        if (row < 0 || row >= Entries.size())
            return;
        beginRemoveRows(QModelIndex(), row, row);
        Entries.removeAt(row);
        endRemoveRows();
        save();
        emit countChanged();
    }

    void RecentProjectsModel::clear() {
        if (Entries.isEmpty())
            return;
        beginResetModel();
        Entries.clear();
        endResetModel();
        save();
        emit countChanged();
    }

    void RecentProjectsModel::load() {
        QList<Entry> loaded;
        bool dropped = false;

        Settings->beginGroup(RECENT_GROUP_NAME);
        const int size = Settings->beginReadArray(RECENT_ARRAY_NAME);
        for (int i = 0; i < size; ++i) {
            Settings->setArrayIndex(i);
            bool kindIsNumber = false;
            const auto kindValue = Settings->value(KIND_ENTRY, -1).toInt(&kindIsNumber);
            if (!kindIsNumber || kindValue < Folder || kindValue > Online) {
                dropped = true;
                continue;
            }
            Entry entry;
            entry.EntryKind = Kind(kindValue);
            entry.Location = normalizedLocation(entry.EntryKind, Settings->value(LOCATION_ENTRY).toString());
            entry.Title = Settings->value(TITLE_ENTRY).toString();
            entry.ProjectId = Settings->value(PROJECT_ID_ENTRY).toString();
            entry.LastOpened = Settings->value(LAST_OPENED_ENTRY).toDateTime();
            if (entry.Location.isEmpty() || (entry.EntryKind == Online && entry.ProjectId.isEmpty())) {
                dropped = true;
                continue;
            }
            loaded.append(entry);
            if (loaded.size() >= MaxEntries) {
                // Entries beyond the cap are dropped (and the list is written back without them).
                dropped = dropped || i + 1 < size;
                break;
            }
        }
        Settings->endArray();
        Settings->endGroup();

        Entries = std::move(loaded);
        if (dropped)
            save();
    }

    void RecentProjectsModel::save() {
        // The old array is removed first, so that no entries of a longer list stay behind.
        Settings->remove(RECENT_GROUP_NAME);
        Settings->beginGroup(RECENT_GROUP_NAME);
        Settings->beginWriteArray(RECENT_ARRAY_NAME, int(Entries.size()));
        for (int i = 0; i < Entries.size(); ++i) {
            Settings->setArrayIndex(i);
            const auto &entry = Entries.at(i);
            Settings->setValue(KIND_ENTRY, int(entry.EntryKind));
            Settings->setValue(TITLE_ENTRY, entry.Title);
            Settings->setValue(LOCATION_ENTRY, entry.Location);
            Settings->setValue(PROJECT_ID_ENTRY, entry.ProjectId);
            Settings->setValue(LAST_OPENED_ENTRY, entry.LastOpened);
        }
        Settings->endArray();
        Settings->endGroup();
        Settings->sync();
    }
}
