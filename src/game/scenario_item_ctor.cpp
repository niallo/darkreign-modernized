// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a5e10, 0x1a5e8c) (124 bytes body;
// 142 bytes [0x1a5e10, 0x1a5e9e) including VC4.2 /GX EH handler and unwind funclet).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Lane: DRAIN-b68550c1-1a5e10 (drain pass 1796223772420877000-b68550c1).
// Symbol: ??0ScenarioItem@@QAE@PAX00ABUEditorString@@HHH@Z
//   (ScenarioItem::ScenarioItem(void *, void *, void *, const EditorString &, int, int, int)).
//
// Identity, layout and caller evidence:
// - Direct callers in src/chat_player_team_menu.cpp (0x146600) and src/mm_chat_scenarios.cpp
//   allocate 0x58 bytes and invoke 0x1a5e10 via __thiscall (ECX = this, 7 stack args,
//   ret 0x1c): (void *disabledFont, void *normalFont, void *selectedFont,
//   const EditorString &label, int selectionTarget, int itemValue, int alignment).
// - Subclasses EditorDirectoryItem (0x44 bytes, base ctor at 0x1a5a30, base dtor at
//   0x14dc70) by adding 5 32-bit fields at +0x44..+0x57 (total size 0x58 bytes):
//   selectionTarget (+0x44), itemValue (+0x48), normalFont (+0x4c), selectedFont (+0x50),
//   and alignment (+0x54; 0 = left, 1 = center, 2 = right per ScenarioItem::Draw at 0x1a5f40).
// - Installs primary vtable 0x1b3518 at +0x00 and bounds vtable 0x1b3510 at +0x0c.
// - Existing canonical code bindings reused:
//   * ??0EditorDirectoryItem@@QAE@PAXABUEditorString@@@Z (0x1a5a30)
//   * ??1EditorDirectoryItem@@QAE@XZ                     (0x14dc70, EH state 0 unwind)
//   * ___CxxFrameHandler                                 (0x195e78)
// - Unbound retail targets referenced by this constructor:
//   * _g_scenarioItemBoundsVtable (0x1b3510, 2-slot .rdata UiBounds vtable)
//   * _g_scenarioItemVtable       (0x1b3518, 9-slot .rdata primary vtable)
// - Associated VC4.2 EH .xdata$x FuncInfo at RVA 0x1c0248 (magic 0x19930520,
//   1 unwind state at 0x1c0268 targeting 0x1a5e96 -> ??1EditorDirectoryItem@@QAE@XZ).

#include "editor_string.h"

extern "C" {
extern const void *g_scenarioItemBoundsVtable[]; // RVA 0x1b3510 (unbound)
extern const void *g_scenarioItemVtable[];       // RVA 0x1b3518 (unbound)
}

struct UiPanelLink {
    unsigned char *paletteRemap; // +0x00
    int remapState;              // +0x04
};

struct EditorDirectoryItem {
    const void **primaryVtable; // +0x00
    void *listNext;             // +0x04
    void *listPrev;             // +0x08
    const void **boundsVtable;  // +0x0c
    int x;                      // +0x10
    int y;                      // +0x14
    int width;                  // +0x18
    int height;                 // +0x1c
    unsigned int widgetFlags;   // +0x20
    int widgetReserved24;       // +0x24
    EditorString label;         // +0x28..+0x33
    void *disabledFont;         // +0x34
    UiPanelLink panelLink;      // +0x38..+0x3f
    unsigned int activeFlags;   // +0x40

    EditorDirectoryItem(void *disabledFontParam, const EditorString &labelText); // RVA 0x1a5a30
    ~EditorDirectoryItem();                                                      // RVA 0x14dc70
};

struct ScenarioItem : public EditorDirectoryItem {
    int selectionTarget; // +0x44
    int itemValue;       // +0x48
    void *normalFont;    // +0x4c
    void *selectedFont;  // +0x50
    int alignment;       // +0x54

    ScenarioItem(
        void *disabledFontParam,
        void *normalFontParam,
        void *selectedFontParam,
        const EditorString &labelText,
        int selectionTargetParam,
        int itemValueParam,
        int alignmentParam);
};

ScenarioItem::ScenarioItem(
    void *disabledFontParam,
    void *normalFontParam,
    void *selectedFontParam,
    const EditorString &labelText,
    int selectionTargetParam,
    int itemValueParam,
    int alignmentParam)
    : EditorDirectoryItem(disabledFontParam, labelText) {
    primaryVtable = g_scenarioItemVtable;
    normalFont = normalFontParam;
    selectedFont = selectedFontParam;
    selectionTarget = selectionTargetParam;
    itemValue = itemValueParam;
    alignment = alignmentParam;
    boundsVtable = g_scenarioItemBoundsVtable;
}
