// GOG 2.1.0.46 DKREIGN.EXE RVA 0x67a20. Original name provisional.
#include "unit_part.h"
#include "sortdisp.h"
#include "team_data.h"
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char g_partPaletteCondition[], g_partPaletteFile[];
extern const char g_partPaletteDisplayCondition[], g_partPaletteDisplayFile[];
}
extern "C" void __fastcall provisional_sub_67a20(UnitPart *part, int team) {
    unsigned palette = g_teamData[team].palette;
    if (!part) Game_Assert(361, g_partPaletteFile, g_partPaletteCondition);
    if (!part->display)
        Game_Assert(362, g_partPaletteDisplayFile, g_partPaletteDisplayCondition);
    SortDisplay_SetPalette(part->display, palette);
}
