// GOG 2.1.0.46 DKREIGN.EXE RVA [0x66990, 0x669d3) (67 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\Igizone.c.
// Existing binding: @IgiZone_DispatchActiveEvent@4.
//
// Walks the active zone list forward from activeHead (RVA 0x346a14) via
// nextactive (+0x1c), invoking each visible zone's callback (zones[id].argument
// at +0x18 when zones[id].flag17 at +0x17 is nonzero) with the event code in ECX.

#include "igizone.h"

typedef void (__fastcall *ZoneNotifyFn)(int);

extern "C" {
extern Zone zones[98];   // RVA 0x343dac
extern Zone *activeHead; // RVA 0x346a14

void __fastcall IgiZone_DispatchActiveEvent(int event)
{
    Zone *zone = activeHead;
    while (zone) {
        int id = zone->id;
        if (zones[id].flag17) {
            ZoneNotifyFn notify = (ZoneNotifyFn)zones[id].argument;
            if (notify)
                notify(event);
        }
        zone = zone->nextactive;
    }
}
}
