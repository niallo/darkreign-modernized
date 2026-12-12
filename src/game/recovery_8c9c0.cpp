// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x8c9c0, 0x8ca10) (80 bytes), queue symbol @provisional_sub_8c9c0@0.
// Source clue: D:\Dev\Projects\DarkReign\Vortex.c (line 75).
// Profile: vc42-squad.

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
extern char g_graphicsPath[];      // RVA 0x34dada (_g_graphicsPath)
extern unsigned char g_vortexBitmap[]; // RVA 0x318a40 (_g_vortexBitmap)
extern void *g_vortexList;         // RVA 0x318a50 (_g_vortexList)
extern char g_vortexPcxName[];     // RVA 0x1ed700 ("vortex.pcx")
extern char retail_source_path_001ed70c[]; // RVA 0x1ed70c ("D:\\Dev\\Projects\\DarkReign\\Vortex.c")
extern char g_vortexPcxErrMsg[];   // RVA 0x1ed730 ("vortex pcx")

int __fastcall Pcx_LoadBitmap(const char *path, const char *filename,
                              void *bitmap, int width, int height); // RVA 0x71c00 (@Pcx_LoadBitmap@20)
void *__fastcall GLL_Create(void); // RVA 0x6a200 (@GLL_Create@0)
}

extern "C" void __fastcall Vortex_Init(void)
{
    if (!Pcx_LoadBitmap(g_graphicsPath, DR_STR(g_vortexPcxName, "vortex.pcx"), g_vortexBitmap, 256, 256)) {
        g_errorFile = DR_STR(retail_source_path_001ed70c, "D:\\Dev\\Projects\\DarkReign\\Vortex.c");
        g_errorLine = 75;
        Game_Error(0, DR_STR(g_vortexPcxErrMsg, "vortex pcx"));
    }
    g_vortexList = GLL_Create();
}
