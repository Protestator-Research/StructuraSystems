//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <algorithm>
#include <cctype>
#include <QDateTime>
#include <QLocale>
#include <QStringList>

//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include "CertificatePolicy.h"

namespace StructuraSystems::Client {
    bool isHttpsAddress(const std::string &serverAddress) {
        const auto first = serverAddress.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            return false;
        // The way libcurl reads a scheme: "https:" followed by at least one slash ("https:/host" and "https:///host" are https too).
        constexpr char Scheme[] = "https:/";
        constexpr size_t Length = sizeof(Scheme) - 1;
        if (serverAddress.size() - first < Length)
            return false;
        return std::equal(Scheme, Scheme + Length, serverAddress.begin() + static_cast<std::ptrdiff_t>(first),
                          [](char expected, char actual) { return expected == std::tolower(static_cast<unsigned char>(actual)); });
    }

    std::string certificateFingerprintFor(const std::string &serverAddress, const std::string &storedSha256) {
        if (storedSha256.empty() || !isHttpsAddress(serverAddress))
            return {};
        return SysMLv2::API::normalizeCertificateFingerprint(storedSha256);
    }

    ConnectDecision decideConnect(const std::string &serverAddress, const std::string &storedSha256,
                                  const SysMLv2::API::CertificateCheck &check) {
        ConnectDecision decision;
        if (!isHttpsAddress(serverAddress))
            return decision;
        switch (check.Trust) {
            case SysMLv2::API::CertificateTrust::Trusted:
                decision.ForgetStored = !storedSha256.empty();
                return decision;
            case SysMLv2::API::CertificateTrust::Accepted:
                decision.Fingerprint = certificateFingerprintFor(serverAddress, storedSha256);
                // Accepted means the stored fingerprint matched; an empty one cannot be, so it is no reason to go on.
                decision.Proceed = !decision.Fingerprint.empty();
                return decision;
            case SysMLv2::API::CertificateTrust::Untrusted:
                break;
        }
        decision.Proceed = false;
        return decision;
    }

    QString formatCertificateDate(const std::string &utcTimestamp) {
        const auto text = QString::fromStdString(utcTimestamp);
        const auto date = QDateTime::fromString(text, Qt::ISODate);
        if (!date.isValid())
            return text;
        return QLocale::system().toString(date.toLocalTime(), QLocale::LongFormat);
    }

    QVariantMap certificateDetails(const std::string &serverAddress, const SysMLv2::API::CertificateCheck &check,
                                   const std::string &previousSha256) {
        const auto &certificate = check.Certificate;
        QStringList names;
        for (const auto &name : certificate.AlternativeNames)
            names << QString::fromStdString(name);

        QVariantMap details;
        details.insert(QStringLiteral("server"), QString::fromStdString(serverAddress));
        details.insert(QStringLiteral("reason"), QString::fromStdString(certificate.Problem));
        details.insert(QStringLiteral("changed"), check.Changed);
        details.insert(QStringLiteral("subject"), QString::fromStdString(certificate.Subject));
        details.insert(QStringLiteral("issuer"), QString::fromStdString(certificate.Issuer));
        details.insert(QStringLiteral("validFrom"), formatCertificateDate(certificate.ValidFrom));
        details.insert(QStringLiteral("validTo"), formatCertificateDate(certificate.ValidTo));
        details.insert(QStringLiteral("names"), names);
        details.insert(QStringLiteral("fingerprint"), QString::fromStdString(certificate.Sha256));
        // A malformed stored value is shown as it is.
        const auto previous = SysMLv2::API::normalizeCertificateFingerprint(previousSha256);
        details.insert(QStringLiteral("previousFingerprint"),
                       check.Changed ? QString::fromStdString(previous.empty() ? previousSha256 : previous) : QString());
        return details;
    }
}
