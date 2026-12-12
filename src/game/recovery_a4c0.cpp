/*
 * Retail RVA: 0xa4c0 (size 116 B)
 * Queue symbol: provisional_sub_a4c0
 * Semantic name: Terrain_BuildIntensityClassTable
 *
 * Populates the 64-entry terrain intensity class lookup table
 * g_terrainIntensityClass[0..63] by finding, for each level = i * 256,
 * the index j in [0..7] minimizing abs(provisional_terrain_offsets[j] - level).
 */

#include <stdlib.h>

extern "C" {

extern int terrain_offsets_add0[8];
extern unsigned char g_terrainIntensityClass[64];

void __cdecl Terrain_BuildIntensityClassTable(void)
{
    int index;
    int level;

    index = 0;
    for (level = 0; level < 0x4000; level += 256) {
        int bestValue = terrain_offsets_add0[0];
        int bestIndex = 0;
        int candidate;

        for (candidate = 1; candidate < 8; candidate++) {
            if (abs(terrain_offsets_add0[candidate] - level) < abs(bestValue - level)) {
                bestValue = terrain_offsets_add0[candidate];
                bestIndex = candidate;
            }
        }

        g_terrainIntensityClass[index++] = (unsigned char)bestIndex;
    }
}

}
