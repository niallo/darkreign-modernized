#include "building_id.h"
#include "map_element.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_id.h"

struct TargetRecord {
    int kind;
    union {
        struct {
            int x;
            int y;
        } ground;
        UnitId unit;
        struct {
            BuildId id;
            int x;
            int y;
        } building;
    } data;
};

extern "C" {
extern int g_mapWidth;  // RVA 0x1e5a7c
extern int g_mapHeight; // RVA 0x1e5a80

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall provisional_sub_64100(BuildId *ref);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall Unit_FogTerrainModifier(SquadMember *unit);

extern const char g_targetAssertCond[];        // RVA 0x1fa5f8 ("target")
extern const char retail_source_path_001fa600[]; // RVA 0x1fa600 ("D:\\Dev\\Projects\\DarkReign\\Target.c")
extern const char retail_source_path_001fa624[]; // RVA 0x1fa624 ("D:\\Dev\\Projects\\DarkReign\\Target.c")
extern const char retail_source_path_001fa648[]; // RVA 0x1fa648 ("D:\\Dev\\Projects\\DarkReign\\Target.c")
}

static inline int Target_IsValid(TargetRecord *target) {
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
        if (UnitId_IsValid(&target->data.unit) && (target->data.unit.unit->flags & 2)) {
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

extern "C" int __fastcall Target_TerrainModifier(TargetRecord *target) {
    if (!target) {
        DR_ASSERT_FILE_AT(191, retail_source_path_001fa600,
                          "D:\\Dev\\Projects\\DarkReign\\Target.c",
                          g_targetAssertCond, "target");
    }
    if (!Target_IsValid(target)) {
        return 0;
    }
    switch (target->kind) {
    case 2:
        return Unit_FogTerrainModifier(target->data.unit.unit);
    case 3:
        return Line_MapElementAt(target->data.building.x, target->data.building.y,
                                 DR_STR(retail_source_path_001fa624,
                                        "D:\\Dev\\Projects\\DarkReign\\Target.c"),
                                 202)->words[6] & 31;
    case 1:
        return Line_MapElementAt(target->data.ground.x, target->data.ground.y,
                                 DR_STR(retail_source_path_001fa648,
                                        "D:\\Dev\\Projects\\DarkReign\\Target.c"),
                                 205)->words[6] & 31;
    }
    return 0;
}
