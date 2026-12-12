#include "region_stats.h"

extern "C" {
extern const double g_regionMinimumAspect;
extern const double g_regionMaximumAspect;
extern const double g_regionMinimumFill;
extern const double g_regionMaximumFill;

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x5aed0, formerly provisional_sub_5aed0.
// ECX is a zero-based index into the shared 44-byte RegionStats records.
// The pinned VC4.2 x87 comparisons reject unordered aspect/fill values.
int __fastcall RegionStats_PassesShapeFilter(int index)
{
    RegionStats &stats = g_regionStats[index];
    if (stats.cellCount < 50 || stats.cellCount > 150)
        return 0;
    double aspect = stats.aspectRatio;
    if (aspect >= g_regionMinimumAspect && aspect <= g_regionMaximumAspect) {
        double fill = stats.fillRatio;
        if (fill >= g_regionMinimumFill && fill <= g_regionMaximumFill) {
            if (stats.maxRow - stats.minRow <= 20 &&
                stats.maxColumn - stats.minColumn <= 20)
                return 1;
            return 0;
        }
        return 0;
    }
    return 0;
}
}
