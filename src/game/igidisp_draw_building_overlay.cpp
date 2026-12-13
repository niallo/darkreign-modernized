#include "battle_camera.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph_draw.h"
#include "retail_strings.h"
#include "sortdisp.h"
#include "sprite.h"

/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x2f550 (2719 bytes).
 * Legacy queue/binding symbol: @provisional_sub_2f550@8
 * Semantic name: Igidisp_DrawBuildingOverlay
 */

#include <stddef.h>
#include "building_full.h"

struct BuildingVisualView {
    unsigned char unknown00[8];
    SortDisplayElement *display;          // LP64: 8 (Overlay::display)
    unsigned char unknown10[136 - 16];
    int pixelWidth;                       // LP64: 136 (i386 +0x5c -> +44)
    int pixelHeight;                      // LP64: 140 (i386 +0x60 -> +44)
};

struct BuildingUpgradeTypeView {
    unsigned char unknown00[388];
    int upgradeCost;                      // LP64: 388 (BuildingType::cost)
};

struct BuildingTypeView {
    unsigned char unknown00[240];
    char displayName[440 - 240];          // LP64: 240 (BuildingType::description)
    int maxHealth;                        // LP64: 440 (BuildingType::maxHealth)
    unsigned char unknown17c[452 - 444];
    int waterShowEnemy;                   // LP64: 452 (BuildingType::resources[0].rateFlag)
    int waterCapacity;                    // LP64: 456 (BuildingType::resources[0].initialAmount)
    unsigned char unknown190[484 - 460];
    int powerShowEnemy;                   // LP64: 484 (BuildingType::resources[1].rateFlag)
    int powerCapacity;                    // LP64: 488 (BuildingType::resources[1].initialAmount)
    unsigned char unknown1b0[692 - 492];
    unsigned char upgradeSlotCount;       // LP64: 692 (i386 +0x274)
    unsigned char unknown275[736 - 693];
    BuildingTypeView *disguiseType;       // LP64: 736 (BuildingType::original)
    BuildingTypeView *upgradesFromPad;    // LP64: 744 (BuildingType::upgradesFrom)
    BuildingUpgradeTypeView *upgradeType; // LP64: 752 (BuildingType::upgradeType)
    unsigned char unknown2a4[808 - 760];
    int overlayAnchorSlot;                // LP64: 808 (BuildingType::interfaceA)
    int overlayCornerSlot;                // LP64: 812 (BuildingType::interfaceB)
};

struct BuildingBuildItemView {
    unsigned char unknown00[0x44];
    char name[64];
};

struct GarrisonUnitTypeView {
    unsigned char unknown00[3316];
    unsigned int flags;                   // LP64: 3316 (UnitType::flags)
    unsigned char unknownce8[0xee8 - 0xce8];
    int chargeMax;                        // LP64: 3832
};

struct GarrisonUnitView {
    GarrisonUnitTypeView *type;
    unsigned char unknown04[32 - 8];
    unsigned int flags;                   // LP64: 32 (SquadMember::flags)
    unsigned char unknown1c[268 - 36];
    int chargeRemaining;                  // LP64: 268
};

struct UnitIdSlot {
    void *unit;
    int id;
    int pad;
};

struct BuildingView {
    BuildingTypeView *type;               // LP64: 0
    BuildingVisualView *visual;           // LP64: 8 (Building::primaryOverlay)
    unsigned char unknown10[48 - 16];
    UnitIdSlot garrisonSlots[4];          // LP64: 48..111 (Building::attachedUnits[0..3])
    unsigned char unknown70[128 - 112];   // LP64: 112..127 (attachedUnits[4])
    BuildingBuildItemView *buildItem;     // LP64: 128 (Building::unknown40)
    unsigned char unknown88[144 - 136];
    int trackedOwner;                     // LP64: 144 (Building::id)
    unsigned char pad_id[4];
    int team;                             // LP64: 152 (Building::team)
    int state;                            // LP64: 156 (Building::state)
    int progressTotal;                    // LP64: 160 (Building::timerRemaining)
    int progressRemaining;                // LP64: 164 (Building::timerTotal)
    unsigned char unknowna8[176 - 168];
    int health;                           // LP64: 176 (Building::health)
    unsigned char unknownb4[376 - 180];
    int waterRate;                        // LP64: 376 (Building::resources[0].timerState)
    int waterAmount;                      // LP64: 380 (Building::resources[0].amount)
    int powerRate;                        // LP64: 384 (Building::resources[1].timerState)
    int powerAmount;                      // LP64: 388 (Building::resources[1].amount)
    unsigned char unknown188[456 - 392];
    int isPrimary;                        // LP64: 456 (Building::isPrimary)
    int statusOverride;                   // LP64: 460 (Building::statusOverride)
    int isPaused;                         // LP64: 464 (Building::unknown110)
};

static_assert(offsetof(BuildingTypeView, displayName) == offsetof(BuildingType, description), "displayName");
static_assert(offsetof(BuildingTypeView, maxHealth) == offsetof(BuildingType, maxHealth), "maxHealth");
static_assert(offsetof(BuildingTypeView, waterShowEnemy) == offsetof(BuildingType, resources), "waterShowEnemy");
static_assert(offsetof(BuildingTypeView, disguiseType) == offsetof(BuildingType, original), "disguiseType");
static_assert(offsetof(BuildingTypeView, upgradeType) == offsetof(BuildingType, upgradeType), "upgradeType");
static_assert(offsetof(BuildingTypeView, overlayAnchorSlot) == offsetof(BuildingType, interfaceA), "interfaceA");
static_assert(offsetof(BuildingView, buildItem) == offsetof(Building, unknown40), "buildItem");
static_assert(offsetof(BuildingView, team) == offsetof(Building, team), "team");
static_assert(offsetof(BuildingView, health) == offsetof(Building, health), "health");
static_assert(offsetof(BuildingView, waterRate) == offsetof(Building, resources), "waterRate");
static_assert(offsetof(BuildingView, isPrimary) == offsetof(Building, isPrimary), "isPrimary");
static_assert(offsetof(BuildingView, isPaused) == offsetof(Building, unknown110), "isPaused");

extern "C" {
/* Existing bound globals */
extern int g_mapViewX;
extern int g_mapViewY;
extern GraphClipRect *g_graphWorldClip;
extern BuildingView *g_igiSelectedBuilding;
extern unsigned char igidisp_flag_343d91;
extern unsigned char igidisp_debugFlags_347914;
extern int g_viewTeam;
extern int g_healthLevelLow;
extern int g_healthLevelMedium;
extern unsigned char g_paletteRemaps[];

/* Proposed unbound globals (recorded in build/extra_bindings.json and result.json) */
extern int g_igiBuildBoundsY;
extern char g_igiBuildOverlayText[256];
extern int g_igiBuildSlotWidth;
extern int g_igiBuildLoopIndex;
extern int g_igiBuildBarHalfWidth;
extern int g_igiBuildSlotStartX;
extern int g_igiBuildHalfWidth;
extern int g_igiBuildBoundsX;
extern int g_igiBuildTopY;
extern int g_igiBuildBoxHeight;
extern int g_igiBuildSlotStep;
extern int g_igiBuildBoxColor;
extern int g_igiBuildCenterX;

extern const char *g_igiBuildStatusDeploying;
extern const char *g_igiBuildStatusConstructing;
extern const char *g_igiBuildStatusUpgrading;
extern const char *g_igiBuildStatusRepairing;
extern const char *g_igiBuildStatusNoPower;
extern const char *g_igiBuildStatusSelling;
extern const char *g_igiBuildStatusCharging;
extern const char *g_igiBuildStatusInfiltrated;
extern const char *g_igiBuildStatusDisabled;
extern const char *g_igiBuildStatusMorphing;
extern const char *g_igiBuildTrackedCountFmt;
extern const char *g_igiBuildUpgradeCostFmt;

extern const char g_igiStrPowerSuffix[];
extern const char g_igiStrEmpty[];
extern const char g_igiFmtBuildingNamePower[];
extern const char g_igiFmtBuildingName[];
extern const char g_igiFmtString[];
extern const char g_igiStrPausedSuffix[];
extern const char g_igiFmtWaterDebug[];

/* Existing bound engine callees */
int __fastcall Team_GetRelationship(int first, int second);
unsigned char __fastcall Team_HasMutualRelationship(int first, int second, int relation);
void __fastcall Sprite_ReadFrameOffsets(Sprite *sprite, int slot, int frame, int direction, unsigned char *outOffsets);
void __fastcall Igidisp_DrawVerticalBar(int x, int y, int w, int h, int cur, int maxVal,
                                        int color, const GraphClipRect *clip);
void __fastcall Igidisp_DrawHorizontalBar(int x, int y, int w, int h, int cur, int maxVal,
                                          int flag, int color, const GraphClipRect *clip);
int __fastcall Font_MeasureText(const char *text, int fontIndex);
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int a4, int fontIndex,
                              const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *bmp);
int __fastcall Font_GetHeight(int fontIndex);
Sprite *__fastcall SortDisplay_GetSprite(SortDisplayElement *element);
void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *outX, int *outY, int *outW, int *outH);
int __fastcall SortDisplay_GetFrame(SortDisplayElement *element);
int __fastcall SortDisplay_GetDirection(SortDisplayElement *element);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bmp, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                                     int x, int y, int w, int h, int color);
void __fastcall provisional_rectangle(GraphBitmap *bmp, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                                      int x, int y, int w, int h, int color);
void __fastcall Graph_DrawLine(GraphBitmap *bmp, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                               int x1, int y1, int x2, int y2, int color);
int __fastcall Build_IsInViewport(BuildingView *building);
int __fastcall Building_CanUpgrade(BuildingView *building);

/* Proposed unbound engine callees */
int __fastcall Unit_CountTrackedEntries(int ownerId);
int __fastcall Building_GetUpgradeLevel(BuildingView *building);
}

extern "C" void __fastcall Igidisp_DrawBuildingOverlay(BuildingView *building, unsigned char showName) {
    int unusedW;
    int unusedH;

    g_igiBuildBoxColor = 0;

    if (!Build_IsInViewport(building)) {
        return;
    }

    BuildingTypeView *type = building->type;

    if (g_viewTeam == building->team) {
        g_igiBuildBoxColor = (building == g_igiSelectedBuilding) ? 0x5d : 7;
    } else {
        switch (Team_GetRelationship(g_viewTeam, building->team)) {
        case 1:
            g_igiBuildBoxColor = 0x16;
            break;
        case 2:
            g_igiBuildBoxColor = 0x18;
            break;
        case 4:
            g_igiBuildBoxColor = 0x8a;
            break;
        }
    }

    SortDisplay_GetBounds(building->visual->display, &g_igiBuildBoundsX, &g_igiBuildBoundsY, &unusedW, &unusedH);
    g_igiBuildCenterX = (building->visual->pixelWidth / 2) - g_mapViewX + g_igiBuildBoundsX;
    g_igiBuildTopY = g_igiBuildBoundsY - g_mapViewY + 32;

    if (building->type->overlayAnchorSlot != -1) {
        unsigned char anchorPos[2];
        SortDisplayElement *disp = building->visual->display;
        Sprite_ReadFrameOffsets(SortDisplay_GetSprite(disp),
                                building->type->overlayAnchorSlot,
                                SortDisplay_GetFrame(disp),
                                SortDisplay_GetDirection(disp),
                                anchorPos);
        g_igiBuildCenterX = (int)anchorPos[0] - g_mapViewX + g_igiBuildBoundsX;
        g_igiBuildTopY = (int)anchorPos[1] - g_mapViewY + g_igiBuildBoundsY + 32;
    }

    g_igiBuildHalfWidth = building->visual->pixelWidth / 2;
    g_igiBuildBoxHeight = building->visual->pixelHeight;
    g_igiBuildBarHalfWidth = (g_igiBuildHalfWidth / 3) * 2;

    if (building->type->overlayCornerSlot != -1) {
        unsigned char cornerPos[2];
        SortDisplayElement *disp = building->visual->display;
        Sprite_ReadFrameOffsets(SortDisplay_GetSprite(disp),
                                building->type->overlayCornerSlot,
                                SortDisplay_GetFrame(disp),
                                SortDisplay_GetDirection(disp),
                                cornerPos);
        g_igiBuildBarHalfWidth = abs(g_mapViewX - (int)cornerPos[0] - g_igiBuildBoundsX + g_igiBuildCenterX);
        g_igiBuildBoxHeight = abs(g_mapViewY - (int)cornerPos[1] - g_igiBuildBoundsY + g_igiBuildTopY - 32);
        g_igiBuildHalfWidth = (g_igiBuildBarHalfWidth / 2) * 3;
    }

    BattleSelectionBox(g_igiBuildCenterX, g_igiBuildTopY, g_igiBuildHalfWidth,
                       g_igiBuildBoxHeight, g_igiBuildBarHalfWidth);
    if (showName && igidisp_flag_343d91) {
        if (building->team == g_viewTeam) {
            sprintf(g_igiBuildOverlayText,
                    DR_STR(g_igiFmtBuildingNamePower, " %s%s "),
                    type->displayName,
                    building->isPrimary ? DR_STR(g_igiStrPowerSuffix, " (P)") : DR_STR(g_igiStrEmpty, ""));
        } else {
            const char *name = type->disguiseType ? type->disguiseType->displayName : type->displayName;
            sprintf(g_igiBuildOverlayText, DR_STR(g_igiFmtBuildingName, " %s "), name);
        }

        int labelY = g_igiBuildTopY - Font_GetHeight(1);
        int labelX = g_igiBuildCenterX - (Font_MeasureText(g_igiBuildOverlayText, 1) / 2);
        provisional_sub_5a900(labelX, labelY, g_igiBuildOverlayText, 0, 1, g_paletteRemaps, g_graphWorldClip, 0);
    }

    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   g_igiBuildCenterX - g_igiBuildHalfWidth,
                   g_igiBuildTopY + g_igiBuildBoxHeight + 2,
                   g_igiBuildCenterX - g_igiBuildBarHalfWidth - 1,
                   g_igiBuildTopY + g_igiBuildBoxHeight + 2,
                   g_igiBuildBoxColor);

    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   g_igiBuildCenterX + g_igiBuildHalfWidth,
                   g_igiBuildTopY + g_igiBuildBoxHeight + 2,
                   g_igiBuildCenterX + g_igiBuildBarHalfWidth + 1,
                   g_igiBuildTopY + g_igiBuildBoxHeight + 2,
                   g_igiBuildBoxColor);

    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   g_igiBuildCenterX - g_igiBuildHalfWidth,
                   g_igiBuildTopY + g_igiBuildBoxHeight + 2,
                   g_igiBuildCenterX - g_igiBuildHalfWidth - 3,
                   g_igiBuildTopY + g_igiBuildBoxHeight - 5,
                   g_igiBuildBoxColor);

    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   g_igiBuildCenterX + g_igiBuildHalfWidth,
                   g_igiBuildTopY + g_igiBuildBoxHeight + 2,
                   g_igiBuildCenterX + g_igiBuildHalfWidth + 3,
                   g_igiBuildTopY + g_igiBuildBoxHeight - 5,
                   g_igiBuildBoxColor);

    int maxHealth = type->maxHealth;
    int healthColor = 0x19;
    if (maxHealth > 0 && (g_healthLevelMedium * maxHealth) / 100 >= building->health) {
        if ((g_healthLevelLow * maxHealth) / 100 >= building->health) {
            healthColor = 0x16;
        } else {
            healthColor = 0x18;
        }
    }

    Igidisp_DrawHorizontalBar(g_igiBuildCenterX - g_igiBuildBarHalfWidth,
                              g_igiBuildTopY + g_igiBuildBoxHeight,
                              g_igiBuildBarHalfWidth * 2 + 1,
                              4,
                              building->health,
                              maxHealth,
                              0,
                              healthColor,
                              g_graphWorldClip);

    if (g_viewTeam == building->team || Team_HasMutualRelationship(building->team, g_viewTeam, 4)) {
        for (g_igiBuildLoopIndex = 0; g_igiBuildLoopIndex < 4; g_igiBuildLoopIndex++) {
            GarrisonUnitView *unit = reinterpret_cast<GarrisonUnitView *>(UnitId_GetUnit(reinterpret_cast<UnitId *>(&building->garrisonSlots[g_igiBuildLoopIndex])));
            if (unit && (unit->type->flags & 0x400000) && (unit->flags & 0x20)) {
                int chargeMax = unit->type->chargeMax;
                if (chargeMax > 0) {
                    Igidisp_DrawHorizontalBar(g_igiBuildCenterX - g_igiBuildBarHalfWidth,
                                              g_igiBuildTopY + g_igiBuildBoxHeight - 6,
                                              g_igiBuildBarHalfWidth * 2 + 1,
                                              4,
                                              chargeMax - unit->chargeRemaining,
                                              chargeMax,
                                              0,
                                              0x5d,
                                              g_graphWorldClip);
                }
                break;
            }
        }
    }

    if (type->waterCapacity > 0 && (building->team == g_viewTeam || type->waterShowEnemy > 0)) {
        int barH = g_igiBuildBoxHeight / 2;
        Igidisp_DrawVerticalBar(g_igiBuildCenterX - g_igiBuildHalfWidth - 4,
                                g_igiBuildTopY + barH - 5,
                                4,
                                barH,
                                building->waterAmount,
                                type->waterCapacity,
                                0x1a,
                                g_graphWorldClip);
    }

    if (type->powerCapacity > 0 && (building->team == g_viewTeam || type->powerShowEnemy > 0)) {
        int barH = g_igiBuildBoxHeight / 2;
        Igidisp_DrawVerticalBar(g_igiBuildCenterX + g_igiBuildHalfWidth + 1,
                                g_igiBuildTopY + barH - 5,
                                4,
                                barH,
                                building->powerAmount,
                                type->powerCapacity,
                                0x18,
                                g_graphWorldClip);
    }

    if (Team_HasMutualRelationship(building->team, g_viewTeam, 4)) {
        if (type->upgradeSlotCount) {
            g_igiBuildSlotWidth = (g_igiBuildHalfWidth * 2) / (int)type->upgradeSlotCount;
            if (g_igiBuildSlotWidth >= 20) {
                g_igiBuildSlotWidth = 20;
            }
            if (g_igiBuildSlotWidth <= 3) {
                g_igiBuildSlotWidth = 3;
            }
            g_igiBuildSlotStep = g_igiBuildSlotWidth + 2;
            g_igiBuildSlotStartX = g_igiBuildCenterX + (2 - (int)type->upgradeSlotCount * g_igiBuildSlotStep) / 2;

            int level = Building_GetUpgradeLevel(building);
            for (g_igiBuildLoopIndex = 0; g_igiBuildLoopIndex < (int)type->upgradeSlotCount; g_igiBuildLoopIndex++) {
                int slotColor = (level > g_igiBuildLoopIndex) ? 0x16 : 0x8a;
                Graph_FillBitmapRect(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                                     g_igiBuildSlotStartX + g_igiBuildSlotStep * g_igiBuildLoopIndex,
                                     g_igiBuildTopY + g_igiBuildBoxHeight + 9,
                                     g_igiBuildSlotWidth,
                                     4,
                                     slotColor);
                provisional_rectangle(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                                      g_igiBuildSlotStartX + g_igiBuildSlotStep * g_igiBuildLoopIndex,
                                      g_igiBuildTopY + g_igiBuildBoxHeight + 9,
                                      g_igiBuildSlotWidth,
                                      4,
                                      0);
            }
        }

        unsigned char drawProgress = 1;
        switch (building->state) {
        case 1:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusConstructing);
            break;
        case 2:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusDeploying);
            break;
        case 3:
        case 12:
        case 13:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusUpgrading);
            break;
        case 4:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusSelling);
            break;
        case 5:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusCharging);
            break;
        case 6:
            sprintf(g_igiBuildOverlayText, DR_STR(g_igiFmtString, "%s"), building->buildItem->name);
            if (building->isPaused) {
                strcat(g_igiBuildOverlayText, DR_STR(g_igiStrPausedSuffix, " - paused"));
            }
            break;
        case 7:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusRepairing);
            break;
        case 8:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusNoPower);
            drawProgress = 0;
            break;
        case 9:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusDisabled);
            drawProgress = 0;
            break;
        case 10:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusMorphing);
            break;
        case 11:
            sprintf(g_igiBuildOverlayText, g_igiBuildStatusInfiltrated);
            break;
        default:
            g_igiBuildOverlayText[0] = '\0';
            break;
        }

        if (g_igiBuildOverlayText[0] != '\0') {
            int statusX = g_igiBuildCenterX - (Font_MeasureText(g_igiBuildOverlayText, 1) / 2);
            provisional_sub_5a900(statusX, g_igiBuildTopY, g_igiBuildOverlayText, 0, 1, g_paletteRemaps, g_graphWorldClip, 0);

            if (drawProgress) {
                Igidisp_DrawHorizontalBar(g_igiBuildCenterX - g_igiBuildBarHalfWidth,
                                          g_igiBuildTopY + Font_GetHeight(0) + 2,
                                          g_igiBuildBarHalfWidth * 2 + 1,
                                          4,
                                          building->progressTotal - building->progressRemaining,
                                          building->progressTotal,
                                          0,
                                          0x18,
                                          g_graphWorldClip);
            }
        }
    }

    if (building->team == g_viewTeam) {
        int tracked = Unit_CountTrackedEntries(building->trackedOwner);
        if (tracked > 0) {
            sprintf(g_igiBuildOverlayText, g_igiBuildTrackedCountFmt, tracked);
            int y = g_igiBuildTopY + Font_GetHeight(1) + 6;
            int x = g_igiBuildCenterX - (Font_MeasureText(g_igiBuildOverlayText, 1) / 2);
            provisional_sub_5a900(x, y, g_igiBuildOverlayText, 0, 1, g_paletteRemaps, g_graphWorldClip, 0);
        }

        if (building->state != 7 && building->state != 2 && Building_CanUpgrade(building)) {
            sprintf(g_igiBuildOverlayText, g_igiBuildUpgradeCostFmt, building->type->upgradeType->upgradeCost);
            int y = g_igiBuildTopY + g_igiBuildBoxHeight - 17;
            int x = g_igiBuildCenterX - (Font_MeasureText(g_igiBuildOverlayText, 1) / 2);
            provisional_sub_5a900(x, y, g_igiBuildOverlayText, 0, 1, g_paletteRemaps, g_graphWorldClip, 0);
        }
    }

    if ((igidisp_debugFlags_347914 & 0x10) && type->waterCapacity > 0) {
        sprintf(g_igiBuildOverlayText,
                DR_STR(g_igiFmtWaterDebug, "%d %d %d %d"),
                type->waterShowEnemy,
                type->waterCapacity,
                building->waterRate,
                building->waterAmount);
        int y = g_igiBuildTopY + Font_GetHeight(1) + 21;
        int x = g_igiBuildCenterX - (Font_MeasureText(g_igiBuildOverlayText, 1) / 2);
        provisional_sub_5a900(x, y, g_igiBuildOverlayText, 0, 1, g_paletteRemaps, g_graphWorldClip, 0);
    }
}
