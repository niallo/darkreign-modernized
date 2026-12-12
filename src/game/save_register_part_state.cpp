#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x83040, 0x831a4) (356 bytes), symbol @SaveGet_RegisterPartState@4.
// Source unit: D:\Dev\Projects\DarkReign\saveget.c
// PARTSTATEINFO (save tag 0x16) pointer-registration and union-tail zeroing callback.

#include <string.h>

#include "building_id.h"
#include "game_error.h"
#include "retail_strings.h"
#include "save_part_state.h"
#include "unit_id.h"

static inline void registerUnitId(UnitId *ref) {
    if (g_saveFlags & 2) {
        UnitId_IsValid(ref);
    }
    Save_RegisterPointer(&ref->unit, ref->unit, 0x20);
}

static inline void registerBuildId(BuildId *ref) {
    if (g_saveFlags & 2) {
        if (ref->building != reinterpret_cast<Building *>(-1)) {
            if (!ref->building || ref->id != ref->building->id) {
                ref->id = -1;
                ref->building = 0;
            }
        }
    }
    Save_RegisterPointer(&ref->building, ref->building, 0x08);
}

static inline void registerTarget(SaveTarget *target) {
    int used = 0;

    switch (target->mode) {
    case 0:
        break;
    case 1:
        used = sizeof(SavePointTarget);
        break;
    case 2:
        registerUnitId(&target->data.unitId);
        used = sizeof(UnitId);
        break;
    case 3:
        registerBuildId(&target->data.buildTarget.buildId);
        used = sizeof(SaveBuildTarget);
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

    int remaining = (dr_iptr)((char *)(target + 1)) - (dr_iptr)((char *)&target->data + used);
    if (remaining > 0) {
        memset(target->data.raw + used, 0, remaining);
    }
}

extern "C" void __fastcall SaveGet_RegisterPartState(SavePartStateInfo *state) {
    int used = 0;

    switch (state->state) {
    case 0:
        break;
    case 1:
        used = sizeof(state->data.value);
        break;
    case 2:
        registerTarget(&state->data.target);
        used = sizeof(state->data);
        break;
    case 3:
        used = sizeof(state->data.value);
        break;
    case 4:
        break;
    default:
        g_errorFile = DR_STR(g_saveGetPartStateErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 1223;
        Game_Error(
            4,
            DR_STR(g_saveGetPartStateErrorText, "Unknown partstateinto state %d - cannot continue to save."),
            state->state);
        break;
    }

    int remaining = (dr_iptr)((char *)(state + 1)) - (dr_iptr)((char *)&state->data + used);
    if (remaining > 0) {
        memset(state->data.raw + used, 0, remaining);
    }
}
