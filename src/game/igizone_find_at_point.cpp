// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x66910, 0x6695e) (78 bytes).
// Original source unit: D:\Dev\Projects\DarkReign\Igizone.c.
// Existing config/bindings.json symbol: @IgiZone_FindAtPoint@8.
// Walks the active Zone linked list (`activeHead`, RVA 0x346a14) and returns the
// ID of the first visible zone (`flag17 != 0`) whose inclusive bounding box
// `[lx..rx] x [ly..ry]` contains `(x, y)`, or 0 if none matches.

#include "igizone.h"

extern "C" {
extern Zone *activeHead; // RVA 0x346a14 (_activeHead)
}

extern "C" int __fastcall IgiZone_FindAtPoint(int x, int y) {
    Zone *zone = activeHead;
    while (zone) {
        if (zone->flag17 &&
            zone->lx <= x && zone->rx >= x &&
            zone->ly <= y && zone->ry >= y) {
            return zone->id;
        }
        zone = zone->nextactive;
    }
    return 0;
}
