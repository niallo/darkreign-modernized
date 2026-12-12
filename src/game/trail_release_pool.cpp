// LP64 override for src/trail_release_pool.cpp (provisional_sub_564b0).
// Uses 32-bit unsigned int[4] so next is at offset 16, matching Waypoint (sizeof == 32).

#include "game_report.h"

struct TrailPoolWaypointView {
    unsigned int unknown[4];
    TrailPoolWaypointView *next;
};

extern "C" {
extern TrailPoolWaypointView *trailFreeHead;
extern int trailWaypointCount;
extern const char trailSource_1db5a4[];
extern const char trailRemainder_1db5c8[];
void __fastcall Game_FreeSlot(void *slot);

void __fastcall provisional_sub_564b0()
{
    TrailPoolWaypointView *current = trailFreeHead;
    while (current) {
        TrailPoolWaypointView *next = current->next;
        Game_FreeSlot(&current);
        current = next;
        --trailWaypointCount;
    }
    trailFreeHead = 0;
    if (trailWaypointCount) {
        g_reportFile = trailSource_1db5a4;
        g_reportLine = 114;
        Game_Report(4, trailRemainder_1db5c8, trailWaypointCount);
    }
}
}
