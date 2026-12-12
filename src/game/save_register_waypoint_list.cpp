// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x83d10, 0x83d4a) (58 bytes).
// Original source unit: Save.c / Saveget.c.
// Existing config/bindings.json symbol: @Save_RegisterWaypointList@4.
// Callers at RVAs 0x846fb and 0x847ab pass Waypoint * in ECX (__fastcall).
// Walks a doubly linked list of Waypoint nodes (24 bytes each, tag 0x26),
// registering each node's next (+0x10) and prev (+0x14) pointers and the node block itself.

#include "save.h"

struct Waypoint {
    unsigned char unknown00[0x10];
    Waypoint *next; // +0x10
    Waypoint *prev; // +0x14
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterWaypointList(Waypoint *waypoint) {
    while (waypoint) {
        Save_RegisterPointer(&waypoint->next, waypoint->next, 0x26);
        Save_RegisterPointer(&waypoint->prev, waypoint->prev, 0x26);
        Save_RegisterBlock(0, waypoint, 0x26, sizeof(Waypoint));
        waypoint = waypoint->next;
    }
}
