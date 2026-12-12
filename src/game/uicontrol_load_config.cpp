// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x19fc10, 0x19fdce) (446 bytes)
// Provisional queue symbol: provisional_sub_19fc10
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Virtual slot 0 on the base UI control class (referenced by 21 UI control
// vtables in .rdata, e.g. 0x1b27a0..0x1b39f8, and called directly by derived
// override 0x1a9d90 at 0x1a9da1). Enters the control's config section, reads
// its Rect (x, y, w, h) and 9 boolean flag fields via UiConfigTree, and leaves
// the control's section open for derived overrides / caller cleanup.

#include "retail_strings.h"

extern "C" {
// Unbound retail .data key strings (recorded in missing_bindings):
extern const char g_uiControlKeyRect[];         // 0x2126a0: "Rect"
extern const char g_uiControlKeyX[];            // 0x2126a8: "x"
extern const char g_uiControlKeyY[];            // 0x2126ac: "y"
extern const char g_uiControlKeyW[];            // 0x2126b0: "w"
extern const char g_uiControlKeyH[];            // 0x2126b4: "h"
extern const char g_uiControlKeyDisabled[];     // 0x2126d0: "Disabled"
extern const char g_uiControlKeyRepeatLeft[];   // 0x2126dc: "RepeatLeft"
extern const char g_uiControlKeyRepeatRight[];  // 0x2126e8: "RepeatRight"
extern const char g_uiControlKeyFastLeft[];     // 0x2126f4: "FastLeft"
extern const char g_uiControlKeyFastRight[];    // 0x212700: "FastRight"
extern const char g_uiControlKeyMoveUpdate[];   // 0x21270c: "MoveUpdate"
extern const char g_uiControlKeyIdleUpdate[];   // 0x212718: "IdleUpdate"
extern const char g_uiControlKeyUpdate[];       // 0x212724: "Update"
extern const char g_uiControlKeySticky[];       // 0x21272c: "Sticky"
}

class UiConfigTree {
public:
    // Unbound direct callees (recorded in missing_bindings):
    // 0x1a4ea0: finds or creates child section by name and descends into it (ret 0x4)
    void EnterSection(const char *sectionName);
    // 0x1a5060: ascends from current section to parent section (ret)
    void LeaveSection();
    // 0x1a50c0: reads/exchanges integer property by key (ret 0x8)
    void ExchangeInt(const char *key, int *value);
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

int UiControl::LoadConfig(UiConfigTree *tree, const char *sectionName) {
    int stickyVal;
    int updateVal;
    int idleUpdateVal;
    int moveUpdateVal;
    int fastRightVal;
    int fastLeftVal;
    int repeatRightVal;
    int repeatLeftVal;
    int disabledVal;

    tree->EnterSection(sectionName ? sectionName : name);

    tree->EnterSection(DR_STR(g_uiControlKeyRect, "Rect"));
    tree->ExchangeInt(DR_STR(g_uiControlKeyX, "x"), &rect.x);
    tree->ExchangeInt(DR_STR(g_uiControlKeyY, "y"), &rect.y);
    tree->ExchangeInt(DR_STR(g_uiControlKeyW, "w"), &rect.w);
    tree->ExchangeInt(DR_STR(g_uiControlKeyH, "h"), &rect.h);
    tree->LeaveSection();

    tree->ExchangeInt(DR_STR(g_uiControlKeyDisabled, "Disabled"), &disabledVal);
    disabled = disabledVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyRepeatLeft, "RepeatLeft"), &repeatLeftVal);
    repeatLeft = repeatLeftVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyRepeatRight, "RepeatRight"), &repeatRightVal);
    repeatRight = repeatRightVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyFastLeft, "FastLeft"), &fastLeftVal);
    fastLeft = fastLeftVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyFastRight, "FastRight"), &fastRightVal);
    fastRight = fastRightVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyMoveUpdate, "MoveUpdate"), &moveUpdateVal);
    moveUpdate = moveUpdateVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyIdleUpdate, "IdleUpdate"), &idleUpdateVal);
    idleUpdate = idleUpdateVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeyUpdate, "Update"), &updateVal);
    update = updateVal;
    tree->ExchangeInt(DR_STR(g_uiControlKeySticky, "Sticky"), &stickyVal);
    sticky = stickyVal;

    return 1;
}
