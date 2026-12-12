// LP64 override for src/igizone_activate_mask.cpp (RVA 0x66c80).
// Uses canonical Zone layout from include/igizone.h (136-byte stride on LP64).
#include "igizone.h"

extern "C" {
extern Zone *activeHead, *activeTail;
extern char igiIndexCondition66c80[];
extern char igiIndexFile66c80[];
void __fastcall Game_Assert(int, const char *, const char *);
}

static inline void ClearActive()
{
    Zone *zone = activeHead;
    while (zone) {
        activeHead = zone->nextactive;
        zone->prevactive = 0;
        zone->nextactive = 0;
        zone = activeHead;
    }
    activeTail = 0;
}

static inline void Activate(int zd)
{
    if (!(zd >= 0 && zd < 98))
        Game_Assert(96, igiIndexFile66c80, igiIndexCondition66c80);
    Zone *zone = &zones[zd];
    if (!zone->prevactive && !zone->nextactive) {
        if (activeTail) {
            activeTail->nextactive = zone;
            zone->prevactive = activeTail;
            activeTail = zone;
        } else {
            activeTail = zone;
            activeHead = zone;
        }
        zone->flag16 = 1;
    }
}

extern "C" void __fastcall provisional_Igizone_66c80(unsigned long mask)
{
    ClearActive();
    for (unsigned short zd = 0; zd < 98; ++zd) {
        if (zones[zd].value & mask)
            Activate(zd);
    }
}
