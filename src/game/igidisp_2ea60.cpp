#include "control_group.h"
#include "battle_camera.h"
#include <stdio.h>
#include <string.h>
#include "building_id.h"
#include "graph_draw.h"
#include "sortdisp.h"
#include "sprite.h"
#include "team_data.h"

#include <stddef.h>

struct UnitPartView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[144];
#else
    unsigned char unknown00[0x64];
#endif
    SortDisplayElement *display;
};

struct SideBarInfo {
    int maxVal;
    int unknown04;
    int unknown08;
};

struct UnitTypeView {
    int index;
    char name[64];
    char symbol[64];
#ifdef DR_PORT_LP64
    unsigned char unknown84[428 - 0x84];
#else
    unsigned char unknown84[0x19c - 0x84];
#endif
    int maxHealth;
    unsigned char unknown1a0[0x1ac - 0x1a0];
    unsigned char field_1ac;
    unsigned char unknown1ad[2];
    unsigned char field_1af;
    unsigned char field_1b0;
    unsigned char unknown1b1[0xca8 - 0x1b1];
    SideBarInfo sideBar[2];
    unsigned char unknowncc0[0xce4 - 0xcc0];
    unsigned int flags;
    unsigned char unknownce8[0xd98 - 0xce8];
    int field_d98;
    unsigned char unknownd9c[0xde0 - 0xd9c];
    int field_de0;
    unsigned char unknownde4[0xdf8 - 0xde4];
    int field_df8;
#ifdef DR_PORT_LP64
    unsigned char unknowndfc[0xee8 - 0xdfc + 4];
#else
    unsigned char unknowndfc[0xee8 - 0xdfc];
#endif
    int field_ee8;
};

struct UnitView {
    UnitTypeView *type;
#ifdef DR_PORT_LP64
    unsigned char unknown04[24 - 8];
#else
    unsigned char unknown04[0x10 - 0x04];
#endif
    unsigned char teamIndex;
    unsigned char unknown11[7];
    unsigned int flags;
#ifdef DR_PORT_LP64
    unsigned char unknown1c[76 - 36];
#else
    unsigned char unknown1c[0x40 - 0x1c];
#endif
    int sideBarVal[2];
#ifdef DR_PORT_LP64
    unsigned char unknown48[296 - 84];
#else
    unsigned char unknown48[0xe0 - 0x48];
#endif
    int health;
    unsigned char unknowne4[4];
    int field_e8;
    int field_ec;
#ifdef DR_PORT_LP64
    unsigned char unknownf0[336 - 312];
#else
    unsigned char unknownf0[0x100 - 0xf0];
#endif
    int field_100;
    int field_104;
    int field_108;
#ifdef DR_PORT_LP64
    unsigned char unknown10c_pad[4];
#endif
    int field_10c;
#ifdef DR_PORT_LP64
    unsigned char unknown110[400 - 356];
#else
    unsigned char unknown110[0x12c - 0x110];
#endif
    int tileX;
    int tileY;
    int pixelX;
    int pixelY;
    unsigned char unknown13c[0x15c - 0x13c];
    unsigned char field_15c[0x170 - 0x15c];
#ifdef DR_PORT_LP64
    unsigned char unknown170_pad[488 - 468];
#endif
    BuildId buildId;
#ifdef DR_PORT_LP64
    unsigned char unknown178[584 - 504];
#else
    unsigned char unknown178[0x1d0 - 0x178];
#endif
    int tileX2;
    int tileY2;
#ifdef DR_PORT_LP64
    unsigned char unknown1d8[704 - 592];
#else
    unsigned char unknown1d8[0x218 - 0x1d8];
#endif
    UnitPartView *basepart;
#ifdef DR_PORT_LP64
    unsigned char unknown21c[944 - 712];
#else
    unsigned char unknown21c[0x2d8 - 0x21c];
#endif
    int field_2d8;
#ifdef DR_PORT_LP64
    unsigned char homeRest[12];
#endif
    unsigned char groups[10];
};
#ifdef DR_PORT_LP64
static_assert(offsetof(UnitPartView, display) == 144, "UnitPartView::display");
static_assert(offsetof(UnitTypeView, maxHealth) == 428, "UnitTypeView::maxHealth");
static_assert(offsetof(UnitTypeView, flags) == 3316, "UnitTypeView::flags");
static_assert(offsetof(UnitView, teamIndex) == 24, "UnitView::teamIndex");
static_assert(offsetof(UnitView, flags) == 32, "UnitView::flags");
static_assert(offsetof(UnitView, health) == 296, "UnitView::health");
static_assert(offsetof(UnitView, tileX) == 400, "UnitView::tileX");
static_assert(offsetof(UnitView, buildId) == 488, "UnitView::buildId");
static_assert(offsetof(UnitView, basepart) == 704, "UnitView::basepart");
static_assert(offsetof(UnitView, field_2d8) == 944, "UnitView::field_2d8");
static_assert(offsetof(UnitView, groups) == groupOffset, "UnitView::groups");
#endif

extern "C" {
extern int g_mapViewTileX;
extern int g_mapViewTileY;
extern int g_mapViewRemainderX;
extern int g_mapViewRemainderY;
extern GraphClipRect *g_graphWorldClip;
extern unsigned char g_paletteRemaps[];
extern int g_viewTeam;
extern UnitView *g_igiSelectedUnit;
extern unsigned char igidisp_flag_343d91;
extern int g_healthLevelLow;
extern int g_healthLevelMedium;

/* Unbound globals (missing from config/bindings.json; recorded in result.json) */
extern char igidisp_textBuf_217500[260];
extern int igidisp_slotStartX_217604;
extern int igidisp_boxColor_217608;
extern int igidisp_boxHeight_21760c;
extern int igidisp_topY_217d98;
extern int igidisp_slotWidth_217da8;
extern int igidisp_slotIndex_21809c;
extern int igidisp_slotStep_2180a4;
extern int igidisp_barHalfWidth_2180a8;
extern int igidisp_halfWidth_2180b0;
extern int igidisp_centerX_2180b4;
extern unsigned char igidisp_debugFlags_347914;

/* String literals */
extern const char retail_source_path_001d0a9c[];
extern const char retail_source_path_001d12bc[];
extern const char igidisp_assertUnit_1d0a98[];
extern const char igidisp_assertDisplay_1d12a4[];
extern const char igidisp_fmtName_1d12e0[];
extern const char igidisp_fmtGroup_1d12e8[];
extern const char igidisp_strMultiGroup_1d12ec[];
extern const char igidisp_fmtHealthAmmo_1d12f0[];
extern const char igidisp_fmtByte_1d12f8[];
extern const char igidisp_fmtTransport_1d12fc[];

/* Known engine callees */
int __fastcall Team_GetRelationship(int first, int second);
int __fastcall Sprite_GetWidth(const Sprite *sprite);
int __fastcall Sprite_GetHeight(const Sprite *sprite);
int __fastcall Sprite_GetFrameOffsets(Sprite *sprite, int variant, int frame, int rotation, int *x, int *y);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
UnitView *__fastcall UnitList_GetFirst(void *list);
int __fastcall Font_MeasureText(const unsigned char *text, int index);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int a4, int a5,
                                      const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *bmp);
int __fastcall Unit_SumPartWeaponCounters(UnitView *u);
int __fastcall Unit_SumPartWeaponField(UnitView *u);
Sprite *__fastcall SortDisplay_GetSprite(SortDisplayElement *element);
int __fastcall SortDisplay_GetFrame(SortDisplayElement *element);
int __fastcall SortDisplay_GetDirection(SortDisplayElement *element);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bmp, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                                     int x, int y, int w, int h, int color);
void __fastcall provisional_rectangle(GraphBitmap *bmp, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                                      int x, int y, int w, int h, int color);
void __fastcall Graph_DrawLine(GraphBitmap *bmp, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                               int x1, int y1, int x2, int y2, int color);

/* Unbound engine callees (missing from config/bindings.json; recorded in result.json) */
void __fastcall Igidisp_DrawVerticalBar(int x, int y, int w, int h, int cur, int maxVal,
                                      int color, const GraphClipRect *clip);
void __fastcall Igidisp_DrawHorizontalBar(int x, int y, int w, int h, int cur, int maxVal,
                                      int flag, int color, const GraphClipRect *clip);
void __fastcall Igidisp_DrawBuildingOverlay(Building *b, unsigned char highlight);
int __fastcall Unit_GetTransportPassengerCount(UnitView *u);
}

extern "C" int __fastcall Igievnt_HasSingleSelectedUnit();

// The strategic overlay shares the legacy group numbering and multi-group marker.
extern "C" int IgiDisp_ControlGroup(const void *unit) {
    auto u = static_cast<const UnitView *>(unit);
    int group = -1;
    for (int i = 0; i < 10 && group != -2; ++i) {
        if (u->groups[i]) {
            if (group == -1) {
                group = i;
            } else {
                group = -2;
            }
        }
    }

    return group;
}

extern "C" void __fastcall provisional_sub_2ea60(UnitView *u, unsigned char highlight) {
    Building *building = BuildId_Get(&u->buildId);
    if (building) {
        Igidisp_DrawBuildingOverlay(building, highlight);
        return;
    }

    if (!u) {
        Game_Assert(590, retail_source_path_001d0a9c, igidisp_assertUnit_1d0a98);
    }

    int tx1 = u->tileX;
    int ty1 = u->tileY;
    int tx2 = u->tileX2;
    int ty2 = u->tileY2;
    if ((tx1 < g_mapViewTileX || tx1 > g_mapViewTileX + BattleTilesX() ||
         ty1 < g_mapViewTileY || ty1 > g_mapViewTileY + BattleTiles()) &&
        (tx2 < g_mapViewTileX || tx2 > g_mapViewTileX + BattleTilesX() ||
         ty2 < g_mapViewTileY || ty2 > g_mapViewTileY + BattleTiles())) {
        return;
    }

    UnitTypeView *type = u->type;
    igidisp_boxColor_217608 = 0;

    int team = u->teamIndex;
    if (g_viewTeam == team) {
        int *teamField260 = (int *)(g_teamData[team].unknown254 + 0x0c);
        int *teamField264 = (int *)(g_teamData[team].unknown254 + 0x10);
        if ((u->flags & 0x80) && (!(*teamField260) || (*teamField264))) {
            if (highlight || u == g_igiSelectedUnit) {
                igidisp_boxColor_217608 = 15;
            } else {
                igidisp_boxColor_217608 = 93;
            }
        } else {
            igidisp_boxColor_217608 = 138;
        }
    } else {
        switch (Team_GetRelationship(g_viewTeam, team)) {
        case 1:
            igidisp_boxColor_217608 = 22;
            break;
        case 2:
            igidisp_boxColor_217608 = 24;
            break;
        case 4:
            igidisp_boxColor_217608 = 138;
            break;
        }
    }

    if (!u->basepart->display) {
        Game_Assert(4111, retail_source_path_001d12bc, igidisp_assertDisplay_1d12a4);
    }

    int sprWidth = Sprite_GetWidth(SortDisplay_GetSprite(u->basepart->display));
    int sprHeight = Sprite_GetHeight(SortDisplay_GetSprite(u->basepart->display));
    int offX, offY;
    SortDisplayElement *disp = u->basepart->display;
    Sprite_GetFrameOffsets(
        SortDisplay_GetSprite(disp),
        0,
        SortDisplay_GetFrame(disp),
        SortDisplay_GetDirection(disp),
        &offX,
        &offY);

    int halfW = sprWidth / 2;
    igidisp_centerX_2180b4 = u->pixelX - g_mapViewTileX * 24 - g_mapViewRemainderX - offX + halfW;
    igidisp_halfWidth_2180b0 = halfW;
    igidisp_topY_217d98 = u->pixelY - g_mapViewTileY * 24 - g_mapViewRemainderY - offY + 28;
    igidisp_boxHeight_21760c = sprHeight + 4;
    igidisp_barHalfWidth_2180a8 = (halfW / 3) * 2;

    int healthColor;
    if (u->field_10c) {
        healthColor = 27;
    } else if (type->maxHealth > 0 &&
               (g_healthLevelMedium * type->maxHealth) / 100 >= u->health) {
        if ((g_healthLevelLow * type->maxHealth) / 100 < u->health) {
            healthColor = 24;
        } else {
            healthColor = 22;
        }
    } else {
        healthColor = 25;
    }

    // At distant scales a group can have only eight screen pixels per
    // unit. Use a compact life bar and two selection ticks for each member.
    // Hovering or selecting a single unit still shows its full status.
    if (BattleSpan() >= 672 && !highlight && !Igievnt_HasSingleSelectedUnit()) {
        const int cx = BattleScreenX(igidisp_centerX_2180b4);
        const int top = BattleScreenY(igidisp_topY_217d98);
        const int radius = (24 * BattleSize / BattleSpan() - 1) / 2;
        Igidisp_DrawHorizontalBar(cx - radius, top, 2 * radius + 1, 3, u->health,
                                  type->maxHealth, 1, healthColor, g_graphWorldClip);
        for (int side = -1; side <= 1; side += 2)
            Graph_FillBitmapRect(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                                 cx + side * radius, top + 3, 1, 2, igidisp_boxColor_217608);
        return;
    }

    BattleSelectionBox(igidisp_centerX_2180b4, igidisp_topY_217d98, igidisp_halfWidth_2180b0,
                       igidisp_boxHeight_21760c, igidisp_barHalfWidth_2180a8);
    if (highlight && igidisp_flag_343d91) {
        sprintf(igidisp_textBuf_217500, igidisp_fmtName_1d12e0, type->symbol);
        int textY = igidisp_topY_217d98 - 14;
        int textW = Font_MeasureText((const unsigned char *)igidisp_textBuf_217500, 1);
        provisional_sub_5a900(
            igidisp_centerX_2180b4 - textW / 2,
            textY,
            (const unsigned char *)igidisp_textBuf_217500,
            0, 1, g_paletteRemaps, g_graphWorldClip, 0);
    }

    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + 1,
                   igidisp_centerX_2180b4 - igidisp_barHalfWidth_2180a8 - 1,
                   igidisp_topY_217d98 + 1,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + 1,
                   igidisp_centerX_2180b4 + igidisp_barHalfWidth_2180a8 + 1,
                   igidisp_topY_217d98 + 1,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + 2,
                   igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + 8,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + 2,
                   igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + 8,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c + 2,
                   igidisp_centerX_2180b4 - igidisp_barHalfWidth_2180a8 - 1,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c + 2,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c + 2,
                   igidisp_centerX_2180b4 + igidisp_barHalfWidth_2180a8 + 1,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c + 2,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c + 1,
                   igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c - 5,
                   igidisp_boxColor_217608);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c + 1,
                   igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0,
                   igidisp_topY_217d98 + igidisp_boxHeight_21760c - 5,
                   igidisp_boxColor_217608);

    Igidisp_DrawHorizontalBar(
        igidisp_centerX_2180b4 - igidisp_barHalfWidth_2180a8,
        igidisp_topY_217d98,
        igidisp_barHalfWidth_2180a8 * 2 + 1,
        4,
        u->health,
        type->maxHealth,
        1,
        healthColor,
        g_graphWorldClip);

    int subCur = 0;
    int subMax = 0;
    int subColor = 0;
    if (g_viewTeam == u->teamIndex || Team_HasMutualRelationship(u->teamIndex, g_viewTeam, 4)) {
        UnitTypeView *t = u->type;
        if (t->field_d98 == 1) {
            subCur = u->field_e8;
            subMax = t->field_de0;
            subColor = 27;
        } else if (t->flags & 0x20) {
            subMax = t->field_df8;
            subCur = subMax - u->field_2d8;
            subColor = 93;
        } else if ((t->flags & 0x400000) && (u->flags & 0x20)) {
            subMax = t->field_ee8;
            subCur = subMax - u->field_ec;
            subColor = 93;
        } else {
            subCur = Unit_SumPartWeaponCounters(u);
            subMax = Unit_SumPartWeaponField(u);
            subColor = 26;
        }
    }

    if (subMax == 0) {
        Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                       igidisp_centerX_2180b4 - igidisp_barHalfWidth_2180a8,
                       igidisp_topY_217d98 + igidisp_boxHeight_21760c + 2,
                       igidisp_centerX_2180b4 + igidisp_barHalfWidth_2180a8,
                       igidisp_topY_217d98 + igidisp_boxHeight_21760c + 2,
                       igidisp_boxColor_217608);
    } else {
        Igidisp_DrawHorizontalBar(
            igidisp_centerX_2180b4 - igidisp_barHalfWidth_2180a8,
            igidisp_topY_217d98 + igidisp_boxHeight_21760c,
            igidisp_barHalfWidth_2180a8 * 2 + 1,
            4,
            subCur,
            subMax,
            0,
            subColor,
            g_graphWorldClip);
    }

    if (u->teamIndex == g_viewTeam) {
        int sideIdx = (u->sideBarVal[1] != 0) ? 1 : 0;
        int sideMax = type->sideBar[sideIdx].maxVal;
        if (sideMax != 0) {
            Igidisp_DrawVerticalBar(
                igidisp_centerX_2180b4 - igidisp_halfWidth_2180b0 - 1,
                igidisp_topY_217d98 + 9,
                4,
                igidisp_boxHeight_21760c - 14,
                u->sideBarVal[sideIdx],
                sideMax,
                (sideIdx == 0) ? 26 : 24,
                g_graphWorldClip);
        }

        if (u->field_100 == 1) {
            if (Unit_GetTransportPassengerCount(u) > 0) {
                UnitView *passenger = UnitList_GetFirst(u->field_15c);
                if (passenger) {
                    Igidisp_DrawHorizontalBar(
                        igidisp_centerX_2180b4 - igidisp_barHalfWidth_2180a8,
                        igidisp_topY_217d98 + igidisp_boxHeight_21760c + 7,
                        igidisp_barHalfWidth_2180a8 * 2 + 1,
                        4,
                        u->field_104 - u->field_108,
                        u->field_104,
                        0,
                        g_teamData[passenger->teamIndex].paletteRamp,
                        g_graphWorldClip);
                }
            }
        } else if (type->field_1af != 0) {
            igidisp_slotWidth_217da8 = (igidisp_halfWidth_2180b0 * 2) / (int)type->field_1af;
            if (igidisp_slotWidth_217da8 >= 20) {
                igidisp_slotWidth_217da8 = 20;
            }
            if (igidisp_slotWidth_217da8 <= 3) {
                igidisp_slotWidth_217da8 = 3;
            }
            igidisp_slotStep_2180a4 = igidisp_slotWidth_217da8 + 2;
            igidisp_slotStartX_217604 =
                igidisp_centerX_2180b4 + (2 - (int)type->field_1af * igidisp_slotStep_2180a4) / 2;
            int passengerCount = Unit_GetTransportPassengerCount(u);
            for (igidisp_slotIndex_21809c = 0;
                 igidisp_slotIndex_21809c < (int)type->field_1af;
                 ++igidisp_slotIndex_21809c) {
                int slotColor = (igidisp_slotIndex_21809c < passengerCount) ? 22 : 138;
                Graph_FillBitmapRect(
                    Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                    igidisp_slotStartX_217604 + igidisp_slotIndex_21809c * igidisp_slotStep_2180a4,
                    igidisp_topY_217d98 + igidisp_boxHeight_21760c + 7,
                    igidisp_slotWidth_217da8, 4, slotColor);
                provisional_rectangle(
                    Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                    igidisp_slotStartX_217604 + igidisp_slotIndex_21809c * igidisp_slotStep_2180a4,
                    igidisp_topY_217d98 + igidisp_boxHeight_21760c + 7,
                    igidisp_slotWidth_217da8, 4, 0);
            }
        }
    }

    int group = IgiDisp_ControlGroup(u);
    igidisp_textBuf_217500[0] = '\0';
    if (group >= 0) {
        int displayGroup = group + 1;
        if (displayGroup == 10) {
            displayGroup = 0;
        }
        sprintf(igidisp_textBuf_217500, igidisp_fmtGroup_1d12e8, displayGroup);
    } else if (group == -2) {
        memcpy(igidisp_textBuf_217500, igidisp_strMultiGroup_1d12ec, 2);
    }

    if (igidisp_textBuf_217500[0] != '\0') {
        provisional_sub_5a900(
            igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0 + 4,
            igidisp_topY_217d98 + igidisp_boxHeight_21760c - 8,
            (const unsigned char *)igidisp_textBuf_217500,
            0, 1, g_paletteRemaps, g_graphWorldClip, 0);
    }

    if (igidisp_debugFlags_347914 & 0x10) {
        sprintf(igidisp_textBuf_217500, igidisp_fmtHealthAmmo_1d12f0,
                u->health, Unit_SumPartWeaponCounters(u));
        provisional_sub_5a900(
            igidisp_centerX_2180b4 + igidisp_halfWidth_2180b0 + 5,
            igidisp_topY_217d98 + igidisp_boxHeight_21760c / 2,
            (const unsigned char *)igidisp_textBuf_217500,
            0, 1, g_paletteRemaps, g_graphWorldClip, 0);

        sprintf(igidisp_textBuf_217500, igidisp_fmtByte_1d12f8, (int)type->field_1ac);
        provisional_sub_5a900(
            igidisp_centerX_2180b4 - Font_MeasureText((const unsigned char *)igidisp_textBuf_217500, 1) / 2,
            igidisp_topY_217d98 + igidisp_boxHeight_21760c + 12,
            (const unsigned char *)igidisp_textBuf_217500,
            0, 1, g_paletteRemaps, g_graphWorldClip, 0);

        if (type->field_1af != 0) {
            sprintf(igidisp_textBuf_217500, igidisp_fmtTransport_1d12fc,
                    (int)type->field_1af, (int)type->field_1b0);
            provisional_sub_5a900(
                igidisp_centerX_2180b4 - Font_MeasureText((const unsigned char *)igidisp_textBuf_217500, 1) / 2,
                igidisp_topY_217d98 + igidisp_boxHeight_21760c + 24,
                (const unsigned char *)igidisp_textBuf_217500,
                0, 1, g_paletteRemaps, g_graphWorldClip, 0);
        }
    }
}
