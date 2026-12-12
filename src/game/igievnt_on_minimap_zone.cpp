#include <stdlib.h>

#include "igizone.h"
#include "retail_strings.h"

// Reconstruction of IgiEvnt_OnMinimapZone (GOG 2.1.0.46 DKREIGN.EXE,
// RVA 0xb33f0, 2175 bytes, profile vc42-squad).
// Source clues: D:\Dev\Projects\DarkReign\Igievnt.c (Game_Assert lines 144, 150, 152).
// Handles zone 0x24 (minimap) events: redraw (0), continuous drag/scroll polling (1),
// and mouse button input (2: RMB down/up for minimap pan or cancel/deselect,
// LMB down/up for viewport jump, unit move/attack orders, or trail waypoint placement).

struct IgiSoundRecord {
    unsigned char opaque[16];
};

struct IgiSoundSet {
    int count;                  // +0x00
    IgiSoundRecord records[4];  // +0x04
};

struct IgiUnitType {
#ifdef DR_PORT_LP64
    unsigned char pad00[348];
#else
    unsigned char pad00[0x14c];
#endif
    IgiSoundSet orderSounds;    // +0x14c (LP64: 348)
};

struct IgiUnit {
    IgiUnitType *type;          // +0x00
    int id;                     // +0x04 (LP64: 8)
};

struct IgiBuilding {
#ifdef DR_PORT_LP64
    unsigned char pad00[144];
#else
    unsigned char pad00[0x4c];
#endif
    int id;                     // +0x4c (LP64: 144)
};

struct IgiUnitList {
#ifdef DR_PORT_LP64
    unsigned char opaque[24];
#else
    unsigned char opaque[12];
#endif
};

struct MinimapBounds {
    unsigned short x;           // +0x00 (RVA 0x34713c)
    unsigned short y;           // +0x02 (RVA 0x34713e)
    unsigned short width;       // +0x04 (RVA 0x347140)
    unsigned short height;      // +0x06 (RVA 0x347142)
};

extern "C" {

// Callees (claims / bindings)
void __fastcall Game_Assert(int line, const char *file, const char *cond);               // RVA 0x28740
void __fastcall Igidisp_DrawZone(int zoneId);                                            // RVA 0x2cb50
unsigned short __fastcall Minimap_ScreenToTileX(int screenX);                            // RVA 0x2bdd0
unsigned short __fastcall Minimap_ScreenToTileY(int screenY);                            // RVA 0x2be00
int __fastcall Sound_PlayRecord(IgiSoundRecord *record, unsigned long unitId);           // RVA 0x33a00
void __fastcall MapView_SetPosition(int x, int y);                                       // RVA 0x3dca0
void __fastcall UnitList_Reset(IgiUnitList *list);                                       // RVA 0x540d0
IgiUnit *__fastcall UnitList_GetFirst(IgiUnitList *list);                                // RVA 0x54250
void *__fastcall provisional_sub_56630(void *trail, int a, int b, int c, int d);                 // RVA 0x56630
void *__fastcall provisional_Trail_GetTail(void *trail, int a, int b, int c, int d);                 // RVA 0x566a0
void *__fastcall Trail_InsertWaypoint(void *trail, void *afterNode, int mode,
                                      int tileX, int tileY, int flags);                  // RVA 0x567f0
void __fastcall Trail_AppendCopy(void *dstTrail, void *srcTrail);                        // RVA 0x56c80
int __fastcall provisional_Trail_c_routine_at_0x56f40(void *trail, int tileX, int tileY); // RVA 0x56f40
void __fastcall provisional_Buildid_064040(void *buildId);                               // RVA 0x64040
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2);                     // RVA 0x85f60
void __fastcall Mouse_SetPosition(int x, int y);                                         // RVA 0x85fe0
void __fastcall Mouse_ShowCursor(void);                                                  // RVA 0x86d70
void __fastcall Mouse_HideCursor(void);                                                  // RVA 0x86d90
int __fastcall Random_NextClockSeeded(int limit);                                        // RVA 0x946d0
void __fastcall IgiEvnt_SetMode(int mode);                                               // RVA 0xade00
void __fastcall IgiEvnt_SetMfdMode(int mode);                                            // RVA 0xae2f0
void __fastcall provisional_Orders_c_routine_at_0xd2270(int team, IgiUnitList *units,
                                                        int tileX, int tileY, int flag); // RVA 0xd2270
void __fastcall provisional_Orders_c_routine_at_0xd2440(int team, IgiUnitList *units,
                                                        int tileX, int tileY, int flag); // RVA 0xd2440
void __fastcall provisional_Orders_c_routine_at_0xd2e90(int team, IgiUnitList *units,
                                                        unsigned long targetId, int flag); // RVA 0xd2e90
void __fastcall provisional_Orders_c_routine_at_0xd3050(int team, IgiUnitList *units,
                                                        unsigned long targetId, int flag); // RVA 0xd3050

// Bound globals (config/bindings.json)
extern int g_mapViewX;                          // RVA 0x1d3df0
extern int g_mapViewY;                          // RVA 0x1d3df4
extern int g_mapViewTileX;                      // RVA 0x1d3df8
extern int g_mapViewTileY;                      // RVA 0x1d3dfc
extern int g_igiOrderMode;                    // RVA 0x343ce0
extern int g_igiActionMode;                     // RVA 0x343ce4
extern int g_igiMapDragMode;                    // RVA 0x343ce8
extern int g_igiListDragMode;                   // RVA 0x343cec
extern unsigned short g_igiDragAnchorX;         // RVA 0x343cf0
extern unsigned short g_igiDragAnchorY;         // RVA 0x343cf2
extern unsigned char g_igiDragActive;           // RVA 0x343cf4
extern IgiUnitList g_igiSelectedUnits;          // RVA 0x343cfc
extern IgiUnit *g_igiSelectedUnit;          // RVA 0x343d80
extern IgiBuilding *g_igiSelectedBuilding;      // RVA 0x343d84
extern unsigned char g_igiSelectedBuildingId[8];// RVA 0x343d88
extern int g_igiPollMouseX;                     // RVA 0x346fac
extern int g_igiPollMouseY;                     // RVA 0x346fb0
extern int g_igiInputMouseX;                    // RVA 0x346fb8
extern int g_igiInputMouseY;                    // RVA 0x346fbc
extern int g_igiInputEventType;                 // RVA 0x346fc0
extern int igi_346fcc;                          // RVA 0x346fcc (modifier bitmask: 3=Shift)
extern unsigned short igi_346fd8;               // RVA 0x346fd8 (mouse tile X)
extern unsigned short igi_346fda;               // RVA 0x346fda (mouse tile Y)
extern IgiUnit *igi_346fdc;                     // RVA 0x346fdc (hovered unit)
extern IgiBuilding *igi_346fe0;                 // RVA 0x346fe0 (hovered building)
extern int minimapOffsetX;                      // RVA 0x347134
extern int minimapOffsetY;                      // RVA 0x347138
extern MinimapBounds minimapBounds;             // RVA 0x34713c (width +4, height +6)
extern void *g_igiSelectedWaypoint;             // RVA 0x347278
extern unsigned char g_igiPendingTrail[16];     // RVA 0x347284
extern void *g_igiSelectedTrail;                // RVA 0x34728c
extern unsigned char g_igiTrailCreateFlag;      // RVA 0x347294
extern int g_viewTeam;                          // RVA 0x34d664

// Bound .data strings (config/bindings.json)
extern const char g_igiAssertCondSoundSet[];      // RVA 0x1f8550: "s"
extern const char g_igiEvntAssertFileLine144[];   // RVA 0x1f8554: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundSetCount[]; // RVA 0x1f8578: "s->count <= UNITTYPE_MAXSNDSET"
extern const char g_igiEvntAssertFileLine150[];   // RVA 0x1f8598: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundPlayNum[];  // RVA 0x1f85bc: "playnum < s->count && playnum >= 0"
extern const char g_igiEvntAssertFileLine152[];   // RVA 0x1f85e0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"

static inline void PlaySoundSetForUnit(IgiSoundSet *s, unsigned long unitId)
{
    if (!s) {
        DR_ASSERT_AT(144, g_igiEvntAssertFileLine144, g_igiAssertCondSoundSet, "s");
    }
    if (s->count > 0) {
        int playnum;
        if (s->count > 4) {
            DR_ASSERT_AT(150, g_igiEvntAssertFileLine150, g_igiAssertCondSoundSetCount,
                         "s->count <= UNITTYPE_MAXSNDSET");
        }
        playnum = Random_NextClockSeeded(s->count);
        if (playnum >= s->count || playnum < 0) {
            DR_ASSERT_AT(152, g_igiEvntAssertFileLine152, g_igiAssertCondSoundPlayNum,
                         "playnum < s->count && playnum >= 0");
        }
        Sound_PlayRecord(&s->records[playnum], unitId);
    }
}

void __fastcall IgiEvnt_OnMinimapZone(int event)
{
    if (event == 0) {
        IgiZone_Invalidate(0x24);
        Igidisp_DrawZone(0x24);
        return;
    }

    if (event == 1) {
        if (g_igiMapDragMode == 3) {
            if (g_igiDragActive) {
                int lx = zones[0x24].lx;
                int rx = zones[0x24].rx;
                int ly = zones[0x24].ly;
                int ry = zones[0x24].ry;
                int centerX = lx + (rx - lx + 1) / 2;
                int centerY = ly + (ry - ly + 1) / 2;
                minimapOffsetX += g_igiPollMouseX - centerX;
                minimapOffsetY += g_igiPollMouseY - centerY;
                Mouse_SetPosition(centerX, centerY);
            } else if (abs(g_igiPollMouseX - (int)g_igiDragAnchorX) > 2 ||
                       abs(g_igiPollMouseY - (int)g_igiDragAnchorY) > 2) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_HideCursor();
                Mouse_SetPosition(zones[0x24].lx + (zones[0x24].rx - zones[0x24].lx + 1) / 2,
                                  zones[0x24].ly + (zones[0x24].ry - zones[0x24].ly + 1) / 2);
                g_igiDragActive = 1;
            }
        } else if (g_igiMapDragMode == 4) {
            if (g_igiDragActive) {
                int newX = ((int)Minimap_ScreenToTileX(g_igiPollMouseX) - 9) * 24;
                int newY = ((int)Minimap_ScreenToTileY(g_igiPollMouseY) - 9) * 24;
                if (newX != g_mapViewX || newY != g_mapViewY) {
                    MapView_SetPosition(newX, newY);
                }
                if (minimapOffsetX > g_mapViewTileX) {
                    minimapOffsetX = g_mapViewTileX;
                } else if (minimapOffsetX + (int)minimapBounds.width - 19 < g_mapViewTileX) {
                    minimapOffsetX = g_mapViewTileX - (int)minimapBounds.width + 19;
                }
                if (minimapOffsetY > g_mapViewTileY) {
                    minimapOffsetY = g_mapViewTileY;
                } else if (minimapOffsetY + (int)minimapBounds.height - 19 < g_mapViewTileY) {
                    minimapOffsetY = g_mapViewTileY - (int)minimapBounds.height + 19;
                }
            } else if (abs(g_igiPollMouseX - (int)g_igiDragAnchorX) > 3 ||
                       abs(g_igiPollMouseY - (int)g_igiDragAnchorY) > 3) {
                g_igiDragActive = 1;
            }
        }
        return;
    }

    if (event == 2) {
        switch (g_igiInputEventType) {
        case 0x20:
            if (!g_igiMapDragMode && !g_igiListDragMode) {
                Mouse_SetClipBounds(zones[0x24].lx, zones[0x24].ly,
                                    zones[0x24].rx, zones[0x24].ry);
                g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
                g_igiMapDragMode = 3;
                g_igiDragActive = 0;
            }
            break;

        case 0x40:
            if (!g_igiMapDragMode && !g_igiListDragMode) {
                Mouse_SetClipBounds(zones[0x24].lx, zones[0x24].ly,
                                    zones[0x24].rx, zones[0x24].ry);
                g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
                g_igiMapDragMode = 4;
                g_igiDragActive = 0;
                if ((igi_346fcc & 3) != 0 || (!g_igiSelectedUnit && !g_igiActionMode)) {
                    g_igiDragActive = 1;
                }
            }
            break;

        case 0x200:
            if (g_igiMapDragMode == 4) {
                Mouse_SetClipBounds(0, 0, 639, 479);
                g_igiMapDragMode = 0;
                if (!g_igiDragActive) {
                    switch (g_igiActionMode) {
                    case 0:
                    case 1:
                    case 2:
                        if (g_igiSelectedUnit) {
                            PlaySoundSetForUnit(&g_igiSelectedUnit->type->orderSounds,
                                                g_igiSelectedUnit->id);
                            provisional_Orders_c_routine_at_0xd2270(
                                g_viewTeam, &g_igiSelectedUnits,
                                igi_346fd8, igi_346fda, g_igiActionMode == 3);
                        }
                        IgiEvnt_SetMode(0);
                        break;

                    case 3:
                    case 4:
                        if (g_igiSelectedUnit) {
                            PlaySoundSetForUnit(&g_igiSelectedUnit->type->orderSounds,
                                                g_igiSelectedUnit->id);
                            if (igi_346fdc) {
                                int flag = (g_igiActionMode == 3) ? 0
                                         : (g_igiActionMode == 4) ? 1 : 2;
                                provisional_Orders_c_routine_at_0xd2e90(
                                    g_viewTeam, &g_igiSelectedUnits, igi_346fdc->id, flag);
                            } else if (igi_346fe0) {
                                int flag = (g_igiActionMode == 3) ? 0
                                         : (g_igiActionMode == 4) ? 1 : 2;
                                provisional_Orders_c_routine_at_0xd3050(
                                    g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id, flag);
                            } else {
                                int flag = (g_igiActionMode == 3) ? 0
                                         : (g_igiActionMode == 4) ? 1 : 2;
                                provisional_Orders_c_routine_at_0xd2440(
                                    g_viewTeam, &g_igiSelectedUnits,
                                    igi_346fd8, igi_346fda, flag);
                            }
                        }
                        IgiEvnt_SetMode(0);
                        break;

                    case 6:
                        {
                            unsigned short tileX = igi_346fd8;
                            unsigned short tileY = igi_346fda;
                            if (!g_igiTrailCreateFlag && g_igiSelectedTrail &&
                                !provisional_sub_56630(g_igiPendingTrail, 0, 0, 0, 0)) {
                                Trail_AppendCopy(g_igiPendingTrail, g_igiSelectedTrail);
                                g_igiSelectedWaypoint = provisional_Trail_GetTail(g_igiPendingTrail, 0, 0, 0, 0);
                            }
                            if (!provisional_Trail_c_routine_at_0x56f40(g_igiPendingTrail, tileX, tileY)) {
                                g_igiSelectedWaypoint = Trail_InsertWaypoint(
                                    g_igiPendingTrail, g_igiSelectedWaypoint, 0, tileX, tileY, 0);
                            }
                        }
                        break;

                    case 7:
                        {
                            unsigned short tileX = igi_346fd8;
                            unsigned short tileY = igi_346fda;
                            if (g_igiSelectedTrail &&
                                !provisional_sub_56630(g_igiPendingTrail, 0, 0, 0, 0)) {
                                Trail_AppendCopy(g_igiPendingTrail, g_igiSelectedTrail);
                                g_igiSelectedWaypoint = provisional_Trail_GetTail(g_igiPendingTrail, 0, 0, 0, 0);
                            }
                            if (provisional_sub_56630(g_igiPendingTrail, 0, 0, 0, 0) &&
                                !provisional_Trail_c_routine_at_0x56f40(g_igiPendingTrail, tileX, tileY)) {
                                g_igiSelectedWaypoint = Trail_InsertWaypoint(
                                    g_igiPendingTrail, g_igiSelectedWaypoint, 1, tileX, tileY, 0);
                            }
                        }
                        break;
                    }
                }
            }
            break;

        case 0x400:
            if (g_igiMapDragMode == 3) {
                Mouse_SetClipBounds(0, 0, 639, 479);
                g_igiMapDragMode = 0;
                if (g_igiDragActive) {
                    Mouse_SetPosition(g_igiDragAnchorX, g_igiDragAnchorY);
                    Mouse_ShowCursor();
                } else if (g_igiActionMode == 9) {
                    IgiEvnt_SetMode(0);
                } else if (g_igiOrderMode == 3 && g_igiSelectedWaypoint) {
                    g_igiSelectedWaypoint = 0;
                    IgiEvnt_SetMode(0);
                } else if (!g_igiSelectedUnit && !g_igiSelectedBuilding) {
                    IgiEvnt_SetMfdMode(1);
                    IgiEvnt_SetMode(0);
                } else {
                    UnitList_Reset(&g_igiSelectedUnits);
                    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
                    provisional_Buildid_064040(g_igiSelectedBuildingId);
                    g_igiSelectedBuilding = 0;
                    IgiEvnt_SetMode(0);
                }
            }
            break;
        }
    }
}

} // extern "C"
