// LP64 override for src/unit_hide_display.cpp (Unit_HideDisplay).
// Reads shadowDisplay at canonical LP64 offset 784.
#include "sortdisp.h"
#include "unit_full.h"
#include "unit_part.h"

extern "C" {
void __fastcall UnitPart_Hide(UnitPart *part);
void __fastcall SortDisplay_Hide(SortDisplayElement *element);

void __fastcall Unit_HideDisplay(Unit *unit)
{
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        UnitPart_Hide(part);
    }
    SortDisplayElement *shadow =
        *reinterpret_cast<SortDisplayElement **>(reinterpret_cast<unsigned char *>(unit) + 784);
    if (shadow != 0) {
        SortDisplay_Hide(shadow);
    }
}
}
