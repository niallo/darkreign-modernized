// GOG 2.1.0.46 DKREIGN.EXE [0x669e0, 0x66a23) (67 bytes).
// Igizone.c active-zone reverse notification helper: walks the active zone
// list backward from activeTail via prevactive, invoking each visible zone's
// callback (argument/notify at Zone+0x18) with the event code in ECX.
#include "igizone.h"

typedef void (__fastcall *ZoneNotifyFn)(int);

extern "C" {
extern Zone zones[98];
extern Zone *activeTail;

void __fastcall IgiZone_NotifyActiveReverse(int event)
{
    Zone *zone = activeTail;
    while (zone) {
        int id = zone->id;
        if (zones[id].flag17) {
            ZoneNotifyFn notify = (ZoneNotifyFn)zones[id].argument;
            if (notify)
                notify(event);
        }
        zone = zone->prevactive;
    }
}
}
