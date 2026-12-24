import QtQml

// The answer to one request, given exactly once: begin() starts a request, then the first of accept(), decline() and withdraw()
// ends it and every later call is ignored. A new begin() always starts a new request, so an answer that comes late (e.g. from the
// closing animation of the previous dialog) can never answer the next one: the dialog decides at the click or close, not after the
// animation. The answers carry the fingerprint that was shown when the request began or was last replaced.
QtObject {
    id: answer

    /** A request waits for an answer. */
    property bool pending: false
    /** What the user is shown, and what an answer refers to. */
    property string fingerprint

    signal trusted(string fingerprint)
    signal declined(string fingerprint)

    /**
     * Starts a request, or replaces what a pending one shows.
     * @return true if a new request was started, false if a pending one was only updated.
     */
    function begin(shownFingerprint) {
        fingerprint = shownFingerprint
        if (pending)
            return false
        pending = true
        return true
    }

    function accept() {
        if (!pending)
            return
        pending = false
        trusted(fingerprint)
    }

    function decline() {
        if (!pending)
            return
        pending = false
        declined(fingerprint)
    }

    /** The request is gone (the remote changed): nobody is answered. */
    function withdraw() {
        pending = false
    }
}
