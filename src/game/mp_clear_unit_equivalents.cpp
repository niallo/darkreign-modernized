// GOG 2.1.0.46 DKREIGN.EXE RVA [0x554f0, 0x55544) (84 bytes).
// Legacy binding: @provisional_sub_554f0@4 -> semantic name @Mp_ClearUnitEquivalents@4.
// Companion to Mp_RegisterUnitEquivalents (0x55460, src/mp_register_unit_equivalents.cpp).
// Clears g_mpEquivCounts[unit->index] and frees each allocated equivalent-name string
// slot in mpSlots[unit->index][i] via Game_FreeSlot.

#include "unit_type.h"

extern "C" {

extern void *mpSlots[200][6];                 // RVA 0x331630
extern int g_mpEquivCounts[200];              // RVA 0x332c20
extern void __fastcall Game_FreeSlot(void **slot); // RVA 0x262e0

void __fastcall Mp_ClearUnitEquivalents(UnitType *unit)
{
    int count = g_mpEquivCounts[unit->index];
    g_mpEquivCounts[unit->index] = 0;
    for (int i = 0; i < count; ++i) {
        Game_FreeSlot(&mpSlots[unit->index][i]);
        mpSlots[unit->index][i] = 0;
    }
}

} // extern "C"
