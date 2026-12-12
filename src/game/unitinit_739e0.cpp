// LP64 override for src/unitinit_739e0.cpp (Unit_SetTilePosition).
// Uses canonical LP64 SquadMember from unit.h instead of i386 0x12c/0x1d0/0x218 offsets.
#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"
#include <string.h>

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_67ac0(UnitPart *part);
void __fastcall Unit_UpdateShadowDisplay(SquadMember *unit);

extern int g_mapWidth;
extern int g_mapHeight;

extern const char g_setTilePosUnitCondition[];
extern const char literal_1e786c[];
extern const char g_setTilePosXMinCondition[];
extern const char literal_1e7898[];
extern const char g_setTilePosXMaxCondition[];
extern const char literal_1e78cc[];
extern const char g_setTilePosYMinCondition[];
extern const char literal_1e78f8[];
extern const char g_setTilePosYMaxCondition[];
extern const char literal_1e792c[];
}

extern "C" void __fastcall Unit_SetTilePosition(SquadMember *unit, int x, int y) {
    if (!unit)
        DR_ASSERT_AT(1209, literal_1e786c, g_setTilePosUnitCondition, "u");
    if (x <= 0)
        DR_ASSERT_AT(1210, literal_1e7898, g_setTilePosXMinCondition, "x>0");
    if (x >= g_mapWidth)
        DR_ASSERT_AT(1211, literal_1e78cc, g_setTilePosXMaxCondition, "x<mapsizex");
    if (y <= 0)
        DR_ASSERT_AT(1212, literal_1e78f8, g_setTilePosYMinCondition, "y>0");
    if (y >= g_mapHeight)
        DR_ASSERT_AT(1213, literal_1e792c, g_setTilePosYMaxCondition, "y<mapsizey");

    unit->x = x;
    unit->y = y;
    int px = x * 24;
    int py = y * 24;
    memcpy(unit->unknown134, &px, sizeof(px));
    memcpy(unit->unknown134 + 4, &py, sizeof(py));
    memcpy(unit->unknown1c8 + 8, &x, sizeof(x));
    memcpy(unit->unknown1c8 + 12, &y, sizeof(y));
    unit->unknown1c8[18] = 0;

    for (UnitPart *part = unit->parts; part != 0; part = part->next)
        provisional_sub_67ac0(part);

    Unit_UpdateShadowDisplay(unit);
}
