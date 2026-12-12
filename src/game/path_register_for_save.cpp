// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x5ef0, 0x5f17) (39 bytes).
// Original source unit clue: Path.c (immediately follows Path_GetLength at 0x5ee0);
// called from the master save-registration routine at RVA 0x8e803 alongside
// Random_RegisterSeeds, Build_RegisterForSave, and PathSearch_RegisterSaveState
// to register the two path-node allocation counters as 4-byte save blocks (mode 1, tag 3).
// Queue / legacy binding provenance: @f_5ef0@0.

#include "save.h"

extern "C" {
extern int g_allocatedPathNodeCount; // RVA 0x2131d8 (.data)
extern int g_pathPeakNodes;          // RVA 0x2131d4 (.data)
}

extern "C" void __fastcall Path_RegisterForSave(void) {
    Save_RegisterBlock(1, &g_allocatedPathNodeCount, 3, sizeof(g_allocatedPathNodeCount));
    Save_RegisterBlock(1, &g_pathPeakNodes, 3, sizeof(g_pathPeakNodes));
}
