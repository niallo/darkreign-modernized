// GOG 2.1.0.46 DKREIGN.EXE RVA [0x66a30, 0x66a62) (50 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\Igizone.c.
// Existing binding: @IgiZone_DispatchAllEvent@4.
//
// Iterates over all 98 zone slots in _zones (RVA 0x343dac, stride 0x74)
// and invokes each non-null zone callback (zones[index].argument at +0x18)
// with the event code in ECX.

#include "igizone.h"

typedef void (__fastcall *ZoneNotifyFn)(int);

extern "C" {
void __fastcall IgiZone_DispatchAllEvent(int event)
{
    for (unsigned short index = 0; index < 98; ++index) {
        ZoneNotifyFn notify = (ZoneNotifyFn)zones[index].argument;
        if (notify) {
            notify(event);
        }
    }
}
}
