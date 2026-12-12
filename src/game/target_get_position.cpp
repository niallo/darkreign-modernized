// LP64 override for src/target_get_position.cpp (Target_GetPosition).
// Uses canonical LP64 SquadMember from unit_full.h (flags @ 32, pixelX/Y @ 408/412).
#include "building_id.h"
#include "retail_strings.h"
#include "unit_full.h"
#include "unit_id.h"

struct PixelPos {
    int x;
    int y;
};

struct TargetRecord {
    int kind;
    union {
        PixelPos ground;
        UnitId unit;
        struct {
            BuildId id;
            PixelPos tile;
        } building;
    } data;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern char retail_source_path_001fa4d4[];
extern char retail_source_path_001fa504[];
extern char retail_source_path_001fa540[];
extern char g_targetAssertTarget[];
extern char g_targetAssertPixelPos[];
extern char g_targetAssertValid[];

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

extern "C" void __fastcall Target_GetPosition(TargetRecord *target, PixelPos *pixelpos)
{
    if (!target) {
        DR_ASSERT_AT(131, retail_source_path_001fa4d4, g_targetAssertTarget, "target");
    }
    if (!pixelpos) {
        DR_ASSERT_AT(132, retail_source_path_001fa504, g_targetAssertPixelPos, "pixelpos");
    }
    if (!Target_Valid(target)) {
        DR_ASSERT_AT(133, retail_source_path_001fa540, g_targetAssertValid, "Target_Valid(target)");
    }

    switch (target->kind) {
    case 1:
        *pixelpos = target->data.ground;
        pixelpos->x *= 24;
        pixelpos->y *= 24;
        break;
    case 2: {
        const unsigned char *u = reinterpret_cast<const unsigned char *>(target->data.unit.unit);
        pixelpos->x = *reinterpret_cast<const int *>(u + 408);
        pixelpos->y = *reinterpret_cast<const int *>(u + 412);
        break;
    }
    case 3:
        *pixelpos = target->data.building.tile;
        pixelpos->x *= 24;
        pixelpos->y *= 24;
        break;
    }
}
