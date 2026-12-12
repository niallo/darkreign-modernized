// LP64 override for src/recovery_c0f00.cpp (Target_VisibleToTeam).
// Uses canonical LP64 SquadMember from unit_full.h (flags @ 32, visibleToTeam @ 48).
#include "building_id.h"
#include "unit_full.h"
#include "unit_id.h"

struct Target {
    int type;
    union {
        struct {
            int x;
            int y;
        } tile;
        UnitId unitId;
        struct {
            BuildId buildId;
            int x;
            int y;
        } building;
    };
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

int __fastcall MapTile_IsVisible(int x, int y, int team);
int __fastcall provisional_sub_64100(BuildId *buildId);

static inline int Target_Validate(Target *target) {
    int valid;

    switch (target->type) {
    default:
        valid = 0;
        break;
    case 0:
        valid = 0;
        break;
    case 1:
        if (target->tile.x >= 0 && g_mapWidth > target->tile.x &&
            target->tile.y >= 0 && g_mapHeight > target->tile.y) {
            valid = 1;
        } else {
            target->type = 0;
            valid = 0;
        }
        break;
    case 2:
        if (UnitId_IsValid(&target->unitId) &&
            (target->unitId.unit->flags & 2)) {
            valid = 1;
        } else {
            target->type = 0;
            valid = 0;
        }
        break;
    case 3:
        if (provisional_sub_64100(&target->building.buildId)) {
            valid = 1;
        } else {
            target->type = 0;
            valid = 0;
        }
        break;
    }

    return valid;
}

int __fastcall Target_VisibleToTeam(Target *target, int team) {
    if (!Target_Validate(target)) {
        return 0;
    }

    switch (target->type) {
    case 1:
        return MapTile_IsVisible(target->tile.x, target->tile.y, team);
    case 2:
        return target->unitId.unit->visibleToTeam[team];
    case 3:
        return MapTile_IsVisible(target->building.x, target->building.y, team);
    default:
        return 0;
    }
}
}
