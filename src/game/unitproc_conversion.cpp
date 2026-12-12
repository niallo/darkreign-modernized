// Port LP64 override for src/unitproc_conversion.cpp (provisional_sub_18000).
// Uses canonical LP64 SquadMember (unit_state.h), UnitType::morphTargetType @ 3680
// (matching unitinit_resolve_unit_types.cpp), and SquadMember::cargoList @ 976
// (matching unitinit_728f0.cpp & unitlist_6e4b0.cpp).
#include "unit_state.h"
#include "unit_type.h"
#include "unit_id_handle.h"

struct UnitList;

extern "C" {
extern const char retail_source_path_001c9794[], g_unitprocConversionError[];
extern const char *g_reportFile;
extern int g_reportLine;
void __cdecl Game_Report(int, const char *, ...);
int __fastcall UnitList_PopFront(UnitList *, SquadMember **, int *);
void __fastcall provisional_ListInsert(UnitList *, SquadMember *, int, int);
SquadMember *__fastcall provisional_ConvertUnit(SquadMember *, UnitType *, int);
void __fastcall ChangeUnitTeam(SquadMember *, int);
}

static inline UnitType *conversionType(SquadMember *u) {
    return *reinterpret_cast<UnitType **>(reinterpret_cast<unsigned char *>(u->type) + 3680);
}

static inline UnitList *containedUnits(SquadMember *u) {
    return reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(u) + 976);
}

extern "C" void __fastcall provisional_sub_18000(SquadMember *unit) {
    SquadMember *child;
    int id;
    int *conversionDelay = reinterpret_cast<int *>(unit->unknown104);
    int *conversionTick = reinterpret_cast<int *>(unit->unknown104 + 4);

    if ((*conversionTick)++ < *conversionDelay)
        return;
    unit->specialMode = 0;
    if (!conversionType(unit)) {
        g_reportFile = retail_source_path_001c9794;
        g_reportLine = 246;
        Game_Report(1, g_unitprocConversionError, unit->type->name);
        return;
    }
    if (UnitList_PopFront(containedUnits(unit), &child, &id) && child->id == id) {
        SquadMember *converted = provisional_ConvertUnit(child, conversionType(unit), 0);
        if (converted) {
            ChangeUnitTeam(converted, unit->teamIndex);
            provisional_ListInsert(containedUnits(unit), converted, converted->id, converted->teamIndex);
        }
    }
}
