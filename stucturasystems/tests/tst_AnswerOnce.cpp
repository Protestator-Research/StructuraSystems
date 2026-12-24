//
// AnswerOnce.qml: the answer to a request is given exactly once, a new request is never answered by what belongs to the old one.
// (The dialog that uses it decides when the user clicks or closes, not after the closing animation.)
//

#include <QQmlComponent>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QtTest>

class AnswerOnceTests : public QObject {
    Q_OBJECT

    QQmlEngine Engine;
    std::unique_ptr<QObject> Answer;

    void begin(const QString &fingerprint, bool expectStarted) {
        QVariant started;
        QVERIFY(QMetaObject::invokeMethod(Answer.get(), "begin", Q_RETURN_ARG(QVariant, started), Q_ARG(QVariant, fingerprint)));
        QCOMPARE(started.toBool(), expectStarted);
    }
    void call(const char *name) { QVERIFY(QMetaObject::invokeMethod(Answer.get(), name)); }

private slots:
    void init() {
        QQmlComponent component(&Engine, QUrl::fromLocalFile(QStringLiteral(ANSWER_ONCE_QML)));
        QVERIFY2(component.status() == QQmlComponent::Ready, qPrintable(component.errorString()));
        Answer.reset(component.create());
        QVERIFY(Answer);
    }

    void oneAnswerPerRequest() {
        QSignalSpy trusted(Answer.get(), SIGNAL(trusted(QString)));
        QSignalSpy declined(Answer.get(), SIGNAL(declined(QString)));
        begin("AA", true);
        call("accept");
        call("accept");
        call("decline"); // e.g. the close that follows the accept
        QCOMPARE(trusted.count(), 1);
        QCOMPARE(trusted.first().first().toString(), QStringLiteral("AA"));
        QCOMPARE(declined.count(), 0);
        QVERIFY(!Answer->property("pending").toBool());
    }

    void escapeIsDeclinedOnce() {
        QSignalSpy trusted(Answer.get(), SIGNAL(trusted(QString)));
        QSignalSpy declined(Answer.get(), SIGNAL(declined(QString)));
        begin("AA", true);
        call("decline"); // Escape / Cancel
        call("decline"); // reject() followed by the hide of the popup
        QCOMPARE(declined.count(), 1);
        QCOMPARE(trusted.count(), 0);
    }

    void reopenWhileTheOldDialogIsClosingStartsANewRequest() {
        QSignalSpy trusted(Answer.get(), SIGNAL(trusted(QString)));
        QSignalSpy declined(Answer.get(), SIGNAL(declined(QString)));
        begin("AA", true);
        call("accept"); // the dialog is now in its closing animation
        begin("BB", true); // a new request: it starts a new, unanswered request
        QVERIFY(Answer->property("pending").toBool());
        call("decline"); // a late close of the old dialog would decline the new one: it must be the user's decision only
        QCOMPARE(trusted.count(), 1);
        QCOMPARE(declined.count(), 1);
        QCOMPARE(declined.first().first().toString(), QStringLiteral("BB"));
    }

    void newDataForAPendingRequestIsWhatAnAnswerRefersTo() {
        QSignalSpy trusted(Answer.get(), SIGNAL(trusted(QString)));
        begin("AA", true);
        begin("BB", false); // replaced while open: still one request
        call("accept");
        QCOMPARE(trusted.count(), 1);
        QCOMPARE(trusted.first().first().toString(), QStringLiteral("BB"));
    }

    void withdrawGivesNoAnswer() {
        QSignalSpy trusted(Answer.get(), SIGNAL(trusted(QString)));
        QSignalSpy declined(Answer.get(), SIGNAL(declined(QString)));
        begin("AA", true);
        call("withdraw");
        call("decline"); // the hide that follows the withdrawal
        call("accept");
        QCOMPARE(trusted.count() + declined.count(), 0);
        begin("CC", true); // and a new request works as usual
        call("accept");
        QCOMPARE(trusted.count(), 1);
    }
};

QTEST_MAIN(AnswerOnceTests)
#include "tst_AnswerOnce.moc"
