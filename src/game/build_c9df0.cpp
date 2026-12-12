// LP64 override for src/build_c9df0.cpp (Build_UnloadGarrisonUnit, RVA 0xc9df0).
// Uses canonical LP64 Building (building_full.h) and SquadMember (unit.h).

#include "building_full.h"
#include "retail_strings.h"
#include "unit.h"

struct UnitListNode {
    UnitId u;
    UnitListNode *next;
    UnitListNode *prev;
};

extern "C" {
extern unsigned char g_buildingStateCanInteract[20][14];

extern const char g_buildUnloadUnitAssertCond1[];
extern const char g_buildUnloadUnitAssertFile1[];
extern const char g_buildUnloadUnitAssertCond2[];
extern const char g_buildUnloadUnitAssertFile2[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
UnitListNode *__fastcall UnitList_FindById(UnitList *list, int unitId);
void __fastcall provisional_UnitList_RemoveId(UnitList *list, int unitId);
int __fastcall provisional_sub_6d5f0(
    SquadMember *unit, int x, int y, int *outX, int *outY, int radius);
void __fastcall Unit_SetTilePosition(SquadMember *unit, int x, int y);
void __fastcall Unit_AddToTile(SquadMember *unit);

int __fastcall Build_UnloadGarrisonUnit(Building *b, int unitId) {
    UnitListNode *ul = UnitList_FindById(&b->unitList, unitId);
    if (!ul) {
        return 1;
    }

    if (g_buildingStateCanInteract[4][b->state]) {
        SquadMember *u = UnitId_GetUnit(&ul->u);
        if (!u) {
            DR_ASSERT_FILE_AT(
                4127, g_buildUnloadUnitAssertFile1,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildUnloadUnitAssertCond1, "u");
        }
        if (u->id != ul->u.id) {
            DR_ASSERT_FILE_AT(
                4128, g_buildUnloadUnitAssertFile2,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildUnloadUnitAssertCond2, "u->id == ul->u.unitid");
        }
        if (u) {
            int outX, outY;
            if (!provisional_sub_6d5f0(u, b->tileX, b->tileY, &outX, &outY, 3)) {
                return 0;
            }
            provisional_UnitList_RemoveId(&b->unitList, u->id);
            Unit_SetTilePosition(u, outX, outY);
            Unit_AddToTile(u);
        }
        return 1;
    }

    return 0;
}
}
