// GOG 2.1.0.46 DKREIGN.EXE. Tiny Build.c / Orders.c adapters.
// RVA provenance is retained below; dependency names reuse the existing ledger.
#include "building_full.h"
struct SquadMember;
typedef SquadMember Unit;
#include "file_record.h"
extern "C" {
void __fastcall Build_UpdateUnitQueue(Building *, int);
void __fastcall provisional_sub_a0e40(Unit *);
void __fastcall Unitact_ResetActionTimer(Unit *);
void __fastcall Unit_ClearCargoAndResumeTransport(Unit *);
// Existing claimed identities; original names remain unknown.
void __fastcall provisional_Unitact_c_routine_at_0xa1190(Unit *);
void __fastcall provisional_Unitact_c_routine_at_0xa2040(Unit *);
void __fastcall Unit_BeginLocalTrail(Unit *, unsigned);
void __fastcall Unit_TogglePartState(Unit *);
// 0xc9d70: existing binding's name is historical; retail reads list count.
unsigned __fastcall Building_GetUpgradeLevel(Building *building) {
    return UnitList_GetCount(&building->unitList);
}
// 0xcc510 / 0xcc520: meaning of the shared unknown110 field is unresolved.
void __fastcall Building_SetControlFlag(Building *building) { building->unknown110 = 1; }
void __fastcall Building_ClearControlFlag(Building *building) { building->unknown110 = 0; }
// 0xcccf0
void __fastcall Build_UpdateUnitQueueThunk(Building *building, int mode) { Build_UpdateUnitQueue(building, mode); }
// 0xce8f0 (queue provisional_sub_ce8f0)
void __fastcall Orders_ResetActionTimer(Unit *unit) { Unitact_ResetActionTimer(unit); }
// 0xce900 (queue provisional_sub_ce900)
void __fastcall Orders_ResumeTransport(Unit *unit) { Unit_ClearCargoAndResumeTransport(unit); }
// 0xce910 (queue provisional_sub_ce910)
void __fastcall Orders_ResetOrderTick(Unit *unit) { provisional_Unitact_c_routine_at_0xa1190(unit); }
// 0xcece0 (queue provisional_sub_cece0): FileRecord payload byte at +8.
void __fastcall Orders_BeginLocalTrail(Unit *unit, const FileRecord *record) { Unit_BeginLocalTrail(unit, record->payload[0]); }
// 0xcfc60 / 0xcfc70 (queue provisional_sub_cfc60 / provisional_sub_cfc70)
void __fastcall Orders_TogglePartState(Unit *unit) { Unit_TogglePartState(unit); }
void __fastcall Orders_SetOrderNineteen(Unit *unit) { provisional_Unitact_c_routine_at_0xa2040(unit); }
}
class MapEditor { public: MapEditor(); };
extern "C" MapEditor g_mapEditor;
#include <stddef.h>
inline void *operator new(size_t, void *storage) { return storage; }
// 0xd9eb0 (queue provisional_sub_d9eb0): singleton constructor adapter.
extern "C" void MapEditor_InitializeSingleton() { new (&g_mapEditor) MapEditor; }
// 0xce7a0 remains blocked: Unit +0x90 needs a source-supported shared field;
// this worker cannot modify include/. No raw-offset substitute is admitted.
