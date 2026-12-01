#ifndef STRUCTURASYSTEMS_SERVERKEY_H
#define STRUCTURASYSTEMS_SERVERKEY_H

#include <QByteArray>
#include <QChar>
#include <QCryptographicHash>
#include <QString>

namespace StructuraSystems::Client {
    /**
     * Identity of a backend server: the address trimmed, in lower case and without trailing slashes, hashed to 16 hex
     * characters. Two spellings of the same address give the same key.
     */
    inline QString serverKey(const QString &serverAddress) {
        auto address = serverAddress.trimmed().toLower();
        while (address.endsWith(QLatin1Char('/')))
            address.chop(1);
        return QString::fromLatin1(QCryptographicHash::hash(address.toUtf8(), QCryptographicHash::Sha1).toHex().left(16));
    }
}

#endif //STRUCTURASYSTEMS_SERVERKEY_H
