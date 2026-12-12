// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ab7e0, 0x1ab856) (118 bytes)
// plus VC4.2 /GX EH handler and unwind thunks [0x1ab856, 0x1ab892) (60 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1ab7e0; slot +0x00 of _g_uiCheckBoxPrimaryVtable (.rdata:0x1b3730).
// Semantic identity: UiCheckBox::`scalar deleting destructor'(unsigned int).

#include "editor_string.h"
#include "ui_button_base.h"
#include "ui_bitmap.h"

struct UiCheckBox : UiButtonBase {

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_312_0[8];
#endif
    int *valueTarget;       // +0x138
    int onValue;            // +0x13c
    int offValue;           // +0x140
    EditorString caption;   // +0x144..+0x14f
    UiBitmap checkIconA;    // +0x150..+0x17f
    UiBitmap checkIconB;    // +0x180..+0x1af

    ~UiCheckBox() {}
    void *ScalarDeletingDtor(unsigned int flags);
};

void *UiCheckBox::ScalarDeletingDtor(unsigned int flags)
{
    this->UiCheckBox::~UiCheckBox();
    if (flags & 1u) {
        ::operator delete(this);
    }
    return this;
}
