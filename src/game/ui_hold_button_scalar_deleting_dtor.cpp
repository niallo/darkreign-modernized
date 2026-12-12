// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ab770, 0x1ab7c0) (80 bytes)
// plus VC4.2 /GX EH handler and unwind thunk [0x1ab7c0, 0x1ab7d2) (18 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1ab770; slot +0x00 of _g_uiHoldButtonPrimaryVtable (.rdata:0x1b36e8).
// Semantic identity: UiHoldButton::`scalar deleting destructor'(unsigned int).

#include "ui_button_base.h"

struct UiHoldButton : UiButtonBase {
    ~UiHoldButton() {}
    void *ScalarDeletingDtor(unsigned int flags);
};

void *UiHoldButton::ScalarDeletingDtor(unsigned int flags)
{
    this->UiHoldButton::~UiHoldButton();
    if (flags & 1u) {
        ::operator delete(this);
    }
    return this;
}
