// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a39c0, 0x1a3c18) (600 bytes body)
// plus VC4.2 /GX EH frame handler, unwind thunk, and switch tables [0x1a3c18, 0x1a3c54).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: provisional_sub_1a39c0
// Semantic symbol: EditBase::HandleEvent(void *, int, void *)
// Mangled: ?HandleEvent@EditBase@@QAEXPAXH0@Z

#include <string.h>
#include "editor_string.h"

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
    virtual void SetFocusControl(void *control, int focus); // +0x64
};

extern "C" {
extern UiManager *g_uiManager;          // RVA 0x2124fc (.data)
extern char g_uiSharedEditText[];       // RVA 0x317550 (.data)
}

struct PanelLink {
    virtual void Slot00();                                  // +0x00
    virtual void NotifyParent(int msg, void *param);        // +0x04
    virtual void Slot08();                                  // +0x08
    virtual void Slot0c();                                  // +0x0c
    virtual void Slot10();                                  // +0x10
    virtual void Slot14();                                  // +0x14
    virtual void Slot18();                                  // +0x18
    virtual void Slot1c();                                  // +0x1c
    virtual void Invalidate(int flag);                      // +0x20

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
    unsigned editFlags;       // +0x48
    EditorString *textString; // +0x4c
    char *editBuffer;         // +0x50
    int editStyleFlags;       // +0x54
    int maxLength;            // +0x58
    int cursorPos;            // +0x5c
    int editFilter;           // +0x60
    int reserved64;           // +0x64

    void HandleEvent(void *sender, int eventId, void *param);
};

void EditBase::HandleEvent(void *sender, int eventId, void *param)
{
    (void)sender;

    switch (eventId) {
    case 1:
        flags |= 0x400u;
        Invalidate(0);
        break;

    case 2:
        flags &= ~0x400u;
        Invalidate(0);
        break;

    case 3:
        if (flags & 0x801u) {
            break;
        }
        g_uiManager->SetFocusControl(this, 1);
        if (textString != 0) {
            strcpy(editBuffer, textString->text);
        }
        strcpy(g_uiSharedEditText, editBuffer);
        cursorPos = (int)strlen(g_uiSharedEditText);
        flags |= 0x800u;
        flags |= 0x1000u;
        Invalidate(0);
        break;

    case 15:
        if (flags & 0x801u) {
            break;
        }
        if (textString != 0) {
            strcpy(editBuffer, textString->text);
        }
        strcpy(g_uiSharedEditText, editBuffer);
        cursorPos = (int)strlen(g_uiSharedEditText);
        flags |= 0x800u;
        flags |= 0x1000u;
        Invalidate(0);
        editFlags |= 2u;
        break;

    case 16:
        if (!(flags & 0x800u)) {
            break;
        }
        strcpy(editBuffer, g_uiSharedEditText);
        if (textString != 0) {
            *textString = editBuffer;
        }
        cursorPos = 0;
        flags &= ~0x800u;
        flags &= ~0x1000u;
        Invalidate(0);
        NotifyParent(16, param);
        break;
    }
}
