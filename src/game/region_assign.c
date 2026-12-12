#include "region_stats.h"

int g_regionComponentCount;
extern const double g_regionMinimumAspect;
extern const double g_regionMaximumAspect;
extern const double g_regionMinimumFill;
extern const double g_regionMaximumFill;
void __fastcall RegionLabels_FloodFill(unsigned short **labels, int row, int column,
                                      unsigned short label, int height, int width);
void __fastcall RegionLabels_Remove(unsigned short **labels, int row, int column,
                                   unsigned short label, int height, int width);

static __inline int keepRegion(unsigned short label) {
    int count = g_regionStats[label - 1].cellCount;
    double aspect, fill;
    if (count < 50 || count > 150)
        return 0;
    aspect = g_regionStats[label - 1].aspectRatio;
    if (!(aspect >= g_regionMinimumAspect && aspect <= g_regionMaximumAspect))
        return 0;
    fill = g_regionStats[label - 1].fillRatio;
    if (!(fill >= g_regionMinimumFill && fill <= g_regionMaximumFill))
        return 0;
    return g_regionStats[label - 1].maxRow - g_regionStats[label - 1].minRow <= 20 &&
           g_regionStats[label - 1].maxColumn - g_regionStats[label - 1].minColumn <= 20;
}

void __fastcall RegionLabels_Assign(unsigned short **labels, int shapeFilter,
                                   int height, int width) {
    int column, row;
    unsigned short label;
    g_regionComponentCount = 0;
    label = 1;
    for (row = 0; row < height; ++row) {
        for (column = 0; column < width; ++column) {
            if (labels[row][column] == 2001) {
                int index = g_regionComponentCount;
                g_regionStats[index].cellCount = 0;
                g_regionStats[index].minColumn = 1000;
                g_regionStats[index].maxColumn = -1;
                g_regionStats[index].minRow = 1000;
                g_regionStats[index].maxRow = -1;
                g_regionStats[index].rowSum = 0;
                g_regionStats[index].columnSum = 0;
                RegionLabels_FloodFill(labels, row, column, label, height, width);
                RegionStats_Finalize(label - 1);
                if (shapeFilter && !keepRegion(label)) {
                    RegionLabels_Remove(labels, row, column, label, height, width);
                } else {
                    ++label;
                    ++g_regionComponentCount;
                    if (label > 2000)
                        label = 1;
                }
            }
        }
    }
}

const double g_regionMinimumAspect = 0.55;
const double g_regionMaximumAspect = 1.7;
const double g_regionMinimumFill = 0.65;
const double g_regionMaximumFill = 1.001;
