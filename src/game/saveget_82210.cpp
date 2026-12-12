// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x82210, 0x82474) (612 bytes).
// Source unit: D:\Dev\Projects\DarkReign\saveget.c (lines 854, 892).
// Provisional queue symbol: @provisional_82210@4.
// Semantic name: SaveGet_RegisterNextUnitState (@SaveGet_RegisterNextUnitState@4).

#include <string.h>

#include "building_id.h"
#include "game_error.h"
#include "retail_strings.h"
#include "unit_id.h"

struct SaveTarget {
    int mode;
    union {
        int position[2];
        UnitId unit;
        struct {
            BuildId build;
            int reserved[2];
        } building;
    } data;
};

struct SaveNextUnitState {
    int type;
    int flags;
    union {
        int value;
        int values[3];
        SaveTarget target;
    } data;
};

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// Retail .data strings in saveget.c:
extern const char g_savegetSourcePathLine854[];          // RVA 0x1eb088
extern const char g_savegetUnknownNextUnitStateFormat[]; // RVA 0x1eb0ac
extern const char g_saveGetTargetErrorFile[];            // RVA 0x1eb0e8
extern const char g_saveGetTargetErrorFormat[];          // RVA 0x1eb10c
}

static inline void SaveGet_RegisterTarget(SaveTarget *target)
{
    int usedSize = 0;

    switch (target->mode) {
    case 0:
        break;
    case 1:
        usedSize = sizeof(target->data.position);
        break;
    case 2:
        if (g_saveFlags & 2) {
            UnitId_IsValid(&target->data.unit);
        }
        Save_RegisterPointer(&target->data.unit.unit, target->data.unit.unit, 0x20);
        usedSize = sizeof(target->data.unit);
        break;
    case 3:
        if (g_saveFlags & 2) {
            if (target->data.building.build.building != reinterpret_cast<Building *>(-1)) {
                if (!target->data.building.build.building ||
                    target->data.building.build.building->id != target->data.building.build.id) {
                    target->data.building.build.id = -1;
                    target->data.building.build.building = 0;
                }
            }
        }
        Save_RegisterPointer(&target->data.building.build.building,
                             target->data.building.build.building,
                             0x08);
        usedSize = sizeof(target->data.building);
        break;
    default:
        g_errorFile = DR_STR(g_saveGetTargetErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 892;
        Game_Error(
            4,
            DR_STR(g_saveGetTargetErrorFormat, "Unknown target mode %d - cannot continue to save."),
            target->mode);
        break;
    }

    int remaining = (reinterpret_cast<unsigned char *>(target) + sizeof(SaveTarget)) -
                    (reinterpret_cast<unsigned char *>(&target->data) + usedSize);
    if (remaining > 0) {
        memset(reinterpret_cast<unsigned char *>(&target->data) + usedSize, 0, remaining);
    }
}

extern "C" void __fastcall SaveGet_RegisterNextUnitState(SaveNextUnitState *state)
{
    int usedSize = 0;

    switch (state->type) {
    case 3:
        usedSize = sizeof(state->data.values);
        break;
    case 5:
        SaveGet_RegisterTarget(&state->data.target);
        usedSize = sizeof(state->data.target);
        break;
    case 6:
        SaveGet_RegisterTarget(&state->data.target);
        usedSize = sizeof(state->data.target);
        break;
    case 0:
    case 1:
    case 2:
    case 4:
    case 7:
    case 8:
    case 9:
        usedSize = sizeof(state->data.value);
        break;
    default:
        g_errorFile = DR_STR(g_savegetSourcePathLine854, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 854;
        Game_Error(
            4,
            DR_STR(g_savegetUnknownNextUnitStateFormat, "Unknown nextunitstate type %d - cannot continue to save."),
            state->type);
        break;
    }

    int remaining = (reinterpret_cast<unsigned char *>(state) + sizeof(SaveNextUnitState)) -
                    (reinterpret_cast<unsigned char *>(&state->data) + usedSize);
    if (remaining > 0) {
        memset(reinterpret_cast<unsigned char *>(&state->data) + usedSize, 0, remaining);
    }
}
