//
// Places of the parser problems in the text of a card, for the underlines in the code cards.
//

#ifndef STRUCTURASYSTEMS_PROBLEMMARKS_H
#define STRUCTURASYSTEMS_PROBLEMMARKS_H

#include <QList>
#include <QString>
#include <QVariantList>

#include "ProblemListModel.h"

namespace StructuraSystems::Client {
    /**
     * The ranges of the body to underline for the problems of one card, as list of {start, length, line, severity, message}.
     * The positions (UTF-16) and the line (starting at 1) refer to the normalized body (see normalizedBody), the message has
     * real line breaks. The parser only reports where a place starts: the word, the unrestricted name, the string or else the
     * single character there is marked. A place on whitespace or at the end of the text marks the last visible character
     * before it. Problems without a valid position and problems that are neither errors nor warnings have no mark.
     *
     * @param body the stored body, the one that was parsed: lines end at '\n' and columns count code points, as in ANTLR.
     */
    QVariantList computeProblemMarks(const QString &body, const QList<Problem> &problems);
}

#endif //STRUCTURASYSTEMS_PROBLEMMARKS_H
