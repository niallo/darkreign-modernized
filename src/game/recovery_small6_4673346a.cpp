// LP64 override for src/recovery_small6_4673346a.cpp (IgiProgress_SetFrame + SlotList_ResetIndices).
// Uses canonical LP64 g_teamData[slot].unknownE0 + 48 and Building (building_full.h).

#include <string.h>
#include "building_full.h"
#include "igizone.h"
#include "team_data.h"

extern "C" {
extern int g_igiProgressBarFrame; // RVA 0x346fa8

void __fastcall IgiProgress_SetFrame(int frame) {
    g_igiProgressBarFrame = frame;
    IgiZone_Invalidate(82);
}

void __fastcall SlotList_ResetIndices(int slot) {
    if (slot < 0 || slot >= 9)
        return;
    Building *node = 0;
    memcpy(&node, g_teamData[slot].unknownE0 + 48, sizeof(node));
    while (node) {
        node->healthDirty = -1;
        node = node->nextTeam;
    }
}
}
