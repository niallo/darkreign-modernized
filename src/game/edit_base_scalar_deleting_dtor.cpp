// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a4790, 0x1a483b) (171 bytes)
// plus VC4.2 /GX EH handler and unwind thunk [0x1a483b, 0x1a484d) (18 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Provisional queue symbol: provisional_sub_1a4790.
// Semantic identity: EditBase::`scalar deleting destructor'(unsigned int).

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

    ~Panel();                // RVA 0xe6100 (??1Panel@@QAE@XZ)
};

struct EditBase : Panel {
    unsigned editFlags;      // +0x48 (bit 0: owns textString, bit 1: active/editable)
    EditorString *textString;// +0x4c
    char *editBuffer;        // +0x50
    int editStyleFlags;      // +0x54
    int maxLength;           // +0x58
    int cursorPos;           // +0x5c
    int editFilter;          // +0x60
    int reserved64;          // +0x64

    ~EditBase();
    void *ScalarDeletingDtor(unsigned int flags);
};

inline EditBase::~EditBase()
{
    PanelLink::vtable = g_editBaseVtable;
    PanelRect::vtable = g_editBaseRectVtable;
    if (textString != 0) {
        delete editBuffer;
        editBuffer = 0;
        if (editFlags & 1u) {
            delete textString;
        }
        textString = 0;
    }
}

void *EditBase::ScalarDeletingDtor(unsigned int flags)
{
    this->EditBase::~EditBase();
    if (flags & 1u) {
        ::operator delete(this);
    }
    return this;
}
