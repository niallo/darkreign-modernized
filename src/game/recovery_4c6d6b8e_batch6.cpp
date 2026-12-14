#include "battle_camera.h"
// GOG 2.1.0.46 DKREIGN.EXE, preferred base 0x00400000.
// Lane DRAIN-4c6d6b8e-batch6. VC4.2 vc42-squad (/O2 /Oy- /Gr /G5 /MD /Gy).
#include "graph_draw.h"
#include "igizone.h"
#include "retail_strings.h"
#include <string.h>

struct MinimapBounds { unsigned short x, y, width, height; };
struct IgiAllianceSlot { int active, team, state; };
// Provisional spatial prefix: only the accessed coordinate fields are identified.
// No source class/name is established by the indirect-only entry at RVA 0x96a00.
struct SpatialPosition { unsigned char unknownPrefix[0x38]; int x, y; };
struct SpatialRegion {
    unsigned char unknownPrefix[0x48];
    int minimumX, minimumY, originX, originY;
    unsigned char unknownTail[8];
    SpatialPosition *position;
};
extern "C" {
extern int g_progressRow;
extern char g_consolePrompt[], g_consoleToken[];
extern int g_mapViewTileX, g_mapViewTileY, minimapOffsetX, minimapOffsetY;
extern MinimapBounds minimapBounds;
extern unsigned char g_mpCratesDisabled, g_igiSelectedUnits[];
extern void *g_igiSelectedUnit;
extern int g_igiAllianceSelectedRow, g_viewTeam, g_singleByteText;
extern IgiAllianceSlot g_igiAllianceSlots[];
extern const char retail_source_path_001f8d68[];
extern const char g_igiStandardButtonCondition[]; // RVA 0x1f8d40; unbound literal.
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall provisional_rectangle(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall Mouse_SetClipBounds(int, int, int, int);
// Existing claimed symbol at RVA 0xd3fa0 must be reused; semantic role: give units.
void __fastcall provisional_Orders_c_routine_at_0xd3fa0(int, void *, int);
void __fastcall IgiEvnt_HandleChatBoxEvent(int event);
void __fastcall IgiEvnt_HandleChatBoxEventEx(int event);

// RVA [0x952b0,0x9531e); queue symbol provisional_sub_952b0.
void __fastcall Console_ResetDisplay(void) {
    g_progressRow = 0;
    for (int y = 96; y < 312; y += 12)
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, y, 400, 12, 0);
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, 31, 95, 402, 218, 10);
    strncpy(g_consolePrompt, "> ", 10);
}

// RVA [0x95af0,0x95b35); queue symbol provisional_sub_95af0.
// Retail returns 1 for an invalid numeric token, 0 for empty or digits/minuses.
int __fastcall Console_TokenIsNotNumeric(void) {
    if (!g_consoleToken[0]) return 0;
    int index = 0;
    int valid = 0;
    if (g_consoleToken[0] != 0) {
        while (g_consoleToken[index]) {
            unsigned char ch = g_consoleToken[index++];
            if ((ch < '0' || ch > '9') && ch != '-') return 1;
        }
        valid = 1;
    }
    return valid < 1;
}

// RVA [0x96a00,0x96a54); queue symbol provisional_sub_96a00.
// ECX receiver, EDX x output, one callee-popped y output; preserve alias reloads.
int __fastcall SpatialRegion_GetRelativePosition(SpatialRegion *region, int *x, int *y) {
    if (!region->position) return 0;
    int positionX = region->position->x;
    if (region->minimumX > positionX || region->minimumY > region->position->y) return 0;
    *x = positionX - region->originX;
    *y = region->position->y - region->originY;
    return 1;
}

// RVA [0xadad0,0xadb13); queue symbol provisional_sub_adad0.
void __fastcall IgiZone_ClipMouseToBounds(int zoneId) {
    Mouse_SetClipBounds(zones[zoneId].lx, zones[zoneId].ly,
                        zones[zoneId].rx, zones[zoneId].ry);
}

// RVA [0xadb20,0xadb69); queue symbol provisional_sub_adb20.
void __fastcall IgiZone_ToggleStandardButton(int zoneId) {
    if (zones[zoneId].type != 0)
        DR_ASSERT_AT(1431, retail_source_path_001f8d68,
            g_igiStandardButtonCondition, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    zones[zoneId].button.state = zones[zoneId].button.state != 1;
}

// RVA [0xaec60,0xaecc9); queue symbol provisional_sub_aec60.
void __fastcall IgiMinimap_KeepViewportVisible(void) {
    const int columns = std::min<int>(BattleTilesX(), minimapBounds.width);
    const int tiles = std::min<int>(BattleTiles(), minimapBounds.height);
    if (minimapOffsetX > g_mapViewTileX) minimapOffsetX = g_mapViewTileX;
    else if (minimapOffsetX + (int)minimapBounds.width - columns < g_mapViewTileX)
        minimapOffsetX = g_mapViewTileX - (int)minimapBounds.width + columns;
    if (minimapOffsetY > g_mapViewTileY) minimapOffsetY = g_mapViewTileY;
    else if (minimapOffsetY + (int)minimapBounds.height - tiles < g_mapViewTileY)
        minimapOffsetY = g_mapViewTileY - (int)minimapBounds.height + tiles;
}

// RVA [0xb8470,0xb84b8); queue symbol provisional_sub_b8470.
void __fastcall IgiEvnt_ConfirmGiveUnits(int confirmed) {
    if (confirmed && !g_mpCratesDisabled && g_igiSelectedUnit &&
        g_igiAllianceSelectedRow != -1 && g_igiAllianceSlots[g_igiAllianceSelectedRow].active)
        provisional_Orders_c_routine_at_0xd3fa0(g_viewTeam, g_igiSelectedUnits,
            g_igiAllianceSlots[g_igiAllianceSelectedRow].team);
}

// RVA [0xb8c60,0xb8c73); queue/bound symbol @IgiEvnt_OnChatEditBox@4.
void __fastcall IgiEvnt_OnChatEditBox(int event) {
    if (g_singleByteText) IgiEvnt_HandleChatBoxEvent(event);
    else IgiEvnt_HandleChatBoxEventEx(event);
}

// RVA [0xbdb90,0xbdbe2); queue symbol provisional_sub_bdb90.
void __fastcall IgiEvnt_InitChatZone(int zoneId, dr_uptr argument,
    unsigned short x, unsigned short y, unsigned short width,
    unsigned short height, unsigned short value) {
    IgiZone_Init(zoneId, 5, x, y, (unsigned short)(x + width - 1),
        (unsigned short)(y + height - 1), value, argument);
    zones[zoneId].popupValue = 0; // Zero the complete initial chat payload dword.
}
}
