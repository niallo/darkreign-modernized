// GOG 2.1.0.46 DKREIGN.EXE. Layout views below describe only the
// observed fields; unobserved prefixes are not claims about base classes.
#include "editor_string.h"
#include "overlay.h"
#include "unit.h"

// RVA 0x107370, queue provisional_sub_107370. Adjacent routines at
// 0x107350/0x107360 return other regions of the same overlay-type record.
// The purpose of the returned region is unknown; name describes its location.
struct EditorOverlayTypeRegions {
    unsigned char unreviewedPrefix[0xc8];
    unsigned char propertyRegion;
};
struct EditorOverlayPropertyView {
    unsigned char unreviewedPrefix[0xe8];
    EditorOverlayTypeRegions *type;
    unsigned char *GetTypePropertyRegion();
};
unsigned char *EditorOverlayPropertyView::GetTypePropertyRegion() {
    return &type->propertyRegion;
}

// RVA 0x11deb0, queue provisional_sub_11deb0. MeBrushOvl.cpp layout
// independently retained in recovery_11d8a0.cpp; canonical Overlay reused.
struct MeBrushOvl {
    unsigned char unreviewedPrefix[0x1a8];
    Overlay *overlay;
    Overlay *GetOverlay();
};
Overlay *MeBrushOvl::GetOverlay() { return overlay; }

// RVA 0x11ee40, queue provisional_sub_11ee40. MeBrushBuild.cpp member
// identity independently retained in recovery_11ec00.cpp.
struct BrushBuilding;
struct MeBrushBuild {
    unsigned char unreviewedPrefix[0x1a8];
    BrushBuilding *building;
    BrushBuilding *GetBuilding();
};
BrushBuilding *MeBrushBuild::GetBuilding() { return building; }

extern "C" {
void __fastcall Unit_HighlightParts(SquadMember *unit);
void __fastcall Unit_UnhighlightParts(SquadMember *unit);
extern void *g_mmScreenManager;
extern int g_tacticsLaunchDefaultsConfigured;
extern void *g_redwinCurrentPalette;
extern int g_netActive;
int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
// Proposed storage identity: EditorString at 0x30f9c8, initialized at
// 0x15360a..0x15361e; assigned and passed to ActiveNetCREdName at 0x15cf55.
EditorString g_activeNetCreateName(nullptr);
}
struct MeBrushUnit {
    unsigned char unreviewedPrefix[0x18];
    SquadMember *selectedUnit;
    void Highlight();
    void Unhighlight();
};
// RVAs 0x11f0a0/0x11f0b0; queue provisional_sub_11f0a0/11f0b0.
void MeBrushUnit::Highlight() {
    if (selectedUnit) Unit_HighlightParts(selectedUnit);
}
void MeBrushUnit::Unhighlight() {
    if (selectedUnit) Unit_UnhighlightParts(selectedUnit);
}
// RVA 0x11f6b0; queue provisional_sub_11f6b0.
extern "C" void __fastcall MultiMenu_ClearScreenManager() { g_mmScreenManager = 0; }

// Layout agrees with neighboring UiTextWidget::GetLineHeight (0x14e350).
struct UiFontRef { int unreviewedPrefix[2]; int fontIndex; };
struct UiTextWidget {
    unsigned char unreviewedPrefix[0x28];
    const unsigned char *text;
    unsigned char unreviewedLayout[8];
    UiFontRef *fontRef;
    int GetTextWidth();
    void SetFontRef(UiFontRef *font);
};
// RVAs 0x14e3a0/0x14e3b0; queue provisional_sub_14e3a0/14e3b0.
int UiTextWidget::GetTextWidth() { return Font_MeasureText(text, fontRef->fontIndex); }
void UiTextWidget::SetFontRef(UiFontRef *font) { fontRef = font; }
// RVA 0x153660; queue provisional_sub_153660. Static string cleanup thunk.
extern "C" void __fastcall ActiveNet_DestroyCreateName() { g_activeNetCreateName.~EditorString(); }
// RVA 0x186e30; replaces queue @provisional_sub_186e30@0 (no semantic alias exists).
extern "C" void __fastcall Tactics_ClearLaunchDefaultsConfigured() { g_tacticsLaunchDefaultsConfigured = 0; }
// RVAs 0x188950 and 0x18d400: existing semantic bindings reused.
extern "C" void __fastcall Video_SetActivePalette(void *palette) { g_redwinCurrentPalette = palette; }
extern "C" int __fastcall NetSession_IsActive() { return g_netActive; }
