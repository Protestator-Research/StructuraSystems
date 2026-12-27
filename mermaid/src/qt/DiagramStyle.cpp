#include "mermaid/qt/DiagramStyle.h"

namespace StructuraSystems::Mermaid {
    DiagramStyle DiagramStyle::light() {
        DiagramStyle style;
        style.Background = QColor("#ffffff");
        style.ParticipantFill = QColor("#eaeaf7");
        style.ParticipantBorder = QColor("#7b6bb5");
        style.ParticipantText = QColor("#1b1b1f");
        style.Lifeline = QColor("#9a9aa6");
        style.Line = QColor("#303036");
        style.MessageText = QColor("#1b1b1f");
        style.NoteFill = QColor("#fff5ad");
        style.NoteBorder = QColor("#b5a642");
        style.NoteText = QColor("#1b1b1f");
        style.ActivationFill = QColor("#dcdcef");
        style.ActivationBorder = QColor("#5f5f6b");
        style.FragmentBorder = QColor("#7b6bb5");
        style.FragmentLabelFill = QColor("#eaeaf7");
        style.FragmentText = QColor("#1b1b1f");
        style.NumberFill = QColor("#303036");
        style.NumberText = QColor("#ffffff");
        style.TitleText = QColor("#1b1b1f");
        style.BoxBorder = QColor("#b0b0bc");
        style.RectFill = QColor(128, 128, 160, 40);
        return style;
    }

    DiagramStyle DiagramStyle::dark() {
        DiagramStyle style;
        style.Background = QColor("#1e1f22");
        style.ParticipantFill = QColor("#34344a");
        style.ParticipantBorder = QColor("#9d8fd6");
        style.ParticipantText = QColor("#ececf0");
        style.Lifeline = QColor("#6e6e7a");
        style.Line = QColor("#d0d0d8");
        style.MessageText = QColor("#ececf0");
        style.NoteFill = QColor("#4d4a2a");
        style.NoteBorder = QColor("#a89c4e");
        style.NoteText = QColor("#f2efd8");
        style.ActivationFill = QColor("#45455e");
        style.ActivationBorder = QColor("#b0b0bc");
        style.FragmentBorder = QColor("#9d8fd6");
        style.FragmentLabelFill = QColor("#34344a");
        style.FragmentText = QColor("#ececf0");
        style.NumberFill = QColor("#d0d0d8");
        style.NumberText = QColor("#1e1f22");
        style.TitleText = QColor("#ececf0");
        style.BoxBorder = QColor("#55555f");
        style.RectFill = QColor(160, 160, 200, 40);
        return style;
    }
}
