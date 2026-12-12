// GOG 2.1.0.46 DKREIGN.EXE: canonical bindings at RVAs 0x80d50 and 0xc6df0.
#include "building_full.h"
#include "save.h"
#include "team_map_grid_sort_list.h"

// Same declaration as the canonical provider in src/save.cpp and
// include/save_condition.h; save.h currently declares only Save_RegisterBlock.
extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// RVA 0x80d50. The shared layout also governs the admitted Ai.c save caller.
extern "C" void __fastcall Save_RegisterTeamMapGridSortListArray(
    TeamMapGridSortListHeader *header)
{
    Save_RegisterPointer(&header->list, header->list, 1);
}

// RVA 0xc6df0. The pack-up provider's assertion identifies transporttype.
// Retail compares its 32-bit address unsigned against 1: every non-null
// address returns 1. No positive timer or pointer dereference is implied.
extern "C" int __fastcall Build_CanPack(Building *building)
{
    return building->type->transportType != 0;
}
