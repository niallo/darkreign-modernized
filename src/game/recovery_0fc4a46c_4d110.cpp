/*
 * Reconstructed from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x0004d110, Size: 1050 bytes (0x41a)
 * Source file clue: D:\Dev\Projects\DarkReign\Aibuild.c (lines 3354..3422, inlined assert at 3087)
 * Queued symbol: provisional_sub_4d110
 * Original name clue: "AIBuild_CanMineFitHere Begins\n" / "AIBuild_CanMineFitHere Ends\n"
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

extern const char *g_reportFile;                    /* 0x327608 */
extern int g_reportLine;                            /* 0x32772c */
extern char aibuildBtCondition_001d82c4[];          /* 0x1d82c4: "bt" */
extern char retail_source_path_001d82c8[];          /* 0x1d82c8: "D:\\Dev\\Projects\\DarkReign\\Aibuild.c" */
extern char retail_source_path_001d8358[];          /* 0x1d8358: "D:\\Dev\\Projects\\DarkReign\\Aibuild.c" */
extern char retail_source_path_001d839c[];          /* 0x1d839c: "D:\\Dev\\Projects\\DarkReign\\Aibuild.c" */
extern char g_aibuildCanMineFitHereBegins[];        /* 0x1d837c: "AIBuild_CanMineFitHere Begins\n" */
extern char g_aibuildCanMineFitHereEnds[];          /* 0x1d83c0: "AIBuild_CanMineFitHere Ends\n" */

void __fastcall Game_Assert(int line, const char *file, const char *expr); /* 0x28740 */
int __fastcall AIBuild_IsRectangleReserved(void *teamState, int cellX, int cellY, int width, int height); /* 0x4b080 */
int __fastcall provisional_sub_4c6c0(AiBuildType *bt, int cellX, int cellY); /* 0x4c6c0 */
int __fastcall Aibuild_CheckAdjacentPlacement(AiBuildType *bt, int cellX, int cellY); /* 0x4c9b0 */
void __cdecl Game_Report(int level, const char *fmt, ...); /* 0x61c90 */

static inline int __fastcall Aibuild_CanPlaceBuildingAtInline(void *teamState, AiBuildType *bt, int cellX, int cellY)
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

int __fastcall AIBuild_CanMineFitHere(
    void *teamState,
    AiBuildType *bt,
    int centerX,
    int centerY,
    int *outX,
    int *outY)
{
    int done;
    int found;
    int radius;
    int offset;

    g_reportFile = DR_STR(retail_source_path_001d8358, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 3354;
    Game_Report(0x100, DR_STR(g_aibuildCanMineFitHereBegins, "AIBuild_CanMineFitHere Begins\n"));

    done = 0;
    found = 0;
    radius = 1;

    do {
        for (offset = 0; offset < radius && !done; offset++) {
            int cellX = centerX + (offset - radius / 2);
            int cellY = centerY - radius;
            if (Aibuild_CanPlaceBuildingAtInline(teamState, bt, cellX, cellY)) {
                done = 1;
                found = 1;
                *outX = cellX;
                *outY = cellY;
            }
        }

        for (offset = 0; offset < radius && !done; offset++) {
            int cellX = centerX + (offset - radius / 2);
            int cellY = centerY + radius;
            if (Aibuild_CanPlaceBuildingAtInline(teamState, bt, cellX, cellY)) {
                done = 1;
                found = 1;
                *outX = cellX;
                *outY = cellY;
            }
        }

        for (offset = 0; offset < radius && !done; offset++) {
            int cellX = centerX + radius;
            int cellY = centerY + (offset - radius / 2);
            if (Aibuild_CanPlaceBuildingAtInline(teamState, bt, cellX, cellY)) {
                done = 1;
                found = 1;
                *outX = cellX;
                *outY = cellY;
            }
        }

        for (offset = 0; offset < radius && !done; offset++) {
            int cellX = centerX - radius;
            int cellY = centerY + (offset - radius / 2);
            if (Aibuild_CanPlaceBuildingAtInline(teamState, bt, cellX, cellY)) {
                done = 1;
                found = 1;
                *outX = cellX;
                *outY = cellY;
            }
        }

        radius++;
        if (radius > bt->footprintWidth / 2 || radius > bt->footprintHeight / 2) {
            done = 1;
        }
    } while (!done);

    g_reportFile = DR_STR(retail_source_path_001d839c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 3422;
    Game_Report(0x100, DR_STR(g_aibuildCanMineFitHereEnds, "AIBuild_CanMineFitHere Ends\n"));

    return found;
}

}
