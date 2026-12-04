//
// Created by Moritz Herzog on 07.10.26.
//

#ifndef STRUCTURASYSTEMS_OPENDOCUMENTSMODEL_H
#define STRUCTURASYSTEMS_OPENDOCUMENTSMODEL_H

#include <QAbstractListModel>
#include <QList>
#include <QtGlobal>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace StructuraSystems::Client {
    class DocumentModel;

    /**
     * List of the currently opened documents (tabs). Owns the DocumentModels.
     */
    class OpenDocumentsModel : public QAbstractListModel {
        Q_OBJECT
        QML_ELEMENT
        QML_UNCREATABLE("OpenDocumentsModel instances are owned by AppController.")
        Q_PROPERTY(int count READ count NOTIFY countChanged)
    public:
        enum Roles {
            TitleRole = Qt::UserRole + 1,
            ModifiedRole,
            DocumentRole,
            LastUsedRole
        };
        Q_ENUM(Roles)

        explicit OpenDocumentsModel(QObject *parent = nullptr);
        ~OpenDocumentsModel() override = default;

        int rowCount(const QModelIndex &parent = QModelIndex()) const override;
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
        QHash<int, QByteArray> roleNames() const override;

        [[nodiscard]] int count() const;

        /** Takes ownership of the document. @return the index of the new entry. */
        int append(const QString &key, DocumentModel *document);
        /** Removes and deletes the document. */
        void remove(int index);
        [[nodiscard]] int indexOfKey(const QString &key) const;
        [[nodiscard]] Q_INVOKABLE StructuraSystems::Client::DocumentModel *at(int index) const;
        /** @return the index of the document or -1 if it is not open. */
        Q_INVOKABLE int indexOfDocument(StructuraSystems::Client::DocumentModel *document) const;
        /** Marks the entry as the most recently used one (the order of the entries does not change). */
        Q_INVOKABLE void touch(int index);

    signals:
        void countChanged();

    private:
        struct Entry {
            QString Key;
            DocumentModel *Document = nullptr;
            quint64 LastUsed = 0;
        };

        void documentChanged(DocumentModel *document);

        QList<Entry> Entries;
        quint64 UseCounter = 0;
    };
}

#endif //STRUCTURASYSTEMS_OPENDOCUMENTSMODEL_H
