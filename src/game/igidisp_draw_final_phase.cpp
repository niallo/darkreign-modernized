#include "battle_hud.h"
#include "strategic_icons.h"
#include "range_overlay.h"
#include "battle_interaction.h"
#include "trail.h"
#include "font_draw.h"
// LP64 override for src/igidisp_draw_final_phase.cpp (RVA 0x30030).
// Uses canonical LP64 SquadMember (unit.h), Building/BuildingType
// (building_full.h), and TeamData (team_data_full.h) so unit hover detection,
// water-spring/building hover detection, and beacon rendering read true LP64
// field offsets instead of i386 offsets.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data_full.h"
#include "unit.h"
#include <string.h>

extern "C" {

int __cdecl sprintf(char *buf, const char *fmt, ...);

struct IgiScreenMessage {
    char text[256];
    unsigned int expireMs;
};

void __fastcall Fog_DrawViewport(int team);
void *__fastcall Graph_GetDrawBitmap();
void __fastcall provisional_rectangle(void *bmp, void *clip, int flags, int x, int y, int w, int h, int color);
void __fastcall Graph_DrawLine(void *bmp, void *clip, int flags, int x1, int y1, int x2, int y2, int color);
void __fastcall provisional_sub_6b7d0(void *iter, void *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(void *iter);
void __fastcall provisional_sub_2ea60(SquadMember *unit, int highlight);
void __fastcall Igidisp_DrawBuildingOverlay(Building *building, int highlight);
int __fastcall Mouse_IsCursorVisible();
void __fastcall IgiDisp_DrawBuildingPlacementPreview();
void *__fastcall provisional_Trail_c_routine_at_0x56f40(void *trail, unsigned int tileX, unsigned int tileY);
SquadMember *__fastcall MapView_FindUnitAtPixel(unsigned int px, unsigned int py);
int __fastcall MapTile_IsVisible(int tileX, int tileY, int team);
Building *__fastcall Build_GetAtPixel(unsigned int px, unsigned int py);
unsigned int __fastcall Timer_ReadMilliseconds();
int __fastcall ListBox_GetSelectedItem(void *listBox, int arg2, int arg3, int *outIndex);
int __fastcall Igievnt_HasSingleSelectedUnit();
void __fastcall Igidisp_DrawWaypoints(void *trail, int mode);
void __fastcall Igidisp_DrawWaypoint(void *waypoint, int mode);
const char *__fastcall provisional_sub_23d0(int team);
int __fastcall Font_GetHeight(int fontId);
int __fastcall Endcond_GetRemainingTime(int team);
void __fastcall Font_DrawDigits(int x, int y, const char *text);

extern int g_viewTeam;                         // RVA 0x34d664
extern int g_igiMapDragMode;                   // RVA 0x343ce8
extern unsigned char g_igiDragActive;          // RVA 0x343cf4
extern unsigned short igi_34706a;              // RVA 0x34706a
extern unsigned short igi_34706c;              // RVA 0x34706c
extern int g_mapViewX;                         // RVA 0x1d3df0
extern int g_mapViewY;                         // RVA 0x1d3df4
extern int g_igiMouseX;                        // RVA 0x346f58
extern int g_igiMouseY;                        // RVA 0x346f5c
extern GraphClipRect *g_graphWorldClip;                 // RVA 0x1f4440
extern unsigned char g_igiSelectedUnits[4];    // RVA 0x343cfc
extern Building *g_igiSelectedBuilding;        // RVA 0x343d84
extern int g_igiActiveZone;                    // RVA 0x346f7c
extern int g_igiActionMode;                    // RVA 0x343ce4
extern int g_igiOrderMode;                   // RVA 0x343ce0
extern unsigned short g_igiMouseTileX;         // RVA 0x346f68
extern unsigned short g_igiMouseTileY;         // RVA 0x346f6a
extern TrailList g_igiPendingTrail;     // RVA 0x347284
extern void *g_igiMode3HoverTarget;            // RVA 0x346f78
extern int g_mapWidth;                         // RVA 0x1e5a7c
extern int g_mapHeight;                        // RVA 0x1e5a80
SquadMember *provisional_mouse_unit_346f70 = {}; // RVA 0x346f70
Building *provisional_mouse_building_346f74 = {}; // RVA 0x346f74
extern unsigned char g_igiSelectionHasNonState2; // RVA 0x343da5
extern unsigned char g_igiEventProcessed;      // RVA 0x346fe8
extern unsigned char igidisp_flag_343d91;      // RVA 0x343d91
extern unsigned char g_igiBuildHighlightPending; // RVA 0x343d92
extern unsigned int g_tacticsInfoDelay;        // RVA 0x34f2a4
extern void *g_igiTrailListBox;                // RVA 0x34716c
extern void *g_igiSelectedTrail;               // RVA 0x34728c
extern SquadMember *g_igiSelectedUnit;     // RVA 0x343d80
extern void *g_igiSelectedWaypoint;            // RVA 0x347278
extern unsigned char g_paletteRemaps[4];       // RVA 0x36a000
extern int igi_346a40;                         // RVA 0x346a40
extern int g_singleByteText;                   // RVA 0x32bfe0
extern int g_igiLastHoverMouseX;               // RVA 0x1d08d8
extern int g_igiLastHoverMouseY;               // RVA 0x1d08dc
extern unsigned int g_igiHoverInfoExpireMs;    // RVA 0x217600
IgiScreenMessage g_igiScreenMessages[8] = {};// RVA 0x346a44
extern char g_igiCountdownFormat[];            // RVA 0x1d133c "%02d:%02d:%02d"

void __fastcall Igidisp_DrawFinalPhase()
{
    unsigned char iterBuf[0x40];

    Fog_DrawViewport(g_viewTeam);

    // The placement sprite shades native terrain. Keep text, drag outlines,
    // waypoint numbers and life bars at UI resolution even at 1/3 scale.
    const bool zoomed = BattleSpan() != BattleSize;
    const bool placing = g_igiActionMode == 9 && g_igiActiveZone == 0x25 && Mouse_IsCursorVisible();
    if (zoomed && placing)
        IgiDisp_DrawBuildingPlacementPreview();
    BattleEndDraw();
    if (Mouse_IsCursorVisible()) hud::drawOrders();
    strategic::draw();
    if (Mouse_IsCursorVisible()) {
        ranges::draw(placing);
    }

    if (g_igiMapDragMode == 1 && g_igiDragActive != 0) {
        int x1 = BattleScreenX((int)igi_34706a - g_mapViewX);
        int y1 = BattleScreenY((int)igi_34706c - g_mapViewY + 32);
        int x2 = g_igiMouseX;
        int y2 = g_igiMouseY;
        if (x1 > x2) {
            x2 = x1;
            x1 = g_igiMouseX;
        }
        if (y1 > y2) {
            y2 = y1;
            y1 = g_igiMouseY;
        }
        provisional_rectangle(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x1, y1, x2 - x1, y2 - y1, 0x5c);
    }

    if (!strategic::active() || Igievnt_HasSingleSelectedUnit()) {
        provisional_sub_6b7d0(iterBuf, g_igiSelectedUnits);
        while (auto unit = provisional_Iterate_06b7e0(iterBuf))
            provisional_sub_2ea60(unit, 0);
    }

    if (g_igiSelectedBuilding != 0) {
        Igidisp_DrawBuildingOverlay(g_igiSelectedBuilding, 0);
    }

    if (Mouse_IsCursorVisible()) hud::draw();
    if (g_igiActiveZone == 0x25 && Mouse_IsCursorVisible()) {
        if (!zoomed && g_igiActionMode == 9) {
            IgiDisp_DrawBuildingPlacementPreview();
        }
        if (g_igiOrderMode == 3) {
            g_igiMode3HoverTarget = provisional_Trail_c_routine_at_0x56f40(
                &g_igiPendingTrail, g_igiMouseTileX, g_igiMouseTileY);
        } else {
            g_igiMode3HoverTarget = 0;
        }

        const unsigned short px = MapView_ScreenToWorldX(g_igiMouseX);
        const unsigned short py = MapView_ScreenToWorldY(g_igiMouseY);
        provisional_mouse_unit_346f70 = strategic::pick(g_igiMouseX, g_igiMouseY);
        if (!provisional_mouse_unit_346f70) provisional_mouse_unit_346f70 = MapView_FindUnitAtPixel(px, py);
        provisional_mouse_building_346f74 = 0;

        if (g_igiMode3HoverTarget == 0 && g_igiActionMode != 9) {
            if (provisional_mouse_unit_346f70 != 0 &&
                (provisional_mouse_unit_346f70->visibleToTeam[g_viewTeam] != 0 ||
                 provisional_mouse_unit_346f70->teamIndex == (unsigned int)g_viewTeam)) {
                provisional_sub_2ea60(provisional_mouse_unit_346f70, 1);
            } else {
                provisional_mouse_unit_346f70 = 0;

                if (MapTile_IsVisible(((int)px + 12) / 24, ((int)py + 12) / 24, g_viewTeam)) {
                    Building *b = Build_GetAtPixel(px, py);
                    if (b != 0 && b->type != 0 && (b->type->flags & 0x100) &&
                        g_igiSelectionHasNonState2 && g_igiActionMode == 0) {
                        b = 0;
                    }
                    provisional_mouse_building_346f74 = b;
                } else {
                    provisional_mouse_building_346f74 = 0;
                }

                if (provisional_mouse_building_346f74 != 0) {
                    Igidisp_DrawBuildingOverlay(provisional_mouse_building_346f74, 1);
                }
            }
        } else {
            provisional_mouse_unit_346f70 = 0;
        }
    }

    if (!g_igiEventProcessed &&
        (igidisp_flag_343d91 ||
         ((g_igiActiveZone != 0x25 || provisional_mouse_unit_346f70 != 0 || provisional_mouse_building_346f74 != 0) &&
          g_igiLastHoverMouseX == g_igiMouseX &&
          g_igiLastHoverMouseY == g_igiMouseY))) {
        if (Timer_ReadMilliseconds() > g_igiHoverInfoExpireMs) {
            igidisp_flag_343d91 = 1;
        }
    } else {
        unsigned int now = Timer_ReadMilliseconds();
        igidisp_flag_343d91 = 0;
        g_igiHoverInfoExpireMs = g_tacticsInfoDelay + now;
    }

    if (g_igiBuildHighlightPending) {
        igidisp_flag_343d91 = 1;
        g_igiBuildHighlightPending = 0;
    }

    g_igiLastHoverMouseX = g_igiMouseX;
    g_igiLastHoverMouseY = g_igiMouseY;

    if (g_igiOrderMode == 3) {
        int selIdx;
        g_igiSelectedTrail = 0;
        if (ListBox_GetSelectedItem(g_igiTrailListBox, 0, 0, &selIdx) != -1 &&
            selIdx >= 0 && selIdx < 60) {
            g_igiSelectedTrail = (void *)g_teamData[g_viewTeam].globalTrailPtrs[selIdx];
        } else if (provisional_mouse_unit_346f70 != 0 &&
                   provisional_mouse_unit_346f70->teamIndex == (unsigned int)g_viewTeam) {
            if (provisional_mouse_unit_346f70->order == 9) {
                memcpy(&g_igiSelectedTrail, &provisional_mouse_unit_346f70->field6c, sizeof(g_igiSelectedTrail));
            } else {
                g_igiSelectedTrail = (void *)provisional_mouse_unit_346f70->trail;
            }
        } else if (Igievnt_HasSingleSelectedUnit()) {
            if (g_igiSelectedUnit->order == 9) {
                memcpy(&g_igiSelectedTrail, &g_igiSelectedUnit->field6c, sizeof(g_igiSelectedTrail));
            } else {
                g_igiSelectedTrail = (void *)g_igiSelectedUnit->trail;
            }
        }

        if (g_igiSelectedTrail != 0) {
            Igidisp_DrawWaypoints(g_igiSelectedTrail, 1);
        }
        if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0) != 0) {
            Igidisp_DrawWaypoints(&g_igiPendingTrail, 2);
        }
        if (g_igiSelectedWaypoint != 0) {
            Igidisp_DrawWaypoint(g_igiSelectedWaypoint, 2);
        }

    if (Mouse_IsCursorVisible()) hud::draw();
        if (g_igiActiveZone == 0x25 && Mouse_IsCursorVisible()) {
            if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0) == 0 && g_igiSelectedTrail != 0) {
                g_igiMode3HoverTarget = provisional_Trail_c_routine_at_0x56f40(
                    g_igiSelectedTrail, g_igiMouseTileX, g_igiMouseTileY);
            }
            if (g_igiMode3HoverTarget != 0 && g_igiSelectedWaypoint != g_igiMode3HoverTarget) {
                Igidisp_DrawWaypoint(g_igiMode3HoverTarget, 1);
            }
        }
    }

    for (int teamIdx = 0; teamIdx < 8; ++teamIdx) {
        int beaconActive = *reinterpret_cast<int *>(g_teamData[teamIdx].unknown210 + 0x30);
        int beaconTileX  = *reinterpret_cast<int *>(g_teamData[teamIdx].unknown210 + 0x34);
        int beaconTileY  = *reinterpret_cast<int *>(g_teamData[teamIdx].unknown210 + 0x38);
        if (beaconActive != 0 && Team_HasMutualRelationship(g_viewTeam, teamIdx, 4)) {
            int sx = BattleScreenX(beaconTileX * 24 - g_mapViewX);
            int sy = BattleScreenY(beaconTileY * 24 - g_mapViewY + 32);
            Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0, sx - 15, sy, sx + 15, sy, 0x16);
            Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0, sx, sy - 15, sx, sy + 15, 0x16);
            provisional_sub_5a900(sx - 15, sy - 15, provisional_sub_23d0(teamIdx), 0, 1, g_paletteRemaps, g_graphWorldClip, 0);
        }
    }

    if (igi_346a40 != 0) {
        if (Timer_ReadMilliseconds() > g_igiScreenMessages[0].expireMs) {
            for (int i = 1; i < igi_346a40; ++i) {
                strcpy(g_igiScreenMessages[i - 1].text, g_igiScreenMessages[i].text);
                g_igiScreenMessages[i - 1].expireMs = g_igiScreenMessages[i].expireMs;
            }
            if (igi_346a40 > 0) {
                --igi_346a40;
            }
        }
        for (int i = 0; i < igi_346a40; ++i) {
            int y = i * Font_GetHeight(1) + 50;
            int x = g_singleByteText ? 20 : 10;
            int width = g_singleByteText ? 0 : 0x1b0;
            provisional_sub_5a900(x, y, g_igiScreenMessages[i].text, width, 1, g_paletteRemaps, g_graphWorldClip, 0);
        }
    }

    int ticks = Endcond_GetRemainingTime(g_viewTeam);
    if (ticks != -1) {
        int totalSecs = ticks / 36;
        int hours = totalSecs / 3600;
        int mins = (totalSecs / 60) % 60;
        int secs = totalSecs % 60;
        char timeBuf[16];
        sprintf(timeBuf, DR_STR(g_igiCountdownFormat, "%02d:%02d:%02d"), hours, mins, secs);
        if (g_singleByteText != 0) {
            int y = 477 - Font_GetHeight(2);
            provisional_sub_5a900(364, y, timeBuf, 0, 2, g_paletteRemaps, 0, 0);
        } else {
            int y = 477 - Font_GetHeight(2);
            Font_DrawDigits(364, y, timeBuf);
        }
    }
}

}
