import QtQuick
import StructuraSystems

// Small static chip that shows the language of an element.
Chip {
    property string language

    text: language
    containerColor: Theme.languageContainer(language)
    contentColor: Theme.languageOnContainer(language)
}
