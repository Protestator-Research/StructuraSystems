//---------------------------------------------------------
// Decisions about server certificates that do not need a window or a network: which fingerprint a connection gets, what a
// check result means for a login, and the data the certificate dialog shows.
//---------------------------------------------------------
#pragma once
//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <string>
#include <QString>
#include <QVariantMap>
#include <sysmlv2/service/online/ServerCertificate.h>

namespace StructuraSystems::Client {
    /**
     * True for an address whose scheme is https as libcurl reads it: "https:" followed by a slash (any case, leading white space
     * ignored; also "https:/host" and "https:///host"). Only for these a certificate is checked or accepted; "http://" and addresses
     * without a scheme behave as they always did.
     */
    bool isHttpsAddress(const std::string &serverAddress);

    /**
     * The fingerprint a connection to the server is made with: the stored (accepted) one in its canonical notation for an https
     * address, otherwise empty. A fingerprint together with an http address would make every request fail, and a malformed
     * stored value would accept nothing, so neither is passed on.
     * @param storedSha256 The fingerprint stored with the remote, may be empty.
     */
    std::string certificateFingerprintFor(const std::string &serverAddress, const std::string &storedSha256);

    /** What a login does after the certificate of the server was checked. */
    struct ConnectDecision {
        /** false: the user has to decide about the certificate first, nothing is sent to the server. */
        bool Proceed = true;
        /** The fingerprint for the connection (CommunicationService), empty for the normal verification. */
        std::string Fingerprint;
        /** The stored fingerprint is obsolete: the certificate is valid by the normal verification. */
        bool ForgetStored = false;
    };

    /**
     * Turns the result of checkServerCertificate into the next step of a login.
     * Trusted: go on without a fingerprint (the normal verification applies), a stored one is forgotten.
     * Accepted: go on with exactly the stored fingerprint. Untrusted: the user has to decide.
     * For an address that is not https nothing was checked and the login goes on as before.
     */
    ConnectDecision decideConnect(const std::string &serverAddress, const std::string &storedSha256,
                                  const SysMLv2::API::CertificateCheck &check);

    /**
     * The certificate the user is asked about, while the connection (or the saving of a remote) waits for the answer. Kept by
     * the AppController; the answer is only valid for the remote and address it was asked for.
     */
    struct PendingCertificate {
        std::string RemoteId;
        std::string ServerAddress;
        /** serverKey() of ServerAddress. */
        std::string ServerKey;
        /** The fingerprint that is shown, i.e. the one that is stored when the user accepts. */
        std::string Fingerprint;

        [[nodiscard]] bool empty() const { return Fingerprint.empty(); }
        /** True if the active remote is still the one that was asked for, with the same server (serverKey()). */
        [[nodiscard]] bool matches(const std::string &activeRemoteId, const std::string &activeServerKey) const {
            return !empty() && RemoteId == activeRemoteId && ServerKey == activeServerKey;
        }
    };

    /** A date of a certificate ("YYYY-MM-DDTHH:MM:SSZ", UTC) as readable text in the local time zone; the input if it cannot be read. */
    QString formatCertificateDate(const std::string &utcTimestamp);

    /**
     * The values the certificate dialog shows (all texts come from the server and are plain text): server, reason, changed,
     * subject, issuer, validFrom, validTo (readable), names (list), fingerprint, previousFingerprint (empty unless the
     * certificate changed).
     * @param previousSha256 The accepted fingerprint the certificate replaces (only used if check.Changed).
     */
    QVariantMap certificateDetails(const std::string &serverAddress, const SysMLv2::API::CertificateCheck &check,
                                   const std::string &previousSha256);
}
