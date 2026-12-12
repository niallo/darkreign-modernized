// LP64 override for src/recovery_d1d6a960_lane09.cpp.
// Fixes Unit_GetTransportPassengerCount to use LP64 cargoList at offset 976.

#include "unit_state.h"
#include "unitlist.h"
#include "unitlist_layout.h"
#include "save_condition.h"

extern "C" {
extern int g_globalAllocationCount;
extern int g_trackedAllocationCount;
extern int parts_count;
extern int g_nextPartId;
extern int g_provisional_lineBuckets[];
extern const char *endcond_paths[];
void __fastcall provisional_Unitinit_c_routine_at_0x733b0(SquadMember *, int);

int __fastcall GlobalCount() { return g_globalAllocationCount; }
int __fastcall TotalCount() { return g_trackedAllocationCount; }
int __fastcall meterrain_helper_01() { return parts_count; }
void __fastcall UnitPart_ResetIdSequence() { g_nextPartId = 0; }
int __fastcall BuildQueue_GetUnitTypeCount(int unitType) {
    return g_provisional_lineBuckets[unitType];
}
unsigned __fastcall Unit_GetTransportPassengerCount(SquadMember *unit) {
    const UnitList *cargo = reinterpret_cast<const UnitList *>(
        reinterpret_cast<const unsigned char *>(unit) + 976);
    return UnitList_GetCount(cargo);
}
void __fastcall Unit_SetAlertMode(SquadMember *unit, int mode) {
    unit->activeAutonomy = mode;
    unit->autonomy = mode;
}
void __fastcall Unit_SetStanceMode(SquadMember *unit, int mode) {
    unit->activeSelfPreservation = mode;
    unit->selfPreservation = mode;
}
void __fastcall Unit_Destroy(SquadMember *unit) {
    provisional_Unitinit_c_routine_at_0x733b0(unit, 1);
}
void __fastcall Unit_ReleaseWithoutDestroy(SquadMember *unit) {
    provisional_Unitinit_c_routine_at_0x733b0(unit, 0);
}
const char *__fastcall EndCondition_GetPath(int index) { return endcond_paths[index]; }
void __fastcall Save_RegisterTeamMapGridSortEntry(void **slot) {
    Save_RegisterPointer(slot, *slot, 0x76);
}
}
