/**
 * Text sizes for the layout, without any dependency on a GUI library.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_TEXTMEASURER_H
#define STRUCTURASYSTEMS_MERMAID_TEXTMEASURER_H

#include <string_view>

namespace StructuraSystems::Mermaid {
    /** What a text is used for; each role may have its own font. */
    enum class TextRole {
        Participant, Message, Note, Fragment, Number, Title,
        Heading,  ///< Names of classes: bold.
        Emphasis  ///< Abstract members and interfaces: italic.
    };

    struct TextSize {
        double Width = 0;
        double Height = 0;  ///< Height of one line, the same for every text of a role.
    };

    class TextMeasurer {
    public:
        virtual ~TextMeasurer() = default;

        /** Size of one line of UTF-8 text (without line breaks). */
        virtual TextSize measure(std::string_view line, TextRole role) const = 0;
    };
}

#endif //STRUCTURASYSTEMS_MERMAID_TEXTMEASURER_H
