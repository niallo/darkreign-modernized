// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x746f0, 0x7473a) (74 bytes), queue symbol @f_746f0@0.
// Semantic symbol: @Units_RegisterSaveBlocks@0 (Unitinit.c; called from save setup at 0x8e826).
// Profile: vc42-squad.
// Registers the allocated unit counter and each active UnitType table entry with Save_RegisterBlock.

#include "unit_type.h"

extern "C" {
extern int g_unitTypeCount;        // RVA 0x1e6ec0
extern int allocated_units;        // RVA 0x1e6ec8
extern UnitType g_unitTypes[200];  // RVA 0x244f28
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size); // RVA 0x8e300
}

extern "C" void __fastcall Units_RegisterSaveBlocks() {
    UnitType *type = g_unitTypes;
    Save_RegisterBlock(1, &allocated_units, 3, sizeof(allocated_units));
    for (int i = 0; i < g_unitTypeCount; ++i, ++type) {
        Save_RegisterBlock(3, type, 0x24, sizeof(UnitType));
    }
}
