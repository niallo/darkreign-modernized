#include <stdio.h>
#include "map_element.h"
#include "team_data.h"

struct DebugUnitType {
    unsigned char unknown00[0xfa2];
    unsigned short prereqId;
};

struct DebugUnit {
    DebugUnitType *type;
    int id;
    unsigned char unknown08[0x10 - 0x08];
    unsigned char teamIndex;
    unsigned char unknown11[0x18 - 0x11];
    unsigned flags;
    unsigned char unknown1c[0x40 - 0x1c];
    int field40;
    int field44;
    unsigned char unknown48[0x58 - 0x48];
    int order;
    unsigned char unknown5c[0xc8 - 0x5c];
    int tas0;
    int tas1;
    int tas2;
    unsigned char unknownD4[0x12c - 0xd4];
    int x;
    int y;
    unsigned char unknown134[0x188 - 0x134];
    int motionState;
};

struct DebugBuildingType {
    unsigned char unknown00[0x238];
    unsigned short prereqId;
};

struct DebugBuilding {
    DebugBuildingType *type;
    unsigned char unknown04[0x4c - 0x04];
    int id;
    unsigned char teamIndex;
    unsigned char unknown51[0x54 - 0x51];
    int order;
    unsigned char unknown58[0x6c - 0x58];
    int effect;
    int x;
    int y;
    unsigned char unknown78[0xe4 - 0x78];
    int fieldE4;
    unsigned char unknownE8[0xec - 0xe8];
    int fieldEC;
};

extern "C" {
void __fastcall provisional_sub_2a970();
void __fastcall Igidisp_DrawNetworkInfo();
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                                      int arg5, const unsigned char *paletteRemaps,
                                      const void *clip, void *bitmap);
int __fastcall Font_GetHeight(int font);
int __fastcall Mouse_IsCursorVisible();
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall Prereq_GetSlotValue(unsigned short id, unsigned char team);
int __fastcall Prereq_GetUnitCount(unsigned short id, unsigned char team);

extern unsigned char g_paletteRemaps[];
extern const char retail_source_path_001d0d38[];
extern const char retail_source_path_001d0d5c[];
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_tacticsDisplayCycle;
extern unsigned g_gameTick;
extern DebugUnit *g_igiSelectedUnit;
extern DebugBuilding *g_igiSelectedBuilding;
extern unsigned short g_igiMouseTileX;
extern unsigned short g_igiMouseTileY;
extern DebugUnit *provisional_mouse_unit_346f70;
extern DebugBuilding *provisional_mouse_building_346f74;
extern int g_igiActiveZone;
extern unsigned char igidisp_debugFlags_347914;
extern int g_viewTeam;
extern int g_gameTickStep;
extern int g_tacticsTimingInterval;
extern int provisional_timing_count_34d6c8;
extern int g_tacticsTimingInc;
extern int g_tacticsTimingStart;
extern int g_tacticsTimingPhase;
}

extern "C" void __fastcall provisional_sub_2aec0() {
    char buffer[256];
    int y;

    provisional_sub_2a970();
    Igidisp_DrawNetworkInfo();

    if (!(igidisp_debugFlags_347914 & 0x10)) {
        return;
    }

    unsigned short mouseX = g_igiMouseTileX;
    DebugUnit *mouseUnit = provisional_mouse_unit_346f70;
    unsigned short mouseY = g_igiMouseTileY;
    DebugUnit *focusUnit = g_igiSelectedUnit;
    DebugBuilding *focusBuilding = g_igiSelectedBuilding;
    DebugBuilding *mouseBuilding = provisional_mouse_building_346f74;

    int teamIndex = g_viewTeam;
    TeamData *team = &g_teamData[teamIndex];
    int powerSupply = *reinterpret_cast<int *>(team->unknown90 + (0xac - 0x90));
    int powerDemand = *reinterpret_cast<int *>(team->unknown90 + (0xb0 - 0x90));

    sprintf(buffer, "Side:%d CPU: %d:%d (%d%%) CR: %lu Pow %d/%d",
            team->side,
            team->valueD0,
            team->valueD4,
            team->valueDC,
            static_cast<unsigned long>(team->funds),
            powerSupply,
            powerDemand);
    provisional_sub_5a900(100, 330, reinterpret_cast<const unsigned char *>(buffer),
                          0, 0, g_paletteRemaps, 0, 0);
    y = 330 + Font_GetHeight(0) + 2;

    if (Mouse_IsCursorVisible() && g_igiActiveZone == 37) {
        int mx = mouseX;
        int my;
        if (mx < g_mapWidth && (my = mouseY) < g_mapHeight) {
            sprintf(buffer, "MouseAt %3.3d,%3.3d  Alt %1.1d  Effect %2.2d",
                    mx,
                    my,
                    Line_MapElementAt(mx, my, retail_source_path_001d0d5c, 1969)->words[6] & 0x1f,
                    (Line_MapElementAt(mx, my, retail_source_path_001d0d38, 1969)->words[6] & 0x3e0) >> 5);
            provisional_sub_5a900(100, y, reinterpret_cast<const unsigned char *>(buffer),
                                  0, 0, g_paletteRemaps, 0, 0);
        }
        y += Font_GetHeight(0) + 2;

        if (mouseUnit) {
            unsigned flags = mouseUnit->flags;
            unsigned short prereqId = mouseUnit->type->prereqId;
            sprintf(buffer,
                    "MU: %3.3d,%3.3d Id=%3.3d %dM %dW Or=%d,%d HM=%d (%d) TAS=%d,%d,%d HAS=%d %d %d",
                    mouseUnit->x,
                    mouseUnit->y,
                    mouseUnit->id,
                    mouseUnit->field44,
                    mouseUnit->field40,
                    mouseUnit->motionState,
                    mouseUnit->order,
                    Prereq_GetSlotValue(prereqId, mouseUnit->teamIndex),
                    Prereq_GetUnitCount(prereqId, mouseUnit->teamIndex),
                    mouseUnit->tas0,
                    mouseUnit->tas1,
                    mouseUnit->tas2,
                    static_cast<int>(flags << 25) >> 31,
                    static_cast<int>(flags << 24) >> 31,
                    static_cast<int>(flags << 23) >> 31);
            provisional_sub_5a900(100, y, reinterpret_cast<const unsigned char *>(buffer),
                                  0, 0, g_paletteRemaps, 0, 0);
        }
        y += Font_GetHeight(0) + 2;

        if (mouseBuilding) {
            unsigned char bteam = mouseBuilding->teamIndex;
            unsigned short prereqId = mouseBuilding->type->prereqId;
            sprintf(buffer, "MB: %3.3d,%3.3d Id%3.3d %dW %dM Or=%d HM=%d(%d)",
                    mouseBuilding->x,
                    mouseBuilding->y,
                    mouseBuilding->id,
                    mouseBuilding->fieldE4,
                    mouseBuilding->fieldEC,
                    mouseBuilding->order,
                    Prereq_GetSlotValue(prereqId, bteam),
                    Prereq_GetUnitCount(prereqId, bteam));
            provisional_sub_5a900(100, y, reinterpret_cast<const unsigned char *>(buffer),
                                  0, 0, g_paletteRemaps, 0, 0);
        }
        y += Font_GetHeight(0) + 2;
    }

    if (focusUnit) {
        unsigned flags = focusUnit->flags;
        unsigned short prereqId = focusUnit->type->prereqId;
        sprintf(buffer,
                "FU: %3.3d,%3.3d Id%3.3d %dM %dW Or=%d,%d HM=%d(%d) TAS=%d,%d,%d HAS=%d %d %d",
                focusUnit->x,
                focusUnit->y,
                focusUnit->id,
                focusUnit->field44,
                focusUnit->field40,
                focusUnit->motionState,
                focusUnit->order,
                Prereq_GetSlotValue(prereqId, focusUnit->teamIndex),
                Prereq_GetUnitCount(prereqId, focusUnit->teamIndex),
                focusUnit->tas0,
                focusUnit->tas1,
                focusUnit->tas2,
                static_cast<int>(flags << 25) >> 31,
                static_cast<int>(flags << 24) >> 31,
                static_cast<int>(flags << 23) >> 31);
        provisional_sub_5a900(100, 390, reinterpret_cast<const unsigned char *>(buffer),
                              0, 0, g_paletteRemaps, 0, 0);
    }
    y = 390 + Font_GetHeight(0) + 2;

    if (focusBuilding) {
        unsigned short prereqId = focusBuilding->type->prereqId;
        sprintf(buffer, "FB: %3.3d,%3.3d Id%3.3d %dW %dM Or=%d HM=%d(%d) Ef=%d",
                focusBuilding->x,
                focusBuilding->y,
                focusBuilding->id,
                focusBuilding->fieldE4,
                focusBuilding->fieldEC,
                focusBuilding->order,
                Prereq_GetSlotValue(prereqId, focusBuilding->teamIndex),
                Prereq_GetUnitCount(prereqId, focusBuilding->teamIndex),
                focusBuilding->effect);
        provisional_sub_5a900(100, y, reinterpret_cast<const unsigned char *>(buffer),
                              0, 0, g_paletteRemaps, 0, 0);
    }
    y += Font_GetHeight(0) + 2;

    sprintf(buffer, "D/U Cycles : %10.10lu, %10.10lu",
            static_cast<unsigned long>(g_tacticsDisplayCycle),
            static_cast<unsigned long>(g_gameTick));
    provisional_sub_5a900(100, y, reinterpret_cast<const unsigned char *>(buffer),
                          0, 0, g_paletteRemaps, 0, 0);
    y += Font_GetHeight(0) + 2;

    sprintf(buffer, "Iter:%2d Inter:%2d Count:%2d Inc:%2d Start:%9d Phase:%3d",
            g_gameTickStep,
            g_tacticsTimingInterval,
            provisional_timing_count_34d6c8,
            g_tacticsTimingInc,
            g_tacticsTimingStart,
            g_tacticsTimingPhase);
    provisional_sub_5a900(100, y, reinterpret_cast<const unsigned char *>(buffer),
                          0, 0, g_paletteRemaps, 0, 0);
    y += Font_GetHeight(0) + 2;
}
