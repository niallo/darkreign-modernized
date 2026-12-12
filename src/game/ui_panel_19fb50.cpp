// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x19fb50, 0x19fbe6) (150 bytes body)
// plus 40-byte VC4.2 /GX EH unwind thunks and frame handler [0x19fbe6, 0x19fc0e) (190 bytes total).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Symbol: ??0Panel@@QAE@XZ (Panel::Panel()).

#include "editor_string.h"

extern "C" {
extern const void *rectMethods[];        // RVA 0x1b2780 (PanelRect vtable, bound)
extern const void *g_panelLinkVtable[];  // RVA 0x1b27e8 (PanelLink vtable, unbound)
extern const void *g_panelRectVtable[];  // RVA 0x1b32f8 (Panel secondary PanelRect vtable, unbound)
extern const void *g_panelVtable[];      // RVA 0x1b3300 (Panel primary PanelLink vtable, unbound)
extern unsigned g_panelOperationFlags;   // RVA 0x2124f8 (bound)
}

inline EditorString::EditorString() {
    text = 0;
    length = 0;
    capacity = 0;
}

struct PanelLink {
    const void **vtable;     // +0x00
    PanelLink *prev;         // +0x04
    PanelLink *next;         // +0x08
    PanelLink *parent;       // +0x0c

    PanelLink() {
        vtable = g_panelLinkVtable;
        parent = 0;
        next = 0;
        prev = 0;
    }

    ~PanelLink();            // RVA 0xe6180 (unbound, EH unwind target at 0x19fc06)
};

struct PanelRect {
    const void **vtable;     // +0x00 (+0x10 in Panel)
    int left;                // +0x04 (+0x14 in Panel)
    int top;                 // +0x08 (+0x18 in Panel)
    int width;               // +0x0c (+0x1c in Panel)
    int height;              // +0x10 (+0x20 in Panel)

    PanelRect() {
        vtable = rectMethods;
    }
};

struct Panel : PanelLink, PanelRect {
    unsigned flags;          // +0x24
    unsigned state;          // +0x28
    EditorString nameText;   // +0x2c..+0x37
    EditorString labelText;  // +0x38..+0x43
    Panel *owner;            // +0x44

    Panel();
};

Panel::Panel()
    : PanelLink(),
      PanelRect(),
      nameText(),
      labelText()
{
    PanelRect::vtable = g_panelRectVtable;
    PanelLink::vtable = g_panelVtable;
    flags = g_panelOperationFlags;
    height = 0;
    width = 0;
    top = 0;
    left = 0;
    state = 0;
    owner = 0;
}
