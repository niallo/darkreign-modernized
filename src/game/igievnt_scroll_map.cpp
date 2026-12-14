#include "battle_interaction.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x307d0, formerly provisional_sub_307d0.
// Proposed semantic bindings and exact operand provenance are in result.json.
// Pinned VC4.2 /Gr: ECX=left, EDX=right; stack=top,bottom; ret 8.
// No strings/assertions or aggregate-field accesses occur in this body.
extern "C" {
extern int g_mapViewX, g_mapViewY;
extern int g_igiMouseX, g_igiMouseY;       // RVA 0x346f58, 0x346f5c
extern int g_igiCapturedZone;              // RVA 0x343cf8
extern int g_igiActiveZone;
extern unsigned short g_igiMouseTileX, g_igiMouseTileY;
extern unsigned short g_igiScrollSpeed;   // RVA 0x347068
extern unsigned char g_igiScrolledThisTick; // RVA 0x346fa4
void __fastcall MapView_MovePosition(int dx, int dy);
int __fastcall Input_IsScanCodeDown(int scanCode); // RVA 0x25240
void __fastcall IgiZone_RefreshSlider(int zoneId);  // RVA 0xb2790

void __fastcall IgiEvnt_ScrollMap(int left, int right, int top, int bottom)
{
    if (g_igiScrolledThisTick || BattleIsPanning())
        return;
    int previousX = g_mapViewX;
    int previousY = g_mapViewY;
    const int step = BattleScrollDelta(g_igiScrollSpeed);
    if (left >= g_igiMouseX)
        MapView_MovePosition(-step, 0);
    else if (right <= g_igiMouseX && (top != 0 || g_igiActiveZone != 0x25))
        MapView_MovePosition(step, 0);
    if (top >= g_igiMouseY)
        MapView_MovePosition(0, -step);
    else if (bottom <= g_igiMouseY)
        MapView_MovePosition(0, step);
    if (!g_igiCapturedZone) {
        int panUp = 0, panLeft = 0, panDown = 0, panRight = 0;
        const bool modsHeld = Input_IsScanCodeDown(0x1d) || Input_IsScanCodeDown(0x9d) ||
                              Input_IsScanCodeDown(0x38) || Input_IsScanCodeDown(0xb8) ||
                              Input_IsScanCodeDown(0x2a) || Input_IsScanCodeDown(0x36);
        const bool wasd = !modsHeld && BattleWasdPanKeys(panUp, panLeft, panDown, panRight);
        if (Input_IsScanCodeDown(0xcb) || (wasd && Input_IsScanCodeDown(panLeft)))
            MapView_MovePosition(-step, 0);
        else if (Input_IsScanCodeDown(0xcd) || (wasd && Input_IsScanCodeDown(panRight)))
            MapView_MovePosition(step, 0);
        if (Input_IsScanCodeDown(0xc8) || (wasd && Input_IsScanCodeDown(panUp)))
            MapView_MovePosition(0, -step);
        else if (Input_IsScanCodeDown(0xd0) || (wasd && Input_IsScanCodeDown(panDown)))
            MapView_MovePosition(0, step);
    }
    if (previousX == g_mapViewX && previousY == g_mapViewY) {
        IgiZone_RefreshSlider(0x53);
        return;
    }
    if (g_igiScrollSpeed > 5) {
        int increasedSpeed = g_igiScrollSpeed + 1;
        g_igiScrollSpeed = (unsigned short)(increasedSpeed < 50 ? increasedSpeed : 50);
    }
    IgiMinimap_KeepViewportVisible();
    // The frame polls hover before performing edge scroll. Keep placement
    // previews and trail tooltips aligned with the newly drawn viewport.
    if (g_igiActiveZone == 0x25) {
        g_igiMouseTileX = BattleOrderTile(MapView_ScreenToWorldX(g_igiMouseX), g_mapWidth);
        g_igiMouseTileY = BattleOrderTile(MapView_ScreenToWorldY(g_igiMouseY), g_mapHeight);
    }
    g_igiScrolledThisTick = 1;
}
}
