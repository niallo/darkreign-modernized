extern "C" char g_uiBitmapButtonLoadNormal[];
extern "C" char g_uiBitmapButtonLoadNormalFocus[];
extern "C" char g_uiBitmapButtonLoadActive[];
extern "C" char g_uiBitmapButtonLoadActiveFocus[];
// RVA 0x1a9d90, size 0x82 (130 bytes; padded to 0x1a9e20).
// Provenance: queue symbol provisional_sub_1a9d90.
// Semantic identity: UiBitmapButton::LoadConfig(UiConfigTree *, const char *)
// Calls UiControl::LoadConfig (0x19fc10), then loads four 0x30-byte bitmap
// subobjects at +0x44, +0x74, +0xa4, +0xd4 via virtual slot 0 and calls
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
};

int UiBitmapButton::LoadConfig(UiConfigTree *tree, const char *sectionName) {
    UiControl::LoadConfig(tree, sectionName);
    bitmapNormal.LoadConfig(tree, g_uiBitmapButtonLoadNormal);
    tree->LeaveSection();
    bitmapNormalFocus.LoadConfig(tree, g_uiBitmapButtonLoadNormalFocus);
    tree->LeaveSection();
    bitmapActive.LoadConfig(tree, g_uiBitmapButtonLoadActive);
    tree->LeaveSection();
    bitmapActiveFocus.LoadConfig(tree, g_uiBitmapButtonLoadActiveFocus);
    tree->LeaveSection();
    return 1;
}
