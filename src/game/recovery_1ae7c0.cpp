#include "game_report.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ae7c0, 138 retail bytes.
// Retained provenance: provisional_sub_1ae7c0 (IfTactics/TiEdit.cpp).
// TIEdit::just() -- recalculates horizontal text offset (textX) from
// alignment mode (0 = left, 1 = center, 2 = right) using Font_MeasureText.

extern "C" {
extern const char retail_source_path_00213100[];
extern const char editJustificationError[];
int __fastcall Font_MeasureText(const unsigned char *text, int fontId);
}

struct EditStyle {
    int unknown00[2];
    int fontIndex;
};

struct TIEdit {
    unsigned char unknown00[0x1c];
    int width;                    // +0x1c
    unsigned char unknown20[0x30];
    const unsigned char *text;    // +0x50
    unsigned char unknown54[0x14];
    EditStyle *style;             // +0x68
    int unknown6c;                // +0x6c
    int insetX;                   // +0x70
    int insetY;                   // +0x74
    int textX;                    // +0x78
    int color;                    // +0x7c
    unsigned long blinkStart;     // +0x80
    int alignment;                // +0x84

    void just();
};

void TIEdit::just() {
    switch (alignment) {
    case 0:
        textX = insetX;
        break;
    case 1:
        textX = width / 2 - Font_MeasureText(text, style->fontIndex) / 2;
        break;
    case 2:
        textX = width - Font_MeasureText(text, style->fontIndex) - insetX;
        break;
    default:
        g_reportFile = DR_STR(retail_source_path_00213100, "D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiEdit.cpp");
        g_reportLine = 101;
        Game_Report(1, DR_STR(editJustificationError, "TIEdit::just invalid justification"));
        break;
    }
}
