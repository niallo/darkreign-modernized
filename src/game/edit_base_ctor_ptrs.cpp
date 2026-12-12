// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a3590, 0x1a3671) (225 bytes body)
// plus 18-byte VC4.2 /GX EH frame handler and unwind thunk [0x1a3671, 0x1a3683) (243 bytes total).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Symbol: ??0EditBase@@QAE@PAX000IHH@Z
// (EditBase::EditBase(void *, void *, void *, void *, unsigned int, int, int)).

#include <string.h>

#include "editor_string.h"

extern "C" {
extern const void *g_editBaseRectVtable[];  // RVA 0x1b3498 (.rdata secondary PanelRect vtable)
extern const void *g_editBaseVtable[];      // RVA 0x1b34a0 (.rdata primary EditBase vtable)
}

struct PanelLink {
    const void **vtable;     // +0x00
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

    Panel(const char *name, void *contextArg);  // RVA 0x19fa20
    ~Panel();                                   // RVA 0xe6100 (EH unwind target)
};

struct EditBase : Panel {
    unsigned editFlags;       // +0x48 (bit 0: owns textString, bit 1: active/editable)
    EditorString *textString; // +0x4c
    char *editBuffer;         // +0x50
    unsigned editStyleFlags;  // +0x54
    int maxLength;            // +0x58
    int cursorPos;            // +0x5c
    int editFilter;           // +0x60
    int reserved64;           // +0x64

    EditBase(void *name, void *contextArg, void *bounds, void *initialText,
             unsigned styleFlags, int filterMode, int maxLen);
};

EditBase::EditBase(void *name, void *contextArg, void *bounds, void *initialText,
                   unsigned styleFlags, int filterMode, int maxLen)
    : Panel((const char *)name, contextArg)
{
    const PanelRect *rect = (const PanelRect *)bounds;
    EditorString *boundText = (EditorString *)initialText;

    PanelRect::vtable = g_editBaseRectVtable;
    PanelLink::vtable = g_editBaseVtable;
    left = rect->left;
    top = rect->top;
    width = rect->width;
    height = rect->height;
    editStyleFlags = styleFlags;
    editFilter = filterMode;
    maxLength = maxLen;
    flags |= 0x8000u;
    cursorPos = 0;
    editBuffer = new char[maxLen + 1];
    strcpy(editBuffer, boundText->text);
    textString = boundText;
    editFlags &= ~1u;
    editFlags |= 2u;
}
