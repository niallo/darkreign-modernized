#include "team_data.h"
// Provisional ABI for GOG decoded DKREIGN.EXE, RVA 0x2000.
// Callers 0x14927d/0x14929a supply scalar ECX and EDX; no receiver
// dereference occurs, and RET has no stack cleanup: two-argument fastcall.
// Signed assertions establish index ranges, not original typedefs or names.
// Retail address arithmetic establishes a 628-byte stride and two dword stores.
// Remaining record storage is unknown, not an asserted original class layout.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_teamPaletteTeamCondition[], g_teamPaletteTeamFile[];
extern const char g_teamPaletteColourCondition[], g_teamPaletteColourFile[];
extern int g_playerPaletteOrder[];

void __fastcall provisional_Team_c_routine_at_0x2000(int team, int selection)
{
    if (!(team >= 0 && team < 9))
        Game_Assert(254, g_teamPaletteTeamFile, g_teamPaletteTeamCondition);
    if (!(selection < 8 && selection >= 0))
        Game_Assert(255, g_teamPaletteColourFile, g_teamPaletteColourCondition);
    g_teamData[team].palette = selection;
    g_teamData[team].paletteRamp = g_playerPaletteOrder[selection] * 8 + 39;
}
}
