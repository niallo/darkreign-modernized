// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x19fdd0, 0x19ff44) (372 bytes)
// Provisional queue symbol: provisional_sub_19fdd0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Virtual slot 1 on the base UI control class (paired with UiControl::LoadConfig
// at 0x19fc10 in 21 UI control vtables in .rdata, e.g. 0x1b0da4..0x1b39fc).
// Unpacks the 9 boolean flag bitfields into local ints, enters the control's
// config section, writes its Rect (x, y, w, h) and flag fields via UiConfigTree,
// and leaves the control's section open for derived overrides / caller cleanup.

#include "retail_strings.h"

extern "C" {
// Unbound retail .data key strings for SaveConfig (recorded in proposed_bindings):
extern const char g_uiControlSaveKeyRect[];         // 0x2126b8: "Rect"
extern const char g_uiControlSaveKeyX[];            // 0x2126c0: "x"
extern const char g_uiControlSaveKeyY[];            // 0x2126c4: "y"
extern const char g_uiControlSaveKeyW[];            // 0x2126c8: "w"
extern const char g_uiControlSaveKeyH[];            // 0x2126cc: "h"
extern const char g_uiControlSaveKeyDisabled[];     // 0x212734: "Disabled"
extern const char g_uiControlSaveKeyRepeatLeft[];   // 0x212740: "RepeatLeft"
extern const char g_uiControlSaveKeyRepeatRight[];  // 0x21274c: "RepeatRight"
extern const char g_uiControlSaveKeyFastLeft[];     // 0x212758: "FastLeft"
extern const char g_uiControlSaveKeyFastRight[];    // 0x212764: "FastRight"
extern const char g_uiControlSaveKeyMoveUpdate[];   // 0x212770: "MoveUpdate"
extern const char g_uiControlSaveKeyIdleUpdate[];   // 0x21277c: "IdleUpdate"
extern const char g_uiControlSaveKeyUpdate[];       // 0x212788: "Update"
extern const char g_uiControlSaveKeySticky[];       // 0x212790: "Sticky"
}

class UiConfigTree {
public:
    // 0x1a4ea0: finds or creates child section by name and descends into it (ret 0x4)
    void EnterSection(const char *sectionName);
    // 0x1a5060: ascends from current section to parent section (ret)
    void LeaveSection();
    // 0x1a5300: writes/creates integer property by key (ret 0x8)
    void WriteInt(const char *key, int *value);
};

struct UiControlRect {
    int x;  // +0x00 (+0x04 in UiControl)
    int y;  // +0x04 (+0x08 in UiControl)
    int w;  // +0x08 (+0x0c in UiControl)
    int h;  // +0x0c (+0x10 in UiControl)
};

class UiControl {
public:
    virtual int LoadConfig(UiConfigTree *tree, const char *sectionName);
    virtual int SaveConfig(UiConfigTree *tree, const char *sectionName);

    UiControlRect rect;             // +0x04..+0x13
    unsigned int disabled : 1;      // +0x14 bit 0 (0x001)
    unsigned int repeatLeft : 1;    // +0x14 bit 1 (0x002)
    unsigned int repeatRight : 1;   // +0x14 bit 2 (0x004)
    unsigned int fastLeft : 1;      // +0x14 bit 3 (0x008)
    unsigned int fastRight : 1;     // +0x14 bit 4 (0x010)
    unsigned int moveUpdate : 1;    // +0x14 bit 5 (0x020)
    unsigned int idleUpdate : 1;    // +0x14 bit 6 (0x040)
    unsigned int update : 1;        // +0x14 bit 7 (0x080)
    unsigned int sticky : 1;        // +0x14 bit 8 (0x100)
    int unknown18;                  // +0x18
    const char *name;               // +0x1c
};

int UiControl::SaveConfig(UiConfigTree *tree, const char *sectionName) {
    int disabledVal = disabled;
    int repeatLeftVal = repeatLeft;
    int repeatRightVal = repeatRight;
    int fastLeftVal = fastLeft;
    int fastRightVal = fastRight;
    int moveUpdateVal = moveUpdate;
    int idleUpdateVal = idleUpdate;
    int updateVal = update;
    int stickyVal = sticky;

    tree->EnterSection(sectionName ? sectionName : name);

    tree->EnterSection(DR_STR(g_uiControlSaveKeyRect, "Rect"));
    tree->WriteInt(DR_STR(g_uiControlSaveKeyX, "x"), &rect.x);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyY, "y"), &rect.y);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyW, "w"), &rect.w);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyH, "h"), &rect.h);
    tree->LeaveSection();

    tree->WriteInt(DR_STR(g_uiControlSaveKeyDisabled, "Disabled"), &disabledVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyRepeatLeft, "RepeatLeft"), &repeatLeftVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyRepeatRight, "RepeatRight"), &repeatRightVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyFastLeft, "FastLeft"), &fastLeftVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyFastRight, "FastRight"), &fastRightVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyMoveUpdate, "MoveUpdate"), &moveUpdateVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyIdleUpdate, "IdleUpdate"), &idleUpdateVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeyUpdate, "Update"), &updateVal);
    tree->WriteInt(DR_STR(g_uiControlSaveKeySticky, "Sticky"), &stickyVal);

    return 1;
}
