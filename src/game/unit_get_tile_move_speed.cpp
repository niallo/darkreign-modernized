#include <stdlib.h>

#include "map_element.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall UnitType_GetTilePassability(UnitType *type, int x, int y,
    int *speed, int *maxSlope);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);

extern const char g_unitTileSpeedAssertCondition[];
extern const char retail_source_path_001e6058[];
extern const char drain_6d2a0_condition[];
extern const char drain_6d2a0_file[];
extern const char retail_source_path_001e6080[];
extern const char retail_source_path_001e60a8[];
}

static inline int Unit_IsAirborneKind(SquadMember *unit) {
    if (!unit) {
        DR_ASSERT_AT(532, drain_6d2a0_file, drain_6d2a0_condition, "u");
    }
    return unit->field08 == 4;
}

// GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x6d0e0 ([0x6d0e0, 0x6d1c0), 224 bytes),
// formerly provisional_sub_6d0e0 (Unitmisc.c).
// Computes a unit's effective movement speed between (fromX, fromY) and (toX, toY),
// combining UnitType::speed, tile passability speed, and elevation difference for
// non-kind-4 units, scaled by 1/100 (200 / 20000) and clamped to [1, 59].
extern "C" int __fastcall Unit_GetTileMoveSpeed(SquadMember *unit, int fromX,
    int fromY, int toX, int toY) {
    int tileSpeed;
    int maxSlope;

    if (!unit) {
        DR_ASSERT_AT(473, retail_source_path_001e6058,
            g_unitTileSpeedAssertCondition, "u");
    }

    UnitType_GetTilePassability(unit->type, toX, toY, &tileSpeed, &maxSlope);

    int speed = unit->type->speed * tileSpeed * 200;

    if (!Unit_IsAirborneKind(unit)) {
        MapElement *toTile = Line_MapElementAt(toX, toY,
            DR_STR(retail_source_path_001e6080,
                "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c"),
            480);
        int toHeight = toTile->words[6] & 0x1f;
        MapElement *fromTile = Line_MapElementAt(fromX, fromY,
            DR_STR(retail_source_path_001e60a8,
                "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c"),
            481);
        int fromHeight = fromTile->words[6] & 0x1f;
        speed -= abs(toHeight - fromHeight);
    }

    speed /= 20000;
    if (speed >= 59) {
        speed = 59;
    }
    if (speed <= 1) {
        speed = 1;
    }
    return speed;
}
