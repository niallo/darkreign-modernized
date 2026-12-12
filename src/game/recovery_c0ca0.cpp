// LP64 override for src/recovery_c0ca0.cpp (Target_TilePosition).
// Uses canonical LP64 SquadMember from unit_full.h (flags @ 32, x/y @ 400/404).
#include "building_id.h"
#include "retail_strings.h"
#include "unit_full.h"
#include "unit_id.h"

struct TilePos {
    int x;
    int y;
};

struct TargetRecord {
    int kind;
    union {
        TilePos ground;
        UnitId unit;
        struct {
            BuildId id;
            TilePos tile;
        } building;
    } data;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern char retail_source_path_001fa56c[];
extern char retail_source_path_001fa598[];
extern char retail_source_path_001fa5d4[];
extern char g_targetTilePosAssertTarget[];
extern char g_targetTilePosAssertTilePos[];
extern char g_targetTilePosAssertValid[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall provisional_sub_64100(BuildId *ref);
}

static inline int Target_Valid(TargetRecord *target)
{
    int valid;

    switch (target->kind) {
    case 0:
        valid = 0;
        break;
    case 1:
        if (target->data.ground.x >= 0 && g_mapWidth > target->data.ground.x &&
            target->data.ground.y >= 0 && g_mapHeight > target->data.ground.y) {
            valid = 1;
        } else {
            target->kind = 0;
            valid = 0;
        }
        break;
    case 2:
        if (UnitId_IsValid(&target->data.unit) &&
            (target->data.unit.unit->flags & 2)) {
            valid = 1;
        } else {
            target->kind = 0;
            valid = 0;
        }
        break;
    case 3:
        if (provisional_sub_64100(&target->data.building.id)) {
            valid = 1;
        } else {
            target->kind = 0;
            valid = 0;
        }
        break;
    default:
        valid = 0;
        break;
    }

    return valid;
}

extern "C" void __fastcall Target_TilePosition(TargetRecord *target, TilePos *tilepos)
{
    if (!target) {
        DR_ASSERT_AT(165, retail_source_path_001fa56c, g_targetTilePosAssertTarget, "target");
    }
    if (!tilepos) {
        DR_ASSERT_AT(166, retail_source_path_001fa598, g_targetTilePosAssertTilePos, "tilepos");
    }
    if (!Target_Valid(target)) {
        DR_ASSERT_AT(167, retail_source_path_001fa5d4, g_targetTilePosAssertValid, "Target_Valid(target)");
    }

    switch (target->kind) {
    case 1:
        *tilepos = target->data.ground;
        break;
    case 2:
        tilepos->x = target->data.unit.unit->x;
        tilepos->y = target->data.unit.unit->y;
        break;
    case 3:
        *tilepos = target->data.building.tile;
        break;
    }
}
