#include "game_report.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1aeb20, 172 retail bytes.
// Retained provenance: provisional_sub_1aeb20 (IfTactics/TiEdit.cpp).
// Virtual event handler on TIEdit: resets cursor blink timer via timeGetTime(),
// delegates to EditBase::HandleEvent (RVA 0x1a3c60), recalculates horizontal
// text offset (TIEdit::just), and invokes virtual Draw(0) at vtable +0x20.

extern "C" {
extern const char retail_source_path_00213100[];
extern const char editJustificationError[];
int __fastcall Font_MeasureText(const unsigned char *text, int fontId);
__declspec(dllimport) unsigned long __stdcall timeGetTime();
}

struct EditStyle {
    int unknown00[2];
    int fontIndex;
};

struct EditBase {
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void Draw(int);       // vtable +0x20

    unsigned char unknown04[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_28_0[8];
#endif
    int width;                    // +0x1c
    unsigned char unknown20[0x30];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[32];
#endif
    const unsigned char *text;    // +0x50
    unsigned char unknown54[0x14];

    void HandleEvent(void *arg0, void *arg1); // RVA 0x1a3c60
};

struct TIEdit : EditBase {
    EditStyle *style;             // +0x68
    int unknown6c;                // +0x6c
    int insetX;                   // +0x70
    int insetY;                   // +0x74
    int textX;                    // +0x78
    int color;                    // +0x7c
    unsigned long blinkStart;     // +0x80
    int alignment;                // +0x84

    void HandleEvent(void *arg0, void *arg1);
};

void TIEdit::HandleEvent(void *arg0, void *arg1) {
    blinkStart = timeGetTime();
    EditBase::HandleEvent(arg0, arg1);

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

    Draw(0);
}
