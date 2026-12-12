#include <string.h>

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a46b0, 181 retail bytes [0x1a46b0, 0x1a4765).
// Retained provenance: queue symbol provisional_sub_1a46b0.
// Matches TIEdit layout observed in src/tiedit_draw.cpp:
//   +0x24: flags (bit 0x800 = editing active, bit 0x1000 = cursor visible)
//   +0x4c: indirectText (char **, optional external string pointer)
//   +0x50: text (char *, control text buffer)
//   +0x5c: cursorPos (int, cursor/prefix length)
// External globals (already bound in config/bindings.json):
//   _g_uiManager        (RVA 0x2124fc)
//   _g_uiSharedEditText (RVA 0x317550)

struct TIEdit;

struct UiManager {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void SetFocus(TIEdit *control, int active); // vtable +0x64
};

extern "C" {
extern UiManager *g_uiManager;
extern char g_uiSharedEditText[];
}

struct TIEdit {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Draw(int mode); // vtable +0x20

    unsigned char unknown04[0x20];
    unsigned int flags;            // +0x24
    unsigned char unknown28[0x24];
    char **indirectText;           // +0x4c
    char *text;                    // +0x50
    unsigned char unknown54[0x08];
    int cursorPos;                 // +0x5c

    void OnMouseEvent(int event, int x, int y);
};

void TIEdit::OnMouseEvent(int event, int x, int y) {
    (void)x;
    (void)y;
    if (event != 2) {
        return;
    }
    if (flags & 0x800) {
        return;
    }
    g_uiManager->SetFocus(this, 1);
    if (indirectText) {
        strcpy(text, *indirectText);
    }
    strcpy(g_uiSharedEditText, text);
    cursorPos = (int)strlen(g_uiSharedEditText);
    flags |= 0x800;
    flags |= 0x1000;
    Draw(0);
}
