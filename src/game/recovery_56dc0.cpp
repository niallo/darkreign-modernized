/*
 * Reconstructed from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x00056dc0, Size: 129 bytes (0x81)
 * Source file clue: D:\Dev\Projects\DarkReign\Trail.c (lines 396, 401)
 * Provisional queue symbol: provisional_sub_56dc0
 */

#include <stdlib.h>
#include "retail_strings.h"

struct TrailWaypoint {
    unsigned char pad0[0x4];
    int x;
    int y;
    unsigned char pad1[0x4];
    TrailWaypoint *next;
};

struct TrailList {
    TrailWaypoint *head;
};

extern "C" {
extern char trailTp396[];                /* .data RVA 0x1db7ec: "tp" */
extern char retail_source_path_001db7f0[]; /* .data RVA 0x1db7f0: "D:\\Dev\\Projects\\DarkReign\\Trail.c" */
extern char retail_source_path_001db814[]; /* .data RVA 0x1db814: "D:\\Dev\\Projects\\DarkReign\\Trail.c" */

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);
}

extern "C" TrailWaypoint * __fastcall Trail_FindNearestWaypoint(
    TrailList *tp,
    int x,
    int y)
{
    int isFirst;
    int bestDist;
    TrailWaypoint *wp;

    if (!tp)
    {
        DR_ASSERT_AT(396, retail_source_path_001db7f0, trailTp396, "tp");
    }

    isFirst = 1;
    bestDist = x;
    for (wp = tp->head; wp != 0; wp = wp->next)
    {
        int dist = Line_HypotenuseAt(
            abs(x - wp->x),
            abs(y - wp->y),
            DR_STR(retail_source_path_001db814, "D:\\Dev\\Projects\\DarkReign\\Trail.c"),
            401);
        if (isFirst || dist < bestDist)
        {
            bestDist = dist;
            isFirst = 0;
        }
    }

    return wp;
}
