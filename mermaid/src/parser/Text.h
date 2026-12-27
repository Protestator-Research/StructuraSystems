/**
 * Helpers for the texts inside a diagram: blanks, `wrap:`, `<br/>`, entities and the small JSON of menus.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_TEXT_H
#define STRUCTURASYSTEMS_MERMAID_TEXT_H

#include <map>
#include <string>
#include <string_view>

namespace StructuraSystems::Mermaid::Text {
    /** Without blanks and line breaks at both ends. */
    std::string_view trimmed(std::string_view text);

    /** ASCII letters in lower case. */
    std::string lower(std::string_view text);

    /**
     * Removes a leading `wrap:` / `nowrap:` (also written `:wrap:`).
     * @param wrap set if a prefix is there, unchanged otherwise.
     * @return the trimmed rest.
     */
    std::string_view takeWrapPrefix(std::string_view text, bool &wrap);

    /** Trims, turns `<br/>` into '\n' and decodes `#name;` / `#123;`. Unknown names stay as written. */
    std::string decode(std::string_view text);

    /**
     * Reads a flat JSON object like `{"label": "value"}`. Values that are no strings are kept as written.
     * @return false if the text is no such object; the entries read before the fault are kept.
     */
    bool readObject(std::string_view text, std::map<std::string, std::string> &entries);
}

#endif //STRUCTURASYSTEMS_MERMAID_TEXT_H
