/*
 * Retail RVA: 0x4d090, size 123 bytes (queue symbol: provisional_sub_4d090).
 * Checks whether an AI building type can be placed at (cellX, cellY),
 * verifying footprint clearance and either adjacent or standard placement.
 */
#include "retail_strings.h"

struct AiBuildType {
    unsigned char pad000[0x224];
    int padBits : 16;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_0[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_4[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_550_5[4];
#endif
    int footprintWidth : 4;
    int footprintHeight : 4;
    int padBitsHigh : 8;
    unsigned char pad228[0x54];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_3[4];
#endif
    unsigned int flags;
};

extern "C" {

extern char aibuildBtCondition_001d82c4[];   /* 0x1d82c4: "bt" */
extern char retail_source_path_001d82c8[];   /* 0x1d82c8: "D:\\Dev\\Projects\\DarkReign\\Aibuild.c" */

void __fastcall Game_Assert(int line, const char *file, const char *expr); /* 0x28740 */
int __fastcall AIBuild_IsRectangleReserved(void *teamState, int cellX, int cellY, int width, int height); /* 0x4b080 */
int __fastcall provisional_sub_4c6c0(AiBuildType *bt, int cellX, int cellY); /* 0x4c6c0 */
int __fastcall Aibuild_CheckAdjacentPlacement(AiBuildType *bt, int cellX, int cellY); /* 0x4c9b0 */

int __fastcall Aibuild_CanPlaceBuildingAt(void *teamState, AiBuildType *bt, int cellX, int cellY)
{
    int canPlace = 0;

    if (!AIBuild_IsRectangleReserved(teamState, cellX, cellY, bt->footprintWidth, bt->footprintHeight)) {
        if (!bt) {
            DR_ASSERT_AT(3087, retail_source_path_001d82c8, aibuildBtCondition_001d82c4, "bt");
        }
        if ((bt->flags & 0x100)
                ? Aibuild_CheckAdjacentPlacement(bt, cellX, cellY)
                : provisional_sub_4c6c0(bt, cellX, cellY)) {
            canPlace = 1;
        }
    }

    return canPlace;
}

}
