/*
 * Retail RVA: 0x4a4c0, size 37 bytes (queue symbol: provisional_sub_4a4c0).
 * Increments the per-team construction count for a unit/building type, and
 * increments the team's pending building counter if the type is a building.
 */
extern "C" {

extern int proposed_counts[];            /* 0x332f60 */
extern int *g_aibuildConstructionCounts[]; /* 0x332f90 */

unsigned char __fastcall Prereq_IsBuilding(int typeIndex); /* 0xc30c0 */

void __fastcall Aibuild_IncrementConstructionCount(int teamIndex, int typeIndex)
{
    g_aibuildConstructionCounts[teamIndex][typeIndex]++;
    if (Prereq_IsBuilding(typeIndex)) {
        proposed_counts[teamIndex]++;
    }
}

}
