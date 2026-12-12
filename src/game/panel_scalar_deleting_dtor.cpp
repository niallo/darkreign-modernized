// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a0190, 0x1a01f5) (101 bytes)
// plus VC4.2 /GX EH handler and unwind thunks [0x1a01f5, 0x1a021d) (40 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1a0190; slot +0x00 of _g_panelVtable (.rdata:0x1b3300).
// Semantic identity: Panel::`scalar deleting destructor'(unsigned int).

#include "editor_string.h"

struct PanelLink {
    unsigned char linkData[0x10]; // +0x00..+0x0f

    ~PanelLink();                 // RVA 0xe6180 (??1PanelLink@@QAE@XZ)
};

struct Panel : PanelLink {

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[16];
#endif
    unsigned char rectAndMeta[0x1c]; // +0x10..+0x2b (PanelRect + flags + context)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_1[8];
#endif
    EditorString nameText;           // +0x2c..+0x37
    EditorString labelText;          // +0x38..+0x43

    ~Panel() {}
    void *ScalarDeletingDtor(unsigned int flags);
};

void *Panel::ScalarDeletingDtor(unsigned int flags)
{
    this->Panel::~Panel();
    if (flags & 1u) {
        ::operator delete(this);
    }
    return this;
}
