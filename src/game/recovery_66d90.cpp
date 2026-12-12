// LP64 override for src/recovery_66d90.cpp (IgiZone_ResetAll).
// Uses canonical Zone layout from igizone.h.

#include "igizone.h"

extern "C" {

extern Zone *activeHead;
extern Zone *activeTail;
extern int zoneCount;

void __fastcall IgiZone_ResetAll(void)
{
    for (int i = 0; i < 98; i++) {
        zones[i].prevactive = 0;
        zones[i].nextactive = 0;
    }
    activeHead = 0;
    activeTail = 0;
    zoneCount = 0;
}

}
