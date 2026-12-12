extern "C" char g_uiBitmapButtonSaveNormal[];
extern "C" char g_uiBitmapButtonSaveNormalFocus[];
extern "C" char g_uiBitmapButtonSaveActive[];
extern "C" char g_uiBitmapButtonSaveActiveFocus[];
// RVA 0x1a9e20, size 0x86 (134 bytes; padded to 0x1a9eb0).
// Provenance: queue symbol provisional_sub_1a9e20.
// Semantic identity: UiBitmapButton::SaveConfig(UiConfigTree *, const char *)
// Calls UiControl::SaveConfig (0x19fdd0), then saves four 0x30-byte bitmap
// subobjects at +0x44, +0x74, +0xa4, +0xd4 via virtual slot 1 and calls
// UiConfigTree::LeaveSection (0x1a5060) after each.

class UiConfigTree {
public:
    void LeaveSection();
};

struct UiBitmapSlot {
    virtual int LoadConfig(UiConfigTree *tree, const char *sectionName);
    virtual int SaveConfig(UiConfigTree *tree, const char *sectionName);
    unsigned char state[0x2c];
};

struct UiControl {
    virtual int LoadConfig(UiConfigTree *tree, const char *sectionName);
    virtual int SaveConfig(UiConfigTree *tree, const char *sectionName);
    unsigned char controlData[0x40];
};

struct UiBitmapButton : UiControl {
    UiBitmapSlot bitmapNormal;       // +0x44
    UiBitmapSlot bitmapNormalFocus;  // +0x74
    UiBitmapSlot bitmapActive;       // +0xa4
    UiBitmapSlot bitmapActiveFocus;  // +0xd4

    virtual int LoadConfig(UiConfigTree *tree, const char *sectionName);
    virtual int SaveConfig(UiConfigTree *tree, const char *sectionName);
};

int UiBitmapButton::SaveConfig(UiConfigTree *tree, const char *sectionName) {
    UiControl::SaveConfig(tree, sectionName);
    bitmapNormal.SaveConfig(tree, g_uiBitmapButtonSaveNormal);
    tree->LeaveSection();
    bitmapNormalFocus.SaveConfig(tree, g_uiBitmapButtonSaveNormalFocus);
    tree->LeaveSection();
    bitmapActive.SaveConfig(tree, g_uiBitmapButtonSaveActive);
    tree->LeaveSection();
    bitmapActiveFocus.SaveConfig(tree, g_uiBitmapButtonSaveActiveFocus);
    tree->LeaveSection();
    return 1;
}
