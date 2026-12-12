#ifndef DR_UI_TOGGLE_BUTTON_H
#define DR_UI_TOGGLE_BUTTON_H

#include "dr_types.h"
// Canonical shared UiToggleButton and MenuButtonBase layouts recovered from
// GOG 2.1.0.46 DKREIGN.EXE (RVAs 0x14e110, 0x14e1e0, 0x1ab250, 0x1ab8a0, 0x1ab940).
//
// Layout verified across:
// - UiButtonBase::~UiButtonBase             [0x14e110, 0x14e1d4) (src/ui_button_base_dtor.cpp)
// - MenuButtonBase::~MenuButtonBase         RVA 0x14e1e0 (bound)
// - UiToggleButton::UiToggleButton          [0x1ab250, 0x1ab356) (src/ui_control_1ab250.cpp)
// - ??_GUiToggleButton@@UAEPAXI@Z           [0x1ab8a0, 0x1ab933) (147 B, FuncInfo 0x1c0d30)
// - ??_GMenuButtonBase@@UAEPAXI@Z           [0x1ab940, 0x1ab9a2) (98 B, FuncInfo 0x1c0d68)

#include "editor_string.h"
#include "ui_button_base.h"

extern "C" {
extern const void *g_menuButtonBaseBoundsVtable[];     // RVA 0x1b3608 (.rdata)
extern const void *g_menuButtonBaseVtable[];           // RVA 0x1b3610 (.rdata, slot 0 = 0x1ab940)
extern const void *g_uiToggleButtonSecondaryVtable[];  // RVA 0x1b3770 (.rdata)
extern const void *g_uiToggleButtonPrimaryVtable[];    // RVA 0x1b3778 (.rdata, slot 0 = 0x1ab8a0)
}

struct MenuButtonBase {
    unsigned char panelBaseData[0x54]; // +0x00..+0x53 (Panel base subobject; ~Panel @ 0xe6100)

    ~MenuButtonBase(); // RVA 0x14e1e0 (??1MenuButtonBase@@QAE@XZ)
};

struct UiToggleButton : public UiButtonBase {
    int *valueTarget;      // +0x138: target integer toggled on click
    int onValue;           // +0x13c: value stored when toggled on
    int offValue;          // +0x140: value stored when toggled off / initial value
    EditorString onLabel;  // +0x144..+0x14f: EH unwind[1] -> ??1EditorString@@QAE@XZ (0x1a0820)
    EditorString offLabel; // +0x150..+0x15b: EH unwind[2] -> ??1EditorString@@QAE@XZ (0x1a0820)
};

DR_I386_SIZE_CHECK(DrMenuButtonBaseSizeCheck, sizeof(MenuButtonBase) == 0x54);
DR_I386_SIZE_CHECK(DrUiToggleButtonSizeCheck, sizeof(UiToggleButton) == 0x15c);

#endif // DR_UI_TOGGLE_BUTTON_H
