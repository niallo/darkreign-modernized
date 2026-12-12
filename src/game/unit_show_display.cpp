// LP64 override for src/unit_show_display.cpp (Unit_ShowDisplay).
// Reads shadowDisplay at canonical LP64 offset 784.
#include "sortdisp.h"
#include "unit_full.h"
#include "unit_part.h"

extern "C" {
void __fastcall UnitPart_Show(UnitPart *part);
void __fastcall SortDisplay_Show(SortDisplayElement *element);

void __fastcall Unit_ShowDisplay(Unit *unit)
{
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        UnitPart_Show(part);
    }
    SortDisplayElement *shadow =
        *reinterpret_cast<SortDisplayElement **>(reinterpret_cast<unsigned char *>(unit) + 784);
    if (shadow != 0) {
        SortDisplay_Show(shadow);
    }
}
}
