#include "region_stats.h"

extern "C" {
RegionStats g_regionStats[2000];
extern const float g_regionStatsExtentBias;
extern const double g_regionStatsMinimumBoxArea;
}

extern "C" void __fastcall RegionStats_Finalize(int index) {
    if (g_regionStats[index].cellCount) {
        g_regionStats[index].aspectRatio =
            (g_regionStats[index].maxRow - g_regionStats[index].minRow + g_regionStatsExtentBias) /
            (g_regionStats[index].maxColumn - g_regionStats[index].minColumn + g_regionStatsExtentBias);
        g_regionStats[index].centerRow =
            static_cast<float>(g_regionStats[index].rowSum) / g_regionStats[index].cellCount;
        g_regionStats[index].centerColumn =
            static_cast<float>(g_regionStats[index].columnSum) / g_regionStats[index].cellCount;
        float boxArea = static_cast<float>(
            (g_regionStats[index].maxRow - g_regionStats[index].minRow + 1) *
            (g_regionStats[index].maxColumn - g_regionStats[index].minColumn + 1));
        if (boxArea > g_regionStatsMinimumBoxArea)
            g_regionStats[index].fillRatio = g_regionStats[index].cellCount / boxArea;
    }
}

extern "C" {
extern const float g_regionStatsExtentBias = 1.0f;
extern const double g_regionStatsMinimumBoxArea = 1.0;
}
