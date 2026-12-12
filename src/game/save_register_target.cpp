#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x824c0, 0x8258f) (207 bytes), previous provisional symbol @provisional_824c0@4.
// Source unit: D:\Dev\Projects\DarkReign\saveget.c
// Standalone SaveTarget pointer-registration and union-tail zeroing callback.

#include <string.h>

#include "building_id.h"
#include "game_error.h"
#include "retail_strings.h"
#include "unit_id.h"

struct SavePointTarget {
    int x;
    int y;
};

struct SaveBuildTarget {
    BuildId buildId;
    int extra08;
    int extra0c;
};

struct SaveTarget {
    int mode;
    union {
        SavePointTarget point;
        UnitId unitId;
        SaveBuildTarget buildTarget;
        unsigned char raw[0x10];
    } data;
};

DR_I386_SIZE_CHECK(SaveTargetSizeCheck, sizeof(SaveTarget) == 0x14);

extern "C" {
extern unsigned g_saveFlags;                     // RVA 0x318a3c
extern const char g_saveGetTargetErrorFile[];    // RVA 0x1eb0e8 (retail_source_path_001eb0e8)
extern const char g_saveGetTargetErrorFormat[];  // RVA 0x1eb10c

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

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

extern "C" void __fastcall Save_RegisterTarget(SaveTarget *target) {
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

    int remaining = reinterpret_cast<unsigned char *>(target + 1) - (target->data.raw + used);
    if (remaining > 0) {
        memset(target->data.raw + used, 0, remaining);
    }
}
