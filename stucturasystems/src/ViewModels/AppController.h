//
// Created by Moritz Herzog on 07.10.26.
//

#ifndef STRUCTURASYSTEMS_APPCONTROLLER_H
#define STRUCTURASYSTEMS_APPCONTROLLER_H

#include <atomic>
#include <memory>
#include <mutex>
#include <vector>
#include <QFileInfo>
#include <QHash>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QThreadPool>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include "../Services/CertificatePolicy.h"

namespace SysMLv2::REST {
    class Project;
    class Commit;
}

namespace StructuraSystems::Client {
    class BranchListModel;
    class CommitHistoryModel;
    class CommunicationService;
    class DigitalTwinProjectModel;
    class DocumentModel;
    class DocumentWorkspace;
    class LibraryController;
    class LibraryWarmUpStatus;
    class LocalProjectTreeModel;
    class OpenDocumentsModel;
    class ProblemListModel;
    class ProjectItemModel;
    class RecentProjectsModel;
    class RemoteLibraries;
    class RemoteUsageModel;
    struct RemoteConnection;
    class SettingsController;

    /** A branch of an online project with its head commit, offered when a project usage is added. */
    struct UsageBranch {
        QString Id;
        QString Name;
        QString HeadCommitId;
    };

    /**
     * Central view model of the application (singleton in QML). Owns the settings, the backend connection, the project
     * lists and the opened documents. All backend communication runs asynchronously, results are applied on the GUI thread.
     * Errors and messages are reported by the notify signal, there is no dialog code in here.
     */
    class AppController : public QObject {
        Q_OBJECT
        QML_ELEMENT
        QML_SINGLETON
        Q_MOC_INCLUDE("BranchListModel.h")
        Q_MOC_INCLUDE("CommitHistoryModel.h")
        Q_MOC_INCLUDE("DigitalTwinProjectModel.h")
        Q_MOC_INCLUDE("DocumentModel.h")
        Q_MOC_INCLUDE("LibraryController.h")
        Q_MOC_INCLUDE("LibraryWarmUpStatus.h")
        Q_MOC_INCLUDE("LocalProjectTreeModel.h")
        Q_MOC_INCLUDE("OpenDocumentsModel.h")
        Q_MOC_INCLUDE("ProblemListModel.h")
        Q_MOC_INCLUDE("RecentProjectsModel.h")
        Q_MOC_INCLUDE("SettingsController.h")
        Q_MOC_INCLUDE("../Models/ItemModels/ProjectItemModel.h")
        Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
        /** The current document is an online document of the server the live connection goes to, so server actions work for it. */
        Q_PROPERTY(bool currentDocumentReachable READ currentDocumentReachable NOTIFY currentDocumentReachableChanged)
        Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
        Q_PROPERTY(QString statusText READ statusText NOTIFY statusTextChanged)
        /** The warm-up of the standard library (loading, progress 0..1 and text), shown in the status bar. */
        Q_PROPERTY(StructuraSystems::Client::LibraryWarmUpStatus *libraryWarmUp READ libraryWarmUp CONSTANT)
        Q_PROPERTY(StructuraSystems::Client::ProjectItemModel *localProjects READ localProjects CONSTANT)
        Q_PROPERTY(StructuraSystems::Client::LocalProjectTreeModel *localProjectTree READ localProjectTree CONSTANT)
        Q_PROPERTY(StructuraSystems::Client::ProjectItemModel *onlineProjects READ onlineProjects CONSTANT)
        Q_PROPERTY(StructuraSystems::Client::DigitalTwinProjectModel *digitalTwinProjects READ digitalTwinProjects CONSTANT)
        /** Whether the digital twin destination is offered: only in debug builds, release builds hide it. */
        Q_PROPERTY(bool digitalTwinsEnabled READ digitalTwinsEnabled CONSTANT)
        /** The recently opened folders, files and online projects, shown on the start page. */
        Q_PROPERTY(StructuraSystems::Client::RecentProjectsModel *recentProjects READ recentProjects CONSTANT)
        Q_PROPERTY(bool twinsLoading READ twinsLoading NOTIFY twinsLoadingChanged)
        Q_PROPERTY(StructuraSystems::Client::OpenDocumentsModel *documents READ documents CONSTANT)
        Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex NOTIFY currentIndexChanged)
        Q_PROPERTY(StructuraSystems::Client::DocumentModel *currentDocument READ currentDocument NOTIFY currentDocumentChanged)
        Q_PROPERTY(StructuraSystems::Client::ProblemListModel *problems READ problems CONSTANT)
        Q_PROPERTY(StructuraSystems::Client::BranchListModel *branches READ branches CONSTANT)
        Q_PROPERTY(StructuraSystems::Client::CommitHistoryModel *commitHistory READ commitHistory CONSTANT)
        Q_PROPERTY(bool historyLoading READ historyLoading NOTIFY historyLoadingChanged)
        Q_PROPERTY(StructuraSystems::Client::SettingsController *settings READ settings CONSTANT)
        /** The local libraries of the opened folder: levels, preferred sources and the list for the settings. */
        Q_PROPERTY(StructuraSystems::Client::LibraryController *libraries READ libraries CONSTANT)
        /** The project usages of the current online document (stored on the server) and the libraries they lead to. */
        Q_PROPERTY(StructuraSystems::Client::RemoteUsageModel *remoteUsages READ remoteUsages CONSTANT)
        /** True while the usages of the current document are read or changed. */
        Q_PROPERTY(bool remoteUsagesLoading READ remoteUsagesLoading NOTIFY remoteUsagesLoadingChanged)
        /** Branch names of the project picked for a new usage, see loadUsageBranches(). */
        Q_PROPERTY(QStringList usageBranchNames READ usageBranchNames NOTIFY usageBranchNamesChanged)
        /** The ids of the branches in usageBranchNames, in the same order. */
        Q_PROPERTY(QStringList usageBranchIds READ usageBranchIds NOTIFY usageBranchNamesChanged)
        /** Index of the default branch in usageBranchNames, -1 if there is none. */
        Q_PROPERTY(int usageDefaultBranchIndex READ usageDefaultBranchIndex NOTIFY usageBranchNamesChanged)
        /** True while the branches of the project picked for a new usage are loaded. */
        Q_PROPERTY(bool usageBranchesLoading READ usageBranchesLoading NOTIFY usageBranchesLoadingChanged)
    public:
        /** Whether an online project can be added as a usage to the current document, see usageState(). */
        enum class UsageState {
            Ready,          ///< It can be added
            NoDocument,     ///< Nothing is open
            NotOnline,      ///< The current document is a local one
            Self,           ///< It is the project of the current document
            Detached,       ///< The document shows an older commit
            Used,           ///< It is already used (see usageIdOf)
            Offline,        ///< Not connected
            Invalid         ///< The id is empty or no project of the list has it (any more)
        };
        Q_ENUM(UsageState)

        explicit AppController(QObject *parent = nullptr);
        ~AppController() override;

        [[nodiscard]] bool connected() const;
        [[nodiscard]] bool digitalTwinsEnabled() const;
        [[nodiscard]] bool currentDocumentReachable() const;
        [[nodiscard]] bool busy() const;
        [[nodiscard]] QString statusText() const;
        [[nodiscard]] LibraryWarmUpStatus *libraryWarmUp() const { return WarmUpStatus; }
        [[nodiscard]] ProjectItemModel *localProjects() const;
        [[nodiscard]] LocalProjectTreeModel *localProjectTree() const;
        [[nodiscard]] ProjectItemModel *onlineProjects() const;
        [[nodiscard]] DigitalTwinProjectModel *digitalTwinProjects() const;
        [[nodiscard]] RecentProjectsModel *recentProjects() const;
        /** True while the digital twins are loaded. Independent of busy, the twins are loaded in the background. */
        [[nodiscard]] bool twinsLoading() const;
        [[nodiscard]] OpenDocumentsModel *documents() const;
        [[nodiscard]] int currentIndex() const;
        void setCurrentIndex(int index);
        [[nodiscard]] DocumentModel *currentDocument() const;
        [[nodiscard]] ProblemListModel *problems() const;
        /** Branches of the project of the current online document, empty for local documents. */
        [[nodiscard]] BranchListModel *branches() const;
        /** Commits of the project of the current online document, empty for local documents. */
        [[nodiscard]] CommitHistoryModel *commitHistory() const;
        /** True while branches and commits are loaded. Independent of busy, the history is loaded in the background. */
        [[nodiscard]] bool historyLoading() const;
        [[nodiscard]] SettingsController *settings() const;
        [[nodiscard]] LibraryController *libraries() const;
        [[nodiscard]] RemoteUsageModel *remoteUsages() const;
        [[nodiscard]] bool remoteUsagesLoading() const;
        [[nodiscard]] QStringList usageBranchNames() const;
        [[nodiscard]] QStringList usageBranchIds() const;
        [[nodiscard]] int usageDefaultBranchIndex() const;
        [[nodiscard]] bool usageBranchesLoading() const;

        /** Loads the projects of a folder into the local project list. Also becomes the working directory. */
        Q_INVOKABLE void openFolder(const QUrl &folder);
        /** Adds single files to the local project list and opens them. */
        Q_INVOKABLE void openFiles(const QList<QUrl> &files);
        Q_INVOKABLE void openLocalProject(int row);
        Q_INVOKABLE void openOnlineProject(int row);
        /**
         * Opens an entry of recentProjects: a folder is loaded, a file is opened as local project, an online project is opened
         * (the connection to the configured server is made first if needed). Entries that cannot be opened any more are
         * reported and, if they are gone for good, removed from the list.
         * @param row Row of recentProjects.
         */
        Q_INVOKABLE void openRecent(int row);
        /**
         * Opens the built-in Quickstart (":/docs/Quickstart.md", or ":/docs/QuickstartRelease.md" without digital twins, i.e.
         * in release builds) as a read-only document in a tab; if it is open already, its
         * tab is shown. The document is not a local project: it is not listed, not saved, not uploaded and not recorded as
         * a recent project.
         */
        Q_INVOKABLE void openQuickstart();
        Q_INVOKABLE void closeDocument(int index);
        /** @return true if the local project of the given row of localProjects is open as a document. */
        [[nodiscard]] Q_INVOKABLE bool isLocalProjectOpen(int row) const;
        /** @return true if the online project of the given row of onlineProjects is open as a document. */
        [[nodiscard]] Q_INVOKABLE bool isOnlineProjectOpen(int row) const;

        Q_INVOKABLE void connectToBackend();
        /**
         * Connects to the backend without any notification if the settings allow it (see SettingsController::autoConnect()),
         * the server, the user name and the password are known and no earlier automatic attempt failed.
         * If another operation is running the attempt is repeated afterwards (autoConnectRetryRequested()).
         */
        Q_INVOKABLE void autoConnectToBackend();
        /** Allows automatic connection attempts again after a failed one; called when the settings dialog is accepted. */
        Q_INVOKABLE void resetAutoConnectFailure();
        Q_INVOKABLE void disconnectFromBackend();
        /**
         * The user trusts the certificate that certificateRequested() showed: it is stored with the remote (its fingerprint) and the
         * connection is made again, now with exactly this certificate (if the server has meanwhile another one, the user is asked
         * again). Does nothing but notify if the remote, its server address or the connection state changed meanwhile.
         * @param fingerprint The fingerprint that the user was shown. An answer for another certificate than the pending one (an old
         *        dialog) is ignored, so what is accepted is always what was shown.
         */
        Q_INVOKABLE void acceptCertificate(const QString &fingerprint);
        /** The user does not trust the certificate (or closed the dialog): nothing is stored, a recent project that waited is forgotten. No-op if nothing is pending or @p fingerprint is not the pending one. */
        Q_INVOKABLE void rejectCertificate(const QString &fingerprint);
        /**
         * Checks the certificate of a server asynchronously, for the dialog of a remote, before the remote is saved. Only a TLS
         * handshake takes place, no credentials are sent. The answer is remoteCertificateChecked() with the returned id.
         * @return The id of the request, 0 if there is nothing to check (not an https address): the caller goes on at once.
         */
        Q_INVOKABLE int checkRemoteCertificate(const QString &serverAddress);
        /** Drops the answer of a running check of checkRemoteCertificate() (the dialog was closed or its input changed) and aborts it. */
        Q_INVOKABLE void cancelRemoteCertificateCheck();
        /**
         * Makes another saved remote the active one. A live connection is closed and the new remote is connected right away;
         * if there was none, it is only connected if the settings allow an automatic connection. Refused while an operation runs.
         */
        Q_INVOKABLE void selectRemote(const QString &id);
        /** Removes a saved remote. Refused for the remote of the live connection. @return true if it was removed. */
        Q_INVOKABLE bool removeRemote(const QString &id);
        Q_INVOKABLE void refreshOnlineProjects();
        /** Reloads the digital twins of the online projects in the background, without blocking other operations. */
        Q_INVOKABLE void refreshDigitalTwins();
        /** Opens the project of a row of digitalTwinProjects. */
        Q_INVOKABLE void openDigitalTwinProject(int row);

        Q_INVOKABLE void saveCurrent();
        /** @return true if any open document has unsaved changes. */
        [[nodiscard]] Q_INVOKABLE bool hasUnsavedChanges() const;
        /** @return true if any open local document has unsaved changes (those can be saved without a commit). */
        [[nodiscard]] Q_INVOKABLE bool hasUnsavedLocalChanges() const;
        /** Saves all modified local documents. Online documents are skipped (they need a commit).
         *  @return true if every attempted save succeeded. */
        Q_INVOKABLE bool saveAllLocal();
        Q_INVOKABLE void parseCurrent();
        /**
         * Reads the project usages of the current online document: from the cache, and, if connected, from the server (with the
         * libraries they lead to, which are cached then). The server is not asked while another download runs.
         * @param askServer false reads the cache only (used on a tab switch, where nothing remote is needed yet).
         */
        Q_INVOKABLE void refreshRemoteUsages(bool askServer = true);
        /** Loads the branches (and their heads) of an online project, for addRemoteUsage(). The result is usageBranchNames. */
        Q_INVOKABLE void loadUsageBranches(const QString &projectId);
        /**
         * Whether the online project can be added as a usage to the current document. The project is given by its id (the rows of
         * the list can change while a menu or dialog is open).
         */
        [[nodiscard]] Q_INVOKABLE StructuraSystems::Client::AppController::UsageState usageState(const QString &projectId) const;
        /** The id of the usage of the project in the current document, empty if it is not used. */
        [[nodiscard]] Q_INVOKABLE QString usageIdOf(const QString &projectId) const;
        /**
         * Adds a usage of the head of a branch of another online project to the current document: a new commit on the branch of
         * the document that holds a ProjectUsage. The commit contains nothing else, unsaved changes of the document stay.
         * @param projectId Id of the used project.
         * @param branchId Id of the branch (one of usageBranchIds) whose head is pinned.
         * @return true if the commit was started (the end is reported by the notifications and by busy); false if the request was
         *         refused, with a notification that says why.
         */
        Q_INVOKABLE bool addRemoteUsage(const QString &projectId, const QString &branchId);
        /** Removes a usage (a new commit that deletes the ProjectUsage). */
        Q_INVOKABLE void removeRemoteUsage(const QString &usageId);
        /** Replaces a usage by one of the head of the default branch of the used project (one commit). */
        Q_INVOKABLE void updateRemoteUsage(const QString &usageId);
        Q_INVOKABLE void commitCurrent(const QString &message);
        Q_INVOKABLE void uploadCurrent();

        /** Reloads the branches and the commits of the current online document in the background, without blocking other operations. */
        Q_INVOKABLE void refreshHistory();
        /**
         * Replaces the content of the current online document by the head commit of the given branch and makes it the
         * branch of the document. Unsaved changes are discarded, the QML side has to ask first.
         */
        Q_INVOKABLE void switchBranch(const QString &branchId);
        /**
         * Replaces the content of the current online document by the elements of the given commit. If it is not the
         * head of the branch of the document, the document becomes detached (read-only). Unsaved changes are discarded.
         */
        Q_INVOKABLE void checkoutCommit(const QString &commitId);
        /**
         * Creates a branch on the server, whose head is the given commit.
         * @param name Name of the branch, surrounding whitespace is removed. Must be unique in the project (case-insensitive).
         * @param fromCommitId Commit that becomes the head of the branch, empty for the commit loaded in the current document.
         * @param switchToBranch Makes the new branch the branch of the current document, which ends the detached state.
         *        Unsaved changes are kept if the commit is the loaded one, they are discarded if another commit is loaded.
         */
        Q_INVOKABLE void createBranch(const QString &name, const QString &fromCommitId, bool switchToBranch);
        /** @return true if the name (trimmed) can be used for a new branch: not empty, no control characters, not used yet. */
        [[nodiscard]] Q_INVOKABLE bool branchNameAvailable(const QString &name) const;
        /** Loads the head of the branch of the current document again and ends the detached state. */
        Q_INVOKABLE void returnToBranchHead();

        Q_INVOKABLE void createLocalProject(const QString &name, const QString &description);
        /** @param visibility "Private", "Internal" or "Public" */
        Q_INVOKABLE void createOnlineProject(const QString &name, const QString &description, const QString &visibility);
        /** Creates a digital twin on the server, that references the current commit of the current online document. */
        Q_INVOKABLE void createDigitalTwin(const QString &name);

        /**
         * Moves the file of a local project to the recycle bin and removes the project from the list. If that worked, an
         * open document of the project is closed, unsaved changes are lost, the QML side has to ask first. If the file
         * cannot be moved, nothing changes and the document stays open.
         * @param row Row of localProjects.
         * @param expectedName Name of the project the user confirmed. Nothing is deleted if the project at the row has
         *        another name, because the list changed in the meantime.
         */
        Q_INVOKABLE void deleteLocalProject(int row, const QString &expectedName);
        /**
         * Deletes a project on the server for all users. This cannot be undone, the QML side has to ask first.
         * An open document of the project is closed.
         * @param row Row of onlineProjects.
         * @param expectedName Name of the project the user confirmed. Nothing is deleted if the project at the row has
         *        another name, because the list changed in the meantime.
         */
        Q_INVOKABLE void deleteOnlineProject(int row, const QString &expectedName);

        /**
         * Sets the window icon of the application (window, task bar), called by the UI whenever the theme changes.
         * @param dark Whether the dark variant of the icon is used (it is meant for a dark theme).
         */
        Q_INVOKABLE void setWindowIconDark(bool dark);

    signals:
        void connectedChanged();
        void currentDocumentReachableChanged();
        void busyChanged();
        /** An automatic connection attempt was postponed because of Busy; the UI should call autoConnectToBackend() again if still appropriate. */
        void autoConnectRetryRequested();
        /**
         * A connection that the user started (Connect, a recent project, a remote switch) found a certificate that is not valid and
         * not accepted. Nothing was sent to the server. The UI shows it and answers with acceptCertificate() or rejectCertificate().
         * @param details server, reason, changed, subject, issuer, validFrom, validTo, names, fingerprint, previousFingerprint (see
         *        certificateDetails()). All texts are plain text from the server.
         */
        void certificateRequested(const QVariantMap &details);
        /** The remote or its address changed while the certificate was shown: the UI closes the dialog (the request is gone). */
        void certificateRequestWithdrawn();
        /**
         * Answer of checkRemoteCertificate().
         * @param requestId The id that was returned.
         * @param outcome 0 = the server needs no decision (valid certificate), 1 = the certificate is not valid and has to be
         *        accepted (details), 2 = the server could not be checked (not reachable, proxy, ...): the remote is saved as before.
         * @param details As certificateRequested(), empty unless outcome is 1.
         */
        void remoteCertificateChecked(int requestId, int outcome, const QVariantMap &details);
        void twinsLoadingChanged();
        void historyLoadingChanged();
        void remoteUsagesLoadingChanged();
        void usageBranchNamesChanged();
        void usageBranchesLoadingChanged();
        void statusTextChanged();
        void currentIndexChanged();
        void currentDocumentChanged();
        /**
         * @param level 0 = info, 1 = success, 2 = warning, 3 = error
         * @param message short text for the user
         * @param details optional technical details (e.g. the exception text), may be empty
         */
        void notify(int level, const QString &message, const QString &details);

    private:
        template<typename Result, typename Work, typename Done>
        bool runAsync(const QString &description, Work work, Done done);
        /** As above, @p failed is called (after the notification) if the work failed; @p done is not called then. */
        template<typename Result, typename Work, typename Done, typename Failed>
        bool runAsync(const QString &description, Work work, Done done, Failed failed);

        void setBusy(bool busy);
        /** The user has to decide about the certificate of the server of the connection that was just tried (see startConnect). */
        void onCertificateUntrusted(bool automatic, const std::string &remoteId, const QString &remoteName, const std::string &serverAddress,
                                    const std::string &storedCertificate, const SysMLv2::API::CertificateCheck &check);
        /** Forgets the pending certificate and the recent project that waited for it; @p notifyUi closes the dialog. */
        void clearPendingCertificate(bool notifyUi);
        /** Starts the connection; @p automatic suppresses the success notification. A failure blocks further automatic attempts. */
        void startConnect(bool automatic);
        void setConnected(bool connected);
        void setTwinsLoading(bool loading);
        void setHistoryLoading(bool loading);
        void setStatusText(const QString &text);
        void emitNotify(int level, const QString &message, const QString &details = QString());

        void loadFolder(const QString &folder);
        /**
         * Loads a file as local project.
         * @param name Project name, the path relative to folder (for example "sub/model.sysml").
         * @param folder Folder the name is relative to.
         */
        void loadFile(const QString &filePath, const QString &folder, const QString &name);
        void openLocalProjectByName(const QString &name);
        /**
         * The name under which loadFolder() listed a file of the loaded folder (its path relative to the folder, for example "sub/a.md").
         * @return The name, or an empty string if no folder is loaded, the file lies outside of it, or no project of that name is listed
         *         (for example a file created after the folder was loaded).
         */
        QString listedNameInLoadedFolder(const QFileInfo &info) const;
        /**
         * Opens the online project of a recent entry from the list of the online projects (which has to be loaded).
         * @param serverAddress Server of the entry, used to remove it if the project does not exist any more.
         */
        void openRecentOnlineProject(const QString &projectId, const QString &serverAddress);
        void openDocument(const QString &key, DocumentModel *document);
        /**
         * Parses a document. @param automatic true for the run that follows a download of project usages or a stale result (no
         * message if busy). @param restart true for the one run that repeats a parse whose result was stale; if that is stale too,
         * the user is asked to parse again instead of starting another run.
         * @return true if the run was started.
         */
        bool parseDocument(DocumentModel *document, bool automatic, bool restart = false);
        /** Downloads the libraries of the project usages of the document in the background (no Busy), then parses it again. */
        void startRemoteDownload(DocumentModel *document);
        void setRemoteUsagesLoading(bool loading);
        /** Every server has its own cache of libraries: <AppData>/libraries/<hash of the server address>/. */
        void updateRemoteCacheDirectory(const QString &serverAddress);
        /** The current online document that usages can be changed on, and the branch of the commit. @return false (with a message) if not. */
        bool usageContext(DocumentModel *&document, QString &branchId);
        void finishUsageChange(const QPointer<DocumentModel> &document, const std::shared_ptr<SysMLv2::REST::Commit> &commit, const QString &message);
        /** The workspace for a document that is parsed for the first time: the spare one (see prepareSpareWorkspace), or a new one. */
        std::shared_ptr<DocumentWorkspace> takeWorkspace();
        /**
         * Starts loading the standard library into a spare workspace, so that the first parser run of the next document does not
         * wait for it. At most one spare exists; it is started when the application starts (with @p reportProgress, so that the status bar
         * shows the loading) and when a document is opened (silently: the progress is only shown for a warm-up that a document waits for,
         * see takeWorkspace()).
         * @param reportProgress show the steps of the warm-up in the status bar (LibraryWarmUpStatus)
         */
        void prepareSpareWorkspace(bool reportProgress = false);
        /** Recycles the workspace of a closed document in the background; it becomes the spare one if there is none. */
        void recycleWorkspace(std::shared_ptr<DocumentWorkspace> workspace);
        void updateCurrentDocument(int newIndex);
        void refreshProblems();
        void populateOnlineProjects(const std::vector<std::shared_ptr<SysMLv2::REST::Project>> &projects);
        void loadDigitalTwins(const std::vector<std::shared_ptr<SysMLv2::REST::Project>> &projects);
        void cancelDigitalTwinLoading();
        void loadHistory();
        void clearHistory();
        void updateHistoryContext();
        void openWorkingDirectoryIfPresent();
        void onSettingsSaved();
        bool requireConnection();
        /**
         * requireConnection() and, for an online document, the check that it comes from the server of the live connection;
         * both refusals notify the user.
         */
        bool requireConnectionFor(DocumentModel *document);
        /** The document is online and comes from the server of the live connection (no notification). */
        [[nodiscard]] bool documentReachable(const DocumentModel *document) const;
        void updateReachability();
        void onRemotesChanged();

        SettingsController *Settings;
        std::shared_ptr<CommunicationService> BackendConnection;
        ProjectItemModel *LocalProjects;
        LocalProjectTreeModel *LocalProjectTree;
        LibraryController *Libraries;
        /** Name resolution state with the standard library already loaded, for the next document that is opened. */
        std::shared_ptr<DocumentWorkspace> SpareWorkspace;   ///< Guarded by SpareMutex
        /** Whether the warm-up of SpareWorkspace reports to the status bar (read by its thread; set when a document takes a workspace that is not warm). Guarded by SpareMutex. */
        std::shared_ptr<std::atomic<bool>> SpareReports;
        /** Shown in the status bar while the standard library loads; a child of this object, which outlives the warm-up threads (see ~AppController). */
        LibraryWarmUpStatus *WarmUpStatus = nullptr;
        std::mutex SpareMutex;
        /** The libraries of the project usages on the server, with their cache; filled by background downloads. */
        std::shared_ptr<RemoteLibraries> RemoteCache;
        std::shared_ptr<RemoteConnection> RemoteConnectionHolder;
        RemoteUsageModel *RemoteUsages = nullptr;
        /**
         * Key of the cache directory in use, and key of the server the live connection goes to (empty if not connected). Downloads
         * only happen if they are the same: content of one server never lands in the cache of another.
         */
        QString CacheKey;
        QString ConnectedKey;
        /** Address of the server the live connection goes to (empty if not connected); recent online entries are recorded under it. */
        QString ConnectedServer;
        /** True until the first connection: then the cache follows the address in the settings, afterwards the address that was connected. */
        bool CacheFollowsSettings = true;
        bool LastReachable = false;
        bool RemoteBusy = false;               ///< A download or a refresh of the usages uses the connection of RemoteConnectionHolder
        bool RemoteUsagesLoading = false;
        quint64 RemoteUsageGeneration = 0;
        QSet<QString> RemoteAttempted;         ///< "<project>@<commit>" whose usages were downloaded automatically (not again until the next explicit parse)
        QList<UsageBranch> UsageBranches;
        quint64 UsageBranchGeneration = 0;
        int UsageDefaultBranch = -1;
        bool UsageBranchesLoading = false;
        /** One thread for the standard library warm-ups and the recycling, so that they neither pile up nor delay runAsync. */
        QThreadPool WorkspacePool;
        /** One thread for the downloads of project usages (they can take a while and are cancelled when the application quits). */
        QThreadPool RemotePool;
        ProjectItemModel *OnlineProjects;
        DigitalTwinProjectModel *DigitalTwinProjects;
        OpenDocumentsModel *Documents;
        ProblemListModel *Problems;
        BranchListModel *Branches;
        CommitHistoryModel *CommitHistory;
        RecentProjectsModel *RecentProjects;
        /**
         * Online project (and its server) that openRecent() opens as soon as the connection it started is established.
         * Cleared in every outcome of that connection attempt (see connectToBackend()).
         */
        QString PendingRecentProjectId;
        QString PendingRecentServer;

        int CurrentIndex = -1;
        QPointer<DocumentModel> CurrentDocument;
        bool Connected = false;
        bool Busy = false;
        /** An automatic connection attempt was refused because of Busy and is repeated when Busy ends. */
        bool AutoConnectPending = false;
        /** The last connection attempt failed; no automatic attempt until the settings dialog is accepted or a connect succeeds. */
        bool AutoConnectFailed = false;
        /** The certificate the user is asked about (empty if none), see acceptCertificate(). */
        PendingCertificate PendingCert;
        /** Set when the application quits: the check of a certificate that runs in the background stops. */
        std::shared_ptr<std::atomic<bool>> ShutdownFlag = std::make_shared<std::atomic<bool>>(false);
        /** The check of checkRemoteCertificate() that is running (its id and its abort flag), id 0 if none. */
        int RemoteCheckId = 0;
        int RemoteCheckCounter = 0;
        std::shared_ptr<std::atomic<bool>> RemoteCheckCancel;
        /** The checks of the remote dialog; ~AppController waits for it (they only touch their own data and stop when cancelled). */
        QThreadPool CheckPool;
        bool TwinsLoading = false;
        /** Incremented for every twin load; results of an outdated load are dropped. */
        quint64 TwinLoadGeneration = 0;
        bool HistoryLoading = false;
        /** Incremented for every history load; results of an outdated load are dropped. */
        quint64 HistoryGeneration = 0;
        /** Project whose history is shown in the models. */
        QString HistoryProjectId;
        QString StatusText;
        QString LoadedFolder;
        QHash<QString, QString> LocalFolders;
    };
}

#endif //STRUCTURASYSTEMS_APPCONTROLLER_H
