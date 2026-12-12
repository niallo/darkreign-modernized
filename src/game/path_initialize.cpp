// Provisional no-argument Path.c initialization routine, decoded GOG 2.1.0.46.
// Original function/global names and return type are unknown. Pointer layout is opaque.
extern "C" {
extern int g_pathInitialized;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char provisional_pathInitFile[];
extern const char provisional_pathInitMessage[];
void __cdecl Game_Report(unsigned category, const char *format, ...);
extern void *g_freePathNodes;
extern int g_allocatedPathNodeCount, g_freePathNodeCount, g_pathPeakNodes;

void __fastcall provisional_sub_5610(void) {
    if (g_pathInitialized) {
        g_reportFile = provisional_pathInitFile;
        g_reportLine = 121;
        Game_Report(130, provisional_pathInitMessage);
    } else {
        g_pathInitialized = 1;
        g_freePathNodes = 0;
        g_allocatedPathNodeCount = 0;
        g_freePathNodeCount = 0;
        g_pathPeakNodes = 0;
    }
}
}
