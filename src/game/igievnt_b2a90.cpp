#include "state_views.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0xb2a90, 0xb33e2) (2386 bytes).
// Source unit: Igievnt.c (anchored by assertion path strings at 0x1f9038 and 0x1f9074).
// Provisional types and names preserve retail field offsets, widths, and ABI.

#include <stdlib.h>
#include "building_full.h"
#include "unit.h"

struct ProvisionalZone {
    int id;
    int state;
    int type;
    unsigned short lx;
    unsigned short ly;
    unsigned short rx;
    unsigned short ry;
    unsigned short value;
    unsigned char dirty;
    unsigned char flag17;
    unsigned long argument;
    ProvisionalZone *nextactive;
    ProvisionalZone *prevactive;
    int btnState;
    unsigned char btnSize;
    unsigned char pad29[3];
    char label[32];
    int enabled;
#ifdef DR_PORT_LP64
    unsigned char unknown50[44];
#else
    unsigned char unknown50[36];
#endif
};

struct MinimapBounds {
    unsigned short x;
    unsigned short y;
    unsigned short width;
    unsigned short height;
};

struct TrailWaypointView {
    int kind;
    int x;
    int y;
    int field0c;
    TrailWaypointView *next;
    TrailWaypointView *previous;
};

struct TrailView {
    TrailWaypointView *head;
    TrailWaypointView *tail;
};

typedef BuildingType BuildingTypeView;
typedef Building BuildingView;
typedef SquadMember UnitView;

static inline int *unitBuildingPackagePtr(SquadMember *u) {
    // i386 +0xf8 -> LP64 offset 320 (just before morphUnitType at 328).
    return *reinterpret_cast<int **>(reinterpret_cast<unsigned char *>(u) + 320);
}

extern "C" {
// Bound functions (config/claims.json and config/bindings.json)
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall Ap_AssignPrimaryBuilding(BuildingView *bldg, int a2, int a3);
void __fastcall MapView_MovePosition(int dx, int dy);
int __fastcall Map_IsInteriorTile(int x, int y);
UnitView *__fastcall UnitList_GetFirst(void *list);
int __fastcall provisional_sub_56630(TrailView *trail, int a2, int a3, int a4, int a5);
void __fastcall Trail_AppendCopy(TrailView *dst, TrailView *src);
TrailWaypointView *__fastcall provisional_Trail_c_routine_at_0x56f40(TrailView *trail, int x, int y);
void __fastcall Effect_PlayAt(void *effect, int x, int y);
void __fastcall provisional_Buildid_064040(void *buildId);
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2);
void __fastcall Mouse_SetPosition(int x, int y);
void __fastcall Mouse_ShowCursor(void);
void __fastcall Mouse_HideCursor(void);
void __fastcall IgiDisp_RefreshPrimaryBuilding(int team, int typeId);

// Unbound functions (recorded in missing_bindings)
unsigned short __fastcall MapView_ScreenToWorldX(int x);
unsigned short __fastcall MapView_ScreenToWorldY(int y);
void __fastcall IgiEvnt_ScrollMap(int left, int right, int top, int bottom);
void __fastcall Igidisp_DrawWorldFrame(void);
void __fastcall BuildQueue_StartNextConstructOrder(BuildingView *bldg);
int __fastcall Unit_HasBuildingPackage(UnitView *unit);
void __fastcall f_ade00(int mode);
void __fastcall IgiEvnt_SetMfdMode(int a1);
void __fastcall IgiEvnt_SelectUnitsInBox(int tileX1, int tileY1, int tileX2, int tileY2, void *filterType);
void __fastcall IgiEvnt_DispatchMapClickAction(void);
void __fastcall Orders_QueueUnphase(int team, void *unitList);
void __fastcall Orders_QueueCommand64(int team, void *unitList);

// Bound globals (config/bindings.json)
extern int g_mapViewTileX;
extern int g_mapViewTileY;
extern int g_igiOrderMode;
extern int g_igiActionMode;
extern int g_igiMapDragMode;
extern int g_igiListDragMode;
extern char g_igiSelectedUnits[];
extern UnitView *g_igiSelectedUnit;
extern void *g_igiSelectedBuilding;
extern char g_igiSelectedBuildingId[];
extern ProvisionalZone zones[98];
extern int g_igiActiveZone;
extern int minimapOffsetX;
extern int minimapOffsetY;
extern MinimapBounds minimapBounds;
extern unsigned short g_igiSelectedBuildingIndex;
extern TrailWaypointView *g_igiSelectedWaypoint;
extern TrailView g_igiPendingTrail;
extern TrailView *g_igiSelectedTrail;
extern int g_viewTeam;
extern unsigned char g_apEnabledFlag;

// Unbound globals and string literals (recorded in missing_bindings)
extern char s_1f9034[];
extern char s_1f9038[];
extern char s_1f905c[];
extern char s_1f9074[];
extern void *g_msgPrimSel;
extern unsigned short g_igiDragAnchorX;
extern unsigned short g_igiDragAnchorY;
extern unsigned char g_igiDragActive;
extern unsigned char igi_343da4;
extern unsigned char igi_343daa;
extern unsigned short g_igiMouseTileX;
extern unsigned short g_igiMouseTileY;
extern int g_igiPollMouseX;
extern int g_igiPollMouseY;
extern int g_igiInputMouseX;
extern int g_igiInputMouseY;
extern int g_igiInputEventType;
extern int igi_346fcc;
extern unsigned short igi_346fd4;
extern unsigned short igi_346fd6;
extern unsigned short igi_346fd8;
extern unsigned short igi_346fda;
extern void *igi_346fdc;
extern BuildingView *igi_346fe0;
extern int igi_346fe4;
extern short igi_347060;
extern short igi_347062;
extern unsigned short igi_34706a;
extern unsigned short igi_34706c;
}

extern "C" void __fastcall provisional_Igievnt_c_routine_at_0xb2a90(int event)
{
    switch (event) {
    case 0:
        Igidisp_DrawWorldFrame();
        return;

    case 1:
        if (g_igiMapDragMode == 2) {
            if (g_igiActiveZone != 0x25) {
                Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
                g_igiMapDragMode = 0;
                if (g_igiDragActive) {
                    Mouse_SetPosition(g_igiDragAnchorX, g_igiDragAnchorY);
                    Mouse_ShowCursor();
                }
                return;
            }
            if (g_igiDragActive) {
                short dx = (short)(g_igiPollMouseX - 0xe0);
                short dy = (short)(g_igiPollMouseY - 0x100);
                dx = (short)(dx + (short)(dx / (short)5));
                dy = (short)(dy + (short)(dy / (short)5));

                if (abs((int)dx) < 0x14) {
                    igi_347060 = (short)(igi_347060 / 2);
                }
                if (abs((int)dy) < 0x14) {
                    igi_347062 = (short)(igi_347062 / 2);
                }
                if ((igi_347060 > 0 && dx < 0) || (igi_347060 < 0 && dx > 0)) {
                    igi_347060 = 0;
                }
                if ((igi_347062 > 0 && dy < 0) || (igi_347062 < 0 && dy > 0)) {
                    igi_347062 = 0;
                }

                igi_347060 = (short)(igi_347060 + dx);
                igi_347062 = (short)(igi_347062 + dy);
                MapView_MovePosition(igi_347060, igi_347062);
                Mouse_SetPosition(0xe0, 0x100);

                if (minimapOffsetX > g_mapViewTileX) {
                    minimapOffsetX = g_mapViewTileX;
                } else if (minimapOffsetX + (int)minimapBounds.width - 0x13 < g_mapViewTileX) {
                    minimapOffsetX = g_mapViewTileX - (int)minimapBounds.width + 0x13;
                }

                if (minimapOffsetY > g_mapViewTileY) {
                    minimapOffsetY = g_mapViewTileY;
                } else if (minimapOffsetY + (int)minimapBounds.height - 0x13 < g_mapViewTileY) {
                    minimapOffsetY = g_mapViewTileY - (int)minimapBounds.height + 0x13;
                }
                return;
            }
            if (abs(g_igiPollMouseX - (int)g_igiDragAnchorX) > 4 || abs(g_igiPollMouseY - (int)g_igiDragAnchorY) > 4) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_HideCursor();
                Mouse_SetPosition(0xe0, 0x100);
                igi_347060 = 0;
                igi_347062 = 0;
                g_igiDragActive = 1;
            }
            return;
        }
        if (g_igiMapDragMode == 1) {
            if (g_igiActiveZone != 0x25) {
                Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
                Mouse_ShowCursor();
                g_igiMapDragMode = 0;
                return;
            }
            if (g_igiDragActive) {
                IgiEvnt_ScrollMap(0, 0x1bf, 0x20, 0x1df);
                return;
            }
            if (abs(g_igiPollMouseX - (int)g_igiDragAnchorX) > 0xf || abs(g_igiPollMouseY - (int)g_igiDragAnchorY) > 0xf) {
                Mouse_HideCursor();
                g_igiDragActive = 1;
            }
            return;
        }
        if (g_igiListDragMode == 5) {
            if (g_igiActiveZone != 0x25 || !g_igiSelectedWaypoint) {
                Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
                Mouse_ShowCursor();
                g_igiListDragMode = 0;
                return;
            }
            if (g_igiDragActive) {
                IgiEvnt_ScrollMap(0, 0x1bf, 0x20, 0x1df);
                unsigned short y = g_igiMouseTileY;
                TrailWaypointView *wp = g_igiSelectedWaypoint;
                unsigned short x = g_igiMouseTileX;
                if (!wp) {
                    Game_Assert(0x92a, s_1f9038, s_1f9034);
                }
                if (!Map_IsInteriorTile((int)x, (int)y)) {
                    Game_Assert(0x92b, s_1f9074, s_1f905c);
                }
                if (!provisional_Trail_c_routine_at_0x56f40(&g_igiPendingTrail, (int)x, (int)y)) {
                    wp->x = (int)x;
                    wp->y = (int)y;
                }
                return;
            }
            if (abs(g_igiPollMouseX - (int)g_igiDragAnchorX) > 3 || abs(g_igiPollMouseY - (int)g_igiDragAnchorY) > 3) {
                Mouse_HideCursor();
                g_igiDragActive = 1;
            }
        }
        return;

    case 2:
        switch (g_igiInputEventType) {
        case 0x20:
            if (g_igiMapDragMode || g_igiListDragMode) {
                return;
            }
            Mouse_SetClipBounds(zones[0x25].lx, zones[0x25].ly, zones[0x25].rx, zones[0x25].ry);
            g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
            g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
            g_igiMapDragMode = 2;
            g_igiDragActive = 0;
            return;

        case 0x40:
            if (g_igiMapDragMode || g_igiListDragMode) {
                return;
            }
            Mouse_SetClipBounds(zones[0x25].lx, zones[0x25].ly, zones[0x25].rx, zones[0x25].ry);
            g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
            g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
            g_igiDragActive = 0;
            if (igi_346fe4) {
                if (g_igiSelectedTrail && !provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
                    g_igiSelectedWaypoint = provisional_Trail_c_routine_at_0x56f40(g_igiSelectedTrail, igi_346fd8, igi_346fda);
                    if (!g_igiSelectedWaypoint) {
                        g_igiListDragMode = 5;
                        return;
                    }
                    Trail_AppendCopy(&g_igiPendingTrail, g_igiSelectedTrail);
                }
                g_igiSelectedWaypoint = provisional_Trail_c_routine_at_0x56f40(&g_igiPendingTrail, igi_346fd8, igi_346fda);
                g_igiListDragMode = 5;
                return;
            }
            igi_34706a = igi_346fd4;
            igi_34706c = igi_346fd6;
            g_igiMapDragMode = 1;
            return;

        case 0x200:
            if (g_igiMapDragMode == 1) {
                Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
                if (g_igiDragActive) {
                    int x1 = igi_34706a;
                    int y1 = igi_34706c;
                    int x2 = MapView_ScreenToWorldX(g_igiPollMouseX);
                    int y2 = MapView_ScreenToWorldY(g_igiPollMouseY);
                    void *filterType = 0;
                    if ((igi_346fcc & 8) && g_igiSelectedUnit) {
                        filterType = g_igiSelectedUnit->type;
                    }
                    if (x1 > x2) {
                        int tmp = x1;
                        x1 = x2;
                        x2 = tmp;
                    }
                    if (y1 > y2) {
                        int tmp = y1;
                        y1 = y2;
                        y2 = tmp;
                    }
                    IgiEvnt_SelectUnitsInBox((x1 + 12) / 24, (y1 + 12) / 24, x2 / 24, y2 / 24, filterType);
                    Mouse_ShowCursor();
                } else {
                    IgiEvnt_DispatchMapClickAction();
                }
                g_igiMapDragMode = 0;
                return;
            }
            if (g_igiListDragMode == 5) {
                Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
                if (g_igiDragActive) {
                    Mouse_ShowCursor();
                }
                g_igiListDragMode = 0;
            }
            return;

        case 0x400:
            if (g_igiMapDragMode != 2) {
                return;
            }
            Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
            g_igiMapDragMode = 0;
            if (g_igiDragActive) {
                Mouse_SetPosition(g_igiDragAnchorX, g_igiDragAnchorY);
                Mouse_ShowCursor();
                return;
            }
            if (g_igiActionMode != 9) {
                if (g_igiOrderMode == 3 && g_igiSelectedWaypoint) {
                    g_igiSelectedWaypoint = 0;
                } else if (!g_igiSelectedUnit && !g_igiSelectedBuilding) {
                    IgiEvnt_SetMfdMode(1);
                } else {
                    UnitList_Reset((UnitList *)g_igiSelectedUnits);
                    g_igiSelectedUnit = UnitList_GetFirst(g_igiSelectedUnits);
                    provisional_Buildid_064040(g_igiSelectedBuildingId);
                    g_igiSelectedBuilding = 0;
                }
            }
            f_ade00(0);
            return;

        case 0x2000:
            if (!igi_346fdc) {
                BuildingView *bldg = igi_346fe0;
                if (!bldg) {
                    return;
                }
                if (bldg->team != g_viewTeam) {
                    return;
                }
                BuildingTypeView *btype = bldg->type;
                if (!(btype->flags & 0x40)) {
                    return;
                }
                if (!p_31794e[bldg->state]) {
                    return;
                }
                if (g_apEnabledFlag) {
                    Ap_AssignPrimaryBuilding(bldg, 1, 0);
                } else {
                    IgiDisp_RefreshPrimaryBuilding(g_viewTeam, btype->prereqId);
                    bldg->isPrimary = 1;
                }
                Effect_PlayAt(g_msgPrimSel, bldg->tileX, bldg->tileY);
                if (g_apEnabledFlag) {
                    BuildQueue_StartNextConstructOrder(bldg);
                }
                return;
            }
            if (UnitList_GetCount((UnitList *)g_igiSelectedUnits) != 1) {
                return;
            }
            if (!g_igiSelectedUnit) {
                return;
            }
            if (UnitList_GetCount((UnitList *)g_igiSelectedUnits) == 1 && Unit_HasBuildingPackage(g_igiSelectedUnit)) {
                f_ade00(9);
                g_igiSelectedBuildingIndex = (unsigned short)(*unitBuildingPackagePtr(g_igiSelectedUnit));
                return;
            }
            if (igi_343da4) {
                f_ade00(10);
                return;
            }
            if (igi_343daa) {
                Orders_QueueUnphase(g_viewTeam, g_igiSelectedUnits);
            } else {
                Orders_QueueCommand64(g_viewTeam, g_igiSelectedUnits);
            }
            return;
        }
        return;
    }
}
