// LP64 override for src/igizone_set_secondary.cpp (IgiZone_AttachToPopup / provisional_sub_66c20).
// Uses canonical Zone layout from igizone.h (136-byte stride on LP64).
#include "igizone.h"

extern "C" {
extern char indexCondition66bc0[], indexFile66bc0[];
extern char secondCondition66bc0[], secondFile66bc0[];
void __fastcall Game_Assert(int, const char *, const char *);

void __fastcall IgiZone_AttachToPopup(int id, int secondId)
{
    if (!(id >= 0 && id < 98))
        Game_Assert(308, indexFile66bc0, indexCondition66bc0);
    if (!(secondId >= 0 && secondId < 98))
        Game_Assert(309, secondFile66bc0, secondCondition66bc0);
    zones[id].state = secondId;
    zones[id].flag17 = 0;
}

extern char condition66c20[], file66c20[];
void __fastcall provisional_sub_66c20(int id)
{
    if (!(id >= 0 && id < 98))
        Game_Assert(319, file66c20, condition66c20);
    zones[id].state = 0;
}
}
