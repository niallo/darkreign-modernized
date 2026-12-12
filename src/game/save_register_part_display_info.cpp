// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x831b0, 0x831ba).
// Save type 0x15 (PARTDISPLAYINFO) pointer registration callback.
#include "unit_part_draw.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterPartDisplayInfo(PartDrawInfo *record)
{
    Save_RegisterPointer(&record->sprite, record->sprite, 0x2d);
}
