// Recovery of RVA 0x667d0 (122 bytes) — IgiZone_Activate (queue symbol: provisional_sub_667d0)
// Source: D:\Dev\Projects\DarkReign\Igizone.c (assert at line 96)
// Appends zones[zd] to the active doubly-linked list if not already linked, and marks flag16 (dirty) = 1.

#include "igizone.h"
#include "retail_strings.h"

extern "C" {
Zone *activeHead = {}; // RVA 0x346a14 (_activeHead)
Zone *activeTail = {}; // RVA 0x346a18 (_activeTail)

extern char igiIndexCondition66c80[]; // RVA 0x1e3630 (_igiIndexCondition66c80): "zd>=0 && zd<ZD_MAXIMUM"
extern char igiIndexFile66c80[];      // RVA 0x1e3648 (_igiIndexFile66c80): "D:\\Dev\\Projects\\DarkReign\\Igizone.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

void __fastcall IgiZone_Activate(int zd)
{
    Zone *zone;

    if (zd < 0 || zd >= 98) {
        DR_ASSERT_AT(96, igiIndexFile66c80, igiIndexCondition66c80, "zd>=0 && zd<ZD_MAXIMUM");
    }

    zone = &zones[zd];
    if (zone->prevactive == 0 && zone->nextactive == 0) {
        if (activeTail != 0) {
            activeTail->nextactive = zone;
            zone->prevactive = activeTail;
            activeTail = zone;
            zone->flag16 = 1;
        } else {
            activeTail = zone;
            activeHead = zone;
            zone->flag16 = 1;
        }
    }
}
}
