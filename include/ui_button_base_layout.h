#ifndef DR_UI_BUTTON_BASE_LAYOUT_H
#define DR_UI_BUTTON_BASE_LAYOUT_H

#include "dr_types.h"
// Canonical shared layout and nominal owner declarations for the UiButtonBase
// cluster in GOG 2.1.0.46 DKREIGN.EXE:
//   - MenuButtonBase::~MenuButtonBase    [0x14e1e0, 0x14e229) (73 B, FuncInfo 0x1bbea8)
//       delegates to Panel::~Panel() at RVA 0xe6100 (??1Panel@@QAE@XZ, bound).
//       Note: [0x14e1cc, 0x14e1d4) is the trailing EH unwind thunk of
//       UiButtonBase::~UiButtonBase [0x14e110, 0x14e1d4), followed by 12 B int3 padding.
//   - UiButtonBase::UiButtonBase         [0x1a92b0, 0x1a978e) (claimed behavioral)
//   - UiButtonBase::~UiButtonBase        [0x14e110, 0x14e1d4) (claimed exact, 196 B)
//   - UiSimpleToggleButton::ctor         [0x126840, 0x1268d6) (150 B, FuncInfo 0x1b9190)
//       distinct from UiToggleButton at 0x1ab250 (include/ui_toggle_button.h, 0x15c B).
//
// NOTE: include/ui_button_base.h is intentionally left untouched so admitted
// VC4.2 destructor TUs (src/ui_hold_button_scalar_deleting_dtor.cpp,
// src/ui_check_box_scalar_deleting_dtor.cpp) preserve their compiler-local
// $L/$T EH label numbering.

#include "ui_toggle_button.h"

extern "C" {
extern const void *g_uiToggleButtonCtorBoundsVtable[]; // RVA 0x1b2fc0 (.rdata, bound)
extern const void *g_uiToggleButtonCtorVtable[];       // RVA 0x1b2fc8 (.rdata, bound)
}

// Shared UiButtonBase view with explicit constructor and destructor declarations
// for subclasses constructed via RVA 0x1a92b0 and unwound via RVA 0x14e110.
struct UiButtonBaseCtorView {
    unsigned char buttonBaseData[0x138]; // +0x00..+0x137

    UiButtonBaseCtorView(const char *name,
                         void *parentControl,
                         const void *bounds,
                         const void *graphicA,
                         const void *graphicB,
                         const void *graphicC,
                         const void *graphicD,
                         const char *caption,
                         const void *styleSpec,
                         void *owner,
                         int flags); // RVA 0x1a92b0 (??0UiButtonBase@@QAE@PBDPAXPBX2222021H@Z)
    ~UiButtonBaseCtorView();         // RVA 0x14e110 (??1UiButtonBase@@QAE@XZ)
};

// Nominal owner for constructor RVA 0x126840 ([0x126840, 0x1268d6), 150 B).
// Distinct from UiToggleButton at 0x1ab250 (sizeof == 0x15c, vtables 0x1b3778/0x1b3770).
// Calls UiButtonBase::UiButtonBase(name, parentControl, bounds, gA, gB, gC, gD, 0, 0, 0, 0),
// installs g_uiToggleButtonCtorVtable (0x1b2fc8) at +0x00 and
// g_uiToggleButtonCtorBoundsVtable (0x1b2fc0) at +0x10, and zeroes toggleState (+0x138).
struct UiSimpleToggleButton : public UiButtonBaseCtorView {
    int toggleState; // +0x138: initialized to 0 in 0x126840

    UiSimpleToggleButton(const char *name,
                         void *parentControl,
                         const void *bounds,
                         const void *graphicA,
                         const void *graphicB,
                         const void *graphicC,
                         const void *graphicD); // RVA 0x126840
};

DR_I386_SIZE_CHECK(DrUiButtonBaseCtorViewSizeCheck, sizeof(UiButtonBaseCtorView) == 0x138);
DR_I386_SIZE_CHECK(DrUiSimpleToggleButtonSizeCheck, sizeof(UiSimpleToggleButton) == 0x13c);

#endif // DR_UI_BUTTON_BASE_LAYOUT_H
