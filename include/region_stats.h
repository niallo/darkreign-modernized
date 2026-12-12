#pragma once

typedef struct RegionStats {
    int cellCount;
    int minRow;
    int maxRow;
    int minColumn;
    int maxColumn;
    int rowSum;
    int columnSum;
    float aspectRatio;
    float fillRatio;
    float centerRow;
    float centerColumn;
} RegionStats;

#ifdef __cplusplus
extern "C" {
#endif

extern RegionStats g_regionStats[2000];
void __fastcall RegionStats_Finalize(int index);

#ifdef __cplusplus
}
#endif
