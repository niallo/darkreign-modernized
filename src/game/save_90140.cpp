// GOG 2.1.0.46 DKREIGN.EXE RVA [0x90140, 0x90169) (41 bytes).
// Queue provenance: sub_90140. Semantic name inferred from callers (0x4b9a80,
// 0x57c82b) which pass a save-file path buffer right after Save_ReadSettings,
// and paired getter at RVA 0x901a0 which returns g_saveLastPath (RVA 0x318460).
#include <string.h>

extern "C" {
extern char g_saveLastPath[260]; // proposed binding _g_saveLastPath -> RVA 0x318460
}

extern "C" void __fastcall Save_SetLastPath(const char *path) {
    strcpy(g_saveLastPath, path);
}
