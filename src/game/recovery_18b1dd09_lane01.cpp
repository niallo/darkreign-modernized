#include "battle_camera.h"
// GOG 2.1.0.46 DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// Canonical recovery for drain pass 1796393820611095000-18b1dd09 lane01; VC4.2 vc42-squad profile.

extern "C" {
int __fastcall Mouse_IsCursorVisible();
void __fastcall IgiEvnt_ScrollMap(int left, int right, int top, int bottom);
// Existing claimed dependency name at RVA 0x3dee0 retained pending owner-controlled rename.
void __fastcall provisional_sub_3dee0();
void __fastcall PathSearch_DebugDrawQueue();
int __fastcall MapView_GetMode();
void __fastcall Ovl_UpdateVisibleOverlays();
void __fastcall SortDisplay_DrawLayers();
void __fastcall Vortex_Draw();
void __fastcall Igidisp_DrawTerrainOverlay();
extern unsigned char igidisp_debugFlags_347914;
// RVA 0x30030: final display phase (fog/overlay); original source name unknown.
void __fastcall Igidisp_DrawFinalPhase();

// RVA 0x30b30 (91 B); formerly @f_30b30@0. Viewport frame dispatch.
void __fastcall Igidisp_DrawWorldFrame()
{
    if (Mouse_IsCursorVisible()) IgiEvnt_ScrollMap(0, 639, 0, 479);
    BattleBeginDraw();
    provisional_sub_3dee0();
    if (igidisp_debugFlags_347914 & 0x80) PathSearch_DebugDrawQueue();
    if (MapView_GetMode()) {
        Ovl_UpdateVisibleOverlays();
        SortDisplay_DrawLayers();
        Vortex_Draw();
        if (igidisp_debugFlags_347914 & 0x20) Igidisp_DrawTerrainOverlay();
        Igidisp_DrawFinalPhase();
    } else {
        BattleEndDraw();
    }
    BattleFinishOverlay();
}

// RVA 0x3eb90 (32 B); queue provenance provisional_sub_3eb90.
// Writes 32 MSB-first binary digits followed by NUL. ECX=value, EDX=destination.
void __fastcall Debug_FormatBinaryWord(unsigned long value, char *destination)
{
    unsigned long mask = 0x80000000UL;
    int remaining = 32;
    do {
        *destination = '1';
        if (!(value & mask)) *destination = '0';
        mask >>= 1;
        ++destination;
    } while (--remaining);
    *destination = 0;
}

// Empty callbacks: source names and parameter types remain unknown except
// the two already bound MultiMenu callbacks. No stack arguments are consumed.
// RVA 0xec3c0 (1 B): shared UI vtable slot 1, including ScenarioItem.
void __fastcall Ui_EmptySlotCallback() {}
// RVA 0x14e970 (1 B); queue provenance provisional_sub_14e970.
void __fastcall Ui_EmptyMenuCallback() {}
// RVA 0x152c20 (1 B): bound cdecl idle callback.
void __cdecl MultiMenu_InetIdleCallback() {}
// RVA 0x164350 (1 B); queue provenance provisional_sub_164350.
void __fastcall Ui_EmptyDialogCallback() {}
// RVA 0x16ae10 (1 B): bound cdecl idle callback.
void __cdecl MultiMenu_ModemIdleCallback() {}
// RVA 0x16f000 (1 B); queue provenance provisional_sub_16f000.
void __fastcall Ui_EmptyControlCallback() {}
}

class MeTerrain {
public:
    void ShowLicenseBanner();
};

extern "C" {
MeTerrain g_mapEditor = {};

// RVA 0x1046f0 (10 B); queue provenance provisional_sub_1046f0.
// Singleton thunk invoking MeTerrain::ShowLicenseBanner (RVA 0x104100) on g_mapEditor (RVA 0x30e928).
void __fastcall MeTerrain_ShowLicenseBanner()
{
    g_mapEditor.ShowLicenseBanner();
}
}
