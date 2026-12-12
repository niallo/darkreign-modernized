// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a3900, 0x1a39ac) (172 bytes)
// plus VC4.2 /GX EH handler and unwind thunk [0x1a39ac, 0x1a39be) (18 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provisional symbol: provisional_sub_1a3900
// Semantic symbol: ?EndEdit@EditBase@@QAEXH@Z (EditBase::EndEdit(int))

#include <string.h>

#include "editor_string.h"

extern "C" {
extern char g_uiSharedEditText[];  // RVA 0x317550 (.data)
}

struct PanelLink {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void NotifyState(int state);  // vtable +0x20

    PanelLink *prev;         // +0x04
    PanelLink *next;         // +0x08
    PanelLink *parent;       // +0x0c
};

struct PanelRect {
    const void **vtable;     // +0x00 (+0x10 in Panel)
    int left;                // +0x04 (+0x14 in Panel)
    int top;                 // +0x08 (+0x18 in Panel)
    int width;               // +0x0c (+0x1c in Panel)
    int height;              // +0x10 (+0x20 in Panel)
};

struct Panel : PanelLink, PanelRect {
    unsigned flags;          // +0x24
    void *context;           // +0x28
    EditorString nameText;   // +0x2c..+0x37
    EditorString labelText;  // +0x38..+0x43
    Panel *owner;            // +0x44
};

struct EditBase : Panel {
    unsigned editFlags;      // +0x48
    EditorString *textString;// +0x4c
    char *editBuffer;        // +0x50
    int editStyleFlags;      // +0x54
    int maxLength;           // +0x58
    int cursorPos;           // +0x5c
    int editFilter;          // +0x60
    int reserved64;          // +0x64

    void EndEdit(int commit);
};

void EditBase::EndEdit(int commit)
{
    if (commit) {
        strcpy(editBuffer, g_uiSharedEditText);
        if (textString) {
            *textString = editBuffer;
        }
    }

    cursorPos = 0;
    flags &= ~0x800u;
    flags &= ~0x1000u;
    NotifyState(0);
}
