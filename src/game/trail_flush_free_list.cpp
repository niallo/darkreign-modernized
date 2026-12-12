// GOG 2.1.0.46 DKREIGN.EXE RVA [0x56460, 0x564a3) (67 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\Trail.c.
// Legacy binding: @provisional_sub_56460@0 (rename to @Trail_FlushFreeList@0).
//
// Frees every waypoint currently linked on trailFreeHead (RVA 0x1db544) via
// Game_FreeSlot (RVA 0x262e0), decrementing trailWaypointCount (RVA 0x1db548)
// for each freed node, and resets trailFreeHead to NULL.

struct TrailPoolWaypoint {
    unsigned long reserved[4];
    TrailPoolWaypoint *next; // +0x10
};

extern "C" {
extern TrailPoolWaypoint *trailFreeHead; // RVA 0x1db544
extern int trailWaypointCount;           // RVA 0x1db548
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0

void __fastcall Trail_FlushFreeList()
{
    TrailPoolWaypoint *current = trailFreeHead;
    while (current) {
        TrailPoolWaypoint *next = current->next;
        Game_FreeSlot(&current);
        current = next;
        --trailWaypointCount;
    }
    trailFreeHead = 0;
}
}
