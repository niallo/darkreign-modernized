// LP64 override for src/build_teleport_unit_to_tile.cpp (Build_TeleportUnitToTile, RVA 0xca160).
// Uses canonical LP64 Building / BuildingType (building_full.h) and SquadMember (unit.h).

#include "building_full.h"
#include "retail_strings.h"
#include "unit.h"

struct ExplosionType;

struct UnitListNode {
    UnitId u;
    UnitListNode *next;
    UnitListNode *prev;
};

extern "C" {
extern const char g_buildTeleportUnitAssertCond1[];
extern const char retail_source_path_001fb590[];
extern const char g_buildTeleportUnitAssertCond2[];
extern const char retail_source_path_001fb5cc[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
UnitListNode *__fastcall UnitList_FindById(UnitList *list, int unitId);
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
void __fastcall provisional_UnitList_RemoveId(UnitList *list, int unitId);
int __fastcall provisional_sub_6d5f0(
    SquadMember *unit, int tileX, int tileY, int *outX, int *outY, int radius);
void __fastcall Unit_SetTilePosition(SquadMember *unit, int tileX, int tileY);
void __fastcall Unit_AddToTile(SquadMember *unit);
void __fastcall Unit_CreateExplosion(SquadMember *unit, ExplosionType *explosionType);

int __fastcall Build_TeleportUnitToTile(Building *b, int unitId, int tileX, int tileY) {
    UnitListNode *ul = UnitList_FindById(&b->unitList, unitId);
    if (!ul) {
        return 1;
    }

    if (!Map_IsInteriorTile(tileX, tileY)) {
        return 0;
    }

    SquadMember *u = UnitId_GetUnit(&ul->u);
    if (!u) {
        DR_ASSERT_FILE_AT(
            4359, retail_source_path_001fb590,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildTeleportUnitAssertCond1, "u");
    }
    if (u->id != ul->u.id) {
        DR_ASSERT_FILE_AT(
            4360, retail_source_path_001fb5cc,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildTeleportUnitAssertCond2, "u->id == ul->u.unitid");
    }

    if (u) {
        int outX, outY;
        if (!provisional_sub_6d5f0(u, tileX, tileY, &outX, &outY, 3)) {
            return 0;
        }
        provisional_UnitList_RemoveId(&b->unitList, u->id);
        Unit_SetTilePosition(u, outX, outY);
        Unit_AddToTile(u);
        Unit_CreateExplosion(u, reinterpret_cast<ExplosionType *>(b->type->teleportExplosion));
    }

    return 1;
}
}
