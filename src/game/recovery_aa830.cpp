// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0xaa830 (93 B).
// Queue symbol: @Tfscen_WriteRegionCallback@8.

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
extern char g_tfscenDefineRegionRectKeyword[];
extern char g_tfscenDefineRegionRectFormat[];
extern char g_tfscenDefineRegionCircleKeyword[];
extern char g_tfscenDefineRegionCircleFormat[];
}

struct ScenarioRegionRecord {
    int regionId;
    unsigned char isCircle;
    unsigned char pad05[3];
    int x1;
    int y1;
    int x2OrRadius;
    int y2;
};

extern "C" int __fastcall Tfscen_WriteRegionCallback(ScenarioRegionRecord *region, FILE *stream) {
    if (region->isCircle == 0) {
        fprintf(
            stream,
            DR_STR(g_tfscenDefineRegionRectFormat, "%s(%d r %d %d %d %d)\n"),
            DR_STR(g_tfscenDefineRegionRectKeyword, "DefineRegion"),
            region->regionId,
            region->x1,
            region->y1,
            region->x2OrRadius,
            region->y2
        );
        return 0;
    }

    fprintf(
        stream,
        DR_STR(g_tfscenDefineRegionCircleFormat, "%s(%d c %d %d %d)\n"),
        DR_STR(g_tfscenDefineRegionCircleKeyword, "DefineRegion"),
        region->regionId,
        region->x1,
        region->y1,
        region->x2OrRadius
    );
    return 0;
}
