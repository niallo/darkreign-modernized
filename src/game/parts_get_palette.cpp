// GOG 2.1.0.46 DKREIGN.EXE RVA [0x67770,0x677b0).
// Provisional record view: only the pointer at +0x64 is evidenced here.
#include "unit_part.h"
extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" unsigned long __fastcall SortDisplay_GetPalette(SortDisplayElement *display);
extern "C" const char healthPalettePart[];
extern "C" const char healthPaletteFile[];
extern "C" const char healthPaletteDisplay[];
extern "C" const char healthPaletteDisplayFile[];
extern "C" unsigned long __fastcall provisional_Parts_c_routine_at_0x67770(UnitPart *p)
{
    if (!p)
        Game_Assert(286, healthPaletteFile, healthPalettePart);
    if (!p->display)
        Game_Assert(287, healthPaletteDisplayFile, healthPaletteDisplay);
    return SortDisplay_GetPalette(p->display);
}
