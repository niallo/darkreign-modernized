#include "team_data.h"

// Provisional name; callers supply two signed indices in ECX and EDX.
// TeamData's original member name/type at +0x18 remains unknown. Retail
// stores one 32-bit value there; the shared type leaves that region opaque.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char proposed_2370_team_condition[], proposed_2370_team_file[];
extern const char proposed_2370_g_condition[], proposed_2370_g_file[];
}

extern "C" void __fastcall provisional_sub_2370(int team, int g) {
    if (team < 0 || team >= 9)
        Game_Assert(414, proposed_2370_team_file, proposed_2370_team_condition);
    if (g < 0 || g >= 9)
        Game_Assert(415, proposed_2370_g_file, proposed_2370_g_condition);
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_teamData[team]) + 0x18) = g;
}
