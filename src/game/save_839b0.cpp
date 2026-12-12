#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x839b0, 0x83cb9) (777 bytes).
// Former queue symbol: provisional_sub_839b0.
// Source unit: D:\\Dev\\Projects\\DarkReign\\saveget.c
// Walks a PART (save type 0x14, 0xc0 bytes) list via nextPart, running the
// same per-part pointer registration as SaveGet_RegisterPart (RVA 0x831c0)
// and then registering each part as a block. Jump tables at RVA 0x83cbc..0x83d04.
#include <string.h>

#include "building_id.h"
#include "game_error.h"
#include "retail_strings.h"
#include "unit_id.h"
#include "save.h"
#include "unit_part_draw.h"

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

struct SavePartStateInfo {
    int state;
    union {
        int value;
        SaveTarget target;
        unsigned char raw[0x20];
    } data;
};

struct SaveExpl {
    int id;
};

struct SaveExplId {
    SaveExpl *expl;
    int id;
};

struct SavePartRecord {
    PartType *type;
    int id;
    SavePartStateInfo currentState;
    SavePartStateInfo nextState;
    PartDrawInfo draw;
    unsigned char unknown60[0x04];
    SortDisplayElement *displayElement;
    unsigned char unknown68[0x40];
    SaveExplId explId;
    unsigned char unknownB0[0x04];
    void *ownerUnit;
    SavePartRecord *nextPart;
    SavePartRecord *prevPart;
};

DR_I386_SIZE_CHECK(SaveTargetSizeCheck, sizeof(SaveTarget) == 0x14);
DR_I386_SIZE_CHECK(SavePartStateInfoSizeCheck, sizeof(SavePartStateInfo) == 0x24);
DR_I386_SIZE_CHECK(SavePartRecordSizeCheck, sizeof(SavePartRecord) == 0xc0);

extern "C" {
extern unsigned g_saveFlags;
extern const char g_saveGetPartStateErrorFile[]; // RVA 0x1eb1a0 (retail_source_path_001eb1a0)
extern const char g_saveGetPartStateErrorText[]; // RVA 0x1eb1c4
extern const char g_saveGetTargetErrorFile[];    // RVA 0x1eb0e8 (retail_source_path_001eb0e8)
extern const char g_saveGetTargetErrorFormat[];  // RVA 0x1eb10c

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall SaveGet_BuildId(BuildId *ref); // RVA 0x82480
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

static inline void registerExplId(SaveExplId *ref) {
    if (g_saveFlags & 2) {
        if (!ref->expl || ref->id != ref->expl->id) {
            ref->id = -1;
            ref->expl = 0;
        }
    }
    Save_RegisterPointer(&ref->expl, ref->expl, 0x0c);
}

static inline void registerTarget(SaveTarget *target, int inlineBuildId) {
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
        if (inlineBuildId) {
            registerBuildId(&target->data.buildTarget.buildId);
        } else {
            SaveGet_BuildId(&target->data.buildTarget.buildId);
        }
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

static inline void registerPartStateInfo(SavePartStateInfo *stateInfo, int inlineBuildId) {
    int used = 0;

    switch (stateInfo->state) {
    case 0:
    case 4:
        break;
    case 2:
        registerTarget(&stateInfo->data.target, inlineBuildId);
        used = sizeof(stateInfo->data);
        break;
    case 1:
    case 3:
        used = sizeof(int);
        break;
    default:
        g_errorFile = DR_STR(g_saveGetPartStateErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 1223;
        Game_Error(
            4,
            DR_STR(g_saveGetPartStateErrorText, "Unknown partstateinto state %d - cannot continue to save."),
            stateInfo->state);
        break;
    }

    int remaining = reinterpret_cast<unsigned char *>(stateInfo + 1) - (stateInfo->data.raw + used);
    if (remaining > 0) {
        memset(stateInfo->data.raw + used, 0, remaining);
    }
}

extern "C" void __fastcall SaveGet_RegisterPartList(SavePartRecord *part) {
    while (part) {
        registerPartStateInfo(&part->currentState, 1);
        registerPartStateInfo(&part->nextState, 0);

        Save_RegisterPointer(&part->draw.sprite, part->draw.sprite, 0x2d);
        registerExplId(&part->explId);

        Save_RegisterPointer(&part->type, part->type, 0x17);
        Save_RegisterPointer(&part->displayElement, part->displayElement, 0x0b);
        Save_RegisterPointer(&part->ownerUnit, part->ownerUnit, 0x20);
        Save_RegisterPointer(&part->nextPart, part->nextPart, 0x14);
        Save_RegisterPointer(&part->prevPart, part->prevPart, 0x14);
        Save_RegisterBlock(0, part, 0x14, sizeof(SavePartRecord));

        part = part->nextPart;
    }
}
