// LP64 port override of Unitact_ActionHelper (RVA [0xa6810, 0xa6932)).
// Uses building_full.h + unit_full.h so Building::tileX/tileY/unitList and
// BuildingType::assocOffsetX/assocOffsetY match true arm64/LP64 offsets.

#include "building_full.h"
#include "retail_strings.h"
#include "unitlist_layout.h"

#define Building Building_IdStub
#include "unit_full.h"
#undef Building

struct UnitListIterator {
    int mode;
    void *current;
    unsigned char reserved[0x38];
};

extern "C" {
extern unsigned g_gameTick;
extern const char g_unitActActionHelperFile[];
extern const char g_unitActAssertUnit[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_IsStopped(Unit *u);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);
Unit *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
int __fastcall Unit_CanTransportUnit(Unit *transport, Unit *passenger);
void __fastcall provisional_UnitList_RemoveId(UnitList *list, int unitId);
void __fastcall provisional_Unitmisc_c_routine_at_0x6e3b0(Unit *transport, Unit *passenger);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(Unit *u, int x, int y, unsigned requestId);
void __fastcall provisional_sub_a0d50(Unit *u);

void __fastcall Unitact_ActionHelper(Unit *u)
{
    if (!u) {
        DR_ASSERT_FILE_AT(
            2319,
            g_unitActActionHelperFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActAssertUnit,
            "u");
    }

    if (Unit_IsStopped(u)) {
        Building *building =
            reinterpret_cast<Building *>(BuildId_Get(&u->sourceBuilding));
        if (building) {
            int padX = building->tileX + building->type->assocOffsetX;
            int padY = building->tileY + building->type->assocOffsetY + 1;
            if (u->x == padX && u->y == padY) {
                UnitListIterator iter;
                provisional_sub_6b7d0(&iter, &building->unitList);
                Unit *passenger;
                while ((passenger = provisional_Iterate_06b7e0(&iter)) != 0) {
                    if (Unit_CanTransportUnit(u, passenger)) {
                        provisional_UnitList_RemoveId(&building->unitList, passenger->id);
                        provisional_Unitmisc_c_routine_at_0x6e3b0(u, passenger);
                        break;
                    }
                }
                u->orderTick = g_gameTick + 30;
            } else if (u->destinationX <= 10) {
                Unit_RequestMove(u, padX, padY, PathRequest_NextId());
                u->destinationX++;
            } else {
                provisional_sub_a0d50(u);
            }
        } else {
            provisional_sub_a0d50(u);
        }
    }
}
}
