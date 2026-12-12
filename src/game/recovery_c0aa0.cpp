// LP64 override for src/recovery_c0aa0.cpp (Target_IsValid).
// Uses canonical SquadMember from unit.h (flags at LP64 offset 32, not i386 0x18).
#include "building_id.h"
#include "unit.h"
#include "unit_id.h"

struct TargetRef {
    int kind;
    union {
        struct {
            int x;
            int y;
        } tile;
        UnitId unit;
        BuildId bldg;
    } data;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

int __fastcall provisional_sub_64100(void *buildRef);
}

extern "C" int __fastcall Target_IsValid(TargetRef *target) {
    switch (target->kind) {
    case 0:
        return 0;
    case 1:
        if (target->data.tile.x >= 0 && g_mapWidth > target->data.tile.x &&
            target->data.tile.y >= 0 && g_mapHeight > target->data.tile.y) {
            break;
        }
        target->kind = 0;
        return 0;
    case 2:
        if (UnitId_IsValid(&target->data.unit) && (target->data.unit.unit->flags & 2)) {
            break;
        }
        target->kind = 0;
        return 0;
    case 3:
        if (provisional_sub_64100(&target->data.bldg)) {
            break;
        }
        target->kind = 0;
        return 0;
    default:
        return 0;
    }
    return 1;
}
