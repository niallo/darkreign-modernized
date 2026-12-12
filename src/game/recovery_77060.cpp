// LP64 override for src/recovery_77060.cpp (Ovl_GetTypeEffectOrigin, RVA 0x77060).
// On LP64, OverlayEffect::name is an 8-byte char* (not 4-byte unknown00[4]),
// so width and height sit at +8 and +10. Reading +4/+6 read the upper 32 bits
// of the heap pointer (ASLR), randomly shifting map overlays and causing MP desyncs.

#include "game_error.h"
#include "retail_strings.h"

struct OverlayEffectInfo {
    char *name;
    short width;
    short height;
};

extern "C" {
extern char retail_source_path_001e85fc[];  // RVA 0x1e85fc: "D:\\Dev\\Projects\\DarkReign\\Ovl.c"
extern char g_ovlNoEffectsFormat[];         // RVA 0x1e861c: "No effects for %s"

OverlayEffectInfo *__fastcall provisional_overlay_lookup_at_16510(const char *name); // RVA 0x16510

void __fastcall Ovl_GetTypeEffectOrigin(const char *name, int centerX, int centerY, int *outX, int *outY)
{
    OverlayEffectInfo *effect = provisional_overlay_lookup_at_16510(name);
    if (effect == 0) {
        g_errorFile = DR_STR(retail_source_path_001e85fc, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 1061;
        Game_Error(4, DR_STR(g_ovlNoEffectsFormat, "No effects for %s"), name);
    }

    *outX = centerX - (short)(effect->width / 2);
    *outY = centerY - (short)(effect->height / 2);
}
}
