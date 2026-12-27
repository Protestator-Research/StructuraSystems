/**
 * Preparation of the diagram text before it is read by the lexer. Everything that is removed is replaced by blanks, so
 * that all lines and columns stay the ones of the original text.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_PREPROCESSOR_H
#define STRUCTURASYSTEMS_MERMAID_PREPROCESSOR_H

#include "mermaid/Problem.h"

#include <string>
#include <string_view>
#include <vector>

namespace StructuraSystems::Mermaid {
    struct PreprocessedText {
        std::u32string Text;            ///< Ends with a line break.
        std::string Title;              ///< `title:` of the YAML front matter.
        bool Wrap = false;              ///< `%%{wrap}%%`
        std::vector<Problem> Problems;
    };

    /** Decodes UTF-8 (invalid bytes become U+FFFD and give a warning) and blanks out what Mermaid removes. */
    PreprocessedText preprocess(std::string_view utf8);

    /** Encodes code points as UTF-8. */
    std::string toUtf8(std::u32string_view text);
}

#endif //STRUCTURASYSTEMS_MERMAID_PREPROCESSOR_H
