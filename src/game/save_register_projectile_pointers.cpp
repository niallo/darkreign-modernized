#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x81f80, 0x820d6) (342 bytes).
// Source unit: D:\Dev\Projects\DarkReign\saveget.c (line 892).
// Existing binding / queue symbol: @Save_RegisterProjectilePointers@4.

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

struct SaveProjectile {
    unsigned long header;            // +0x00
    void *weaponType;                // +0x04 (save type 0x27: WEAPONTYPE)
    UnitId sourceUnit;               // +0x08 (save type 0x20: UNIT)
    SaveTarget target;               // +0x10..0x23
    unsigned char state[0x30];       // +0x24..0x53
    void *displayElement;            // +0x54 (save type 0x0b: DISPLAYELEMENT)
    void *animType;                  // +0x58 (save type 0x05: ANIMTYPE)
    void *animFrame;                 // +0x5c (save type 0x30: ANIMFRAME)
    unsigned char animState[0x0c];   // +0x60..0x6b
    void *sprite;                    // +0x6c (save type 0x2d: SPRITE)
    unsigned char tailState[0x20];   // +0x70..0x8f
    SaveProjectile *prev;            // +0x90 (save type 0x1a: PROJECTILE)
    SaveProjectile *next;            // +0x94 (save type 0x1a: PROJECTILE)
};

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// Retail .data strings in saveget.c:
extern const char g_saveGetTargetErrorFile[];   // RVA 0x1eb0e8
extern const char g_saveGetTargetErrorFormat[]; // RVA 0x1eb10c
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

    int remaining = reinterpret_cast<dr_iptr>(target + 1) -
                    reinterpret_cast<dr_iptr>(reinterpret_cast<unsigned char *>(&target->data) + usedSize);
    if (remaining > 0) {
        memset(reinterpret_cast<unsigned char *>(&target->data) + usedSize, 0, remaining);
    }
}

extern "C" void __fastcall Save_RegisterProjectilePointers(SaveProjectile *projectile)
{
    if (g_saveFlags & 2) {
        UnitId_IsValid(&projectile->sourceUnit);
    }
    Save_RegisterPointer(&projectile->sourceUnit.unit, projectile->sourceUnit.unit, 0x20);

    SaveGet_RegisterTarget(&projectile->target);

    Save_RegisterPointer(&projectile->animType, projectile->animType, 0x05);
    Save_RegisterPointer(&projectile->animFrame, projectile->animFrame, 0x30);
    Save_RegisterPointer(&projectile->sprite, projectile->sprite, 0x2d);
    Save_RegisterPointer(&projectile->weaponType, projectile->weaponType, 0x27);
    Save_RegisterPointer(&projectile->displayElement, projectile->displayElement, 0x0b);
    Save_RegisterPointer(&projectile->prev, projectile->prev, 0x1a);
    Save_RegisterPointer(&projectile->next, projectile->next, 0x1a);
}
