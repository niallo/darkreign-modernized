// GOG 2.1.0.46 DKREIGN.EXE RVA [0x55460, 0x554e9) (137 bytes).
// Semantic name Mp_RegisterUnitEquivalents (legacy binding: @provisional_sub_55460@12).
// Called from unit definition parsing (0x93407 in src/tfunit_91030.cpp) to record
// the number of equivalent unit-type names for unit->index in g_mpEquivCounts and
// duplicate each 64-byte name string into mpSlots[unit->index][i].
// Note: retail allocates strlen(equivNames[i]) bytes (without +1 for the NUL
// terminator) via Game_Allocate before calling strcpy; this behavior is preserved
// from the retail binary.

#include <string.h>
#include "unit_type.h"

extern "C" {
extern void *mpSlots[200][6];        // RVA 0x331630
extern int g_mpEquivCounts[200];     // RVA 0x332c20
void *__fastcall Game_Allocate(unsigned size); // RVA 0x26220

void __fastcall Mp_RegisterUnitEquivalents(UnitType *unit, char (*equivNames)[64], int equivCount)
{
    g_mpEquivCounts[unit->index] = equivCount;
    for (int i = 0; i < equivCount; ++i) {
        char *copy = static_cast<char *>(Game_Allocate(strlen(equivNames[i]) + 1));
        strcpy(copy, equivNames[i]);
        mpSlots[unit->index][i] = copy;
    }
}
}
