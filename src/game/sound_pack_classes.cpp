#include "game_error.h"
#include "packman.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

unsigned char g_soundInitialized = 0;
const PackClass *g_soundOriginalPackClass;
const PackClass *g_soundExpansionPackClass;

void __fastcall Sound_SetPackClasses(const PackClass *original, const PackClass *expansion)
{
    if (!g_soundInitialized) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_errorLine = 1824;
        Game_Error(4, "Pack class set before init");
    }
    if (!original)
        Game_Assert(1827, "D:\\Dev\\Projects\\DarkReign\\Sound.c", "pclass_origional");
    if (!expansion)
        Game_Assert(1828, "D:\\Dev\\Projects\\DarkReign\\Sound.c", "pclass_expansion");
    g_soundOriginalPackClass = original;
    g_soundExpansionPackClass = expansion;
}
}
