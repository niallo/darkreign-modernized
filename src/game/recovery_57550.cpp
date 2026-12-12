// Retail RVA 0x57550 (32 B), provisional symbol @provisional_sub_57550@0.
// Resets offensive/defensive damage class counts and clears the offense index table to -1.

#include <string.h>

extern "C" {

extern int g_defensiveClasses;
extern int g_offensiveClasses;
extern int g_damageOffenseIndex[260];

void __fastcall Damage_ResetClassTables(void)
{
    g_defensiveClasses = 0;
    g_offensiveClasses = 0;
    memset(g_damageOffenseIndex, 0xff, sizeof(g_damageOffenseIndex));
}

}
