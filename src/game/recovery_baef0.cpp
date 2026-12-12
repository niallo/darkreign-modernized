// Port LP64 override for src/recovery_baef0.cpp (IgiEvnt_OnSpecialPackButton).
// Uses canonical zones[0x60] (igizone.h), canonical Building (building_full.h),
// and canonical SquadMember (unit.h: buildingPackage @ 320, destinationBuilding @ 488).
#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "building_full.h"
#include "unit.h"
#include "retail_strings.h"

struct UnitListIterator {
    alignas(8) unsigned char opaque[0x80];
};

static inline unsigned int *unitBuildingPackage(SquadMember *u) {
    return *reinterpret_cast<unsigned int **>(reinterpret_cast<unsigned char *>(u) + 320);
}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_HasBuildingPackage(void *unit);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
Building *__fastcall BuildId_Get(UnitBuildId *buildId);
int __fastcall Build_CanPack(Building *building);
void __fastcall Orders_QueuePackBuilding(int team, unsigned int buildingId);

extern Building *g_igiSelectedBuilding;           // RVA 0x343d84
extern unsigned short g_igiSelectedBuildingIndex; // RVA 0x347148
extern const char g_igiStdBtnTypeCond[];          // RVA 0x1f8dc8
extern const char g_igiEvntAssertFile[];          // RVA 0x1f8df0
}

static inline Building *IgiEvnt_GetOwnedSelectedBuilding()
{
    return (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam)
               ? g_igiSelectedBuilding
               : 0;
}

extern "C" void __fastcall IgiEvnt_OnSpecialPackButton(int event)
{
    UnitListIterator iter;
    int enabled;

    if ((IgiEvnt_GetOwnedSelectedBuilding() &&
         Build_CanPack(g_igiSelectedBuilding)) ||
        (g_igiSelectedUnit &&
         Unit_HasBuildingPackage(g_igiSelectedUnit))) {
        enabled = 1;
    } else {
        enabled = 0;
    }

    if (zones[0x60].type != 0) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (zones[0x60].button.active != enabled) {
        zones[0x60].button.active = enabled;
        IgiZone_Invalidate(0x60);
    }

    if (IgiEvnt_HandleButtonEvent(0x60, event, 0) == 1) {
        if (IgiEvnt_GetOwnedSelectedBuilding()) {
            if (Build_CanPack(g_igiSelectedBuilding)) {
                Orders_QueuePackBuilding(g_viewTeam, static_cast<unsigned int>(g_igiSelectedBuilding->id));
            }
        } else if (g_igiSelectedUnit) {
            if (Unit_HasBuildingPackage(g_igiSelectedUnit)) {
                SquadMember *selectedUnit = reinterpret_cast<SquadMember *>(g_igiSelectedUnit);
                IgiEvnt_SetMode(9);
                g_igiSelectedBuildingIndex =
                    static_cast<unsigned short>(*unitBuildingPackage(selectedUnit));
            } else {
                SquadMember *unit;
                Building *building = 0;
                provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                while ((unit = provisional_Iterate_06b7e0(&iter)) != 0) {
                    building = BuildId_Get(&unit->destinationBuilding);
                    if (building) {
                        break;
                    }
                }
                if (building) {
                    Orders_QueuePackBuilding(g_viewTeam, static_cast<unsigned int>(building->id));
                }
            }
        }
    }
}
