/*
 * Reconstructed from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x0004d530, Size: 138 bytes (0x8a)
 * Source file clue: D:\Dev\Projects\DarkReign\Aibuild.c (line 3087)
 * Provisional queue symbol: provisional_sub_4d530
 */

#include "retail_strings.h"

struct AibuildFootprintBits {
    int pad0 : 16;
    int width : 4;
    int height : 4;
    int pad1 : 8;
};

struct AibuildBuildingType {
    unsigned char pad0[0x224];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_0[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_4[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_5[4];
#endif
    AibuildFootprintBits footprint;
    unsigned char pad1[0x27c - 0x228];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_3[4];
#endif
    unsigned int flags;
};

struct AibuildContext {
    void *placementGrid;
};

extern "C" {
extern char aibuildBtCondition_001d82c4[];
extern char retail_source_path_001d82c8[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall provisional_sub_4c6c0(AibuildBuildingType *bt, int x, int y);
int __fastcall Aibuild_CheckAdjacentPlacement(AibuildBuildingType *bt, int x, int y);
int __fastcall AIBuild_IsRectangleReserved(void *grid, int x, int y, int width, int height);
}

extern "C" int __fastcall Aibuild_CanPlaceBuildingAt_4d530(
    AibuildContext *ctx,
    int unusedArg,
    AibuildBuildingType *bt,
    int x,
    int y)
{
    (void)unusedArg;

    if (!bt)
    {
        DR_ASSERT_AT(3087, retail_source_path_001d82c8, aibuildBtCondition_001d82c4, "bt");
    }

    if (!(bt->flags & 0x100))
    {
        if (!provisional_sub_4c6c0(bt, x, y))
        {
            return 0;
        }
    }
    else
    {
        if (!Aibuild_CheckAdjacentPlacement(bt, x, y))
        {
            return 0;
        }
    }

    return AIBuild_IsRectangleReserved(
        ctx->placementGrid,
        x,
        y,
        bt->footprint.width,
        bt->footprint.height) == 0;
}
