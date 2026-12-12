// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8fd70, 0x8fda6) (54 bytes).
// Queue symbol provenance: provisional_sub_8fd70.
// Copies the log file path into g_saveLogPath (RVA 0x318564) and sets bit 0
// of g_saveFlags (RVA 0x318a3c) to enable save-block logging in Save_WriteBlocks.

#include <string.h>

extern "C" {
extern char g_saveLogPath[0x104]; // RVA 0x318564
extern unsigned g_saveFlags;      // RVA 0x318a3c
}

extern "C" void __fastcall Save_EnableLog(const char *path) {
    strcpy(g_saveLogPath, path);
    g_saveFlags |= 1u;
}
