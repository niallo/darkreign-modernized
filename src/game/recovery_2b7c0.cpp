// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE [0x2b7c0, 0x2b85b) (155 B)
// Queue symbol: provisional_sub_2b7c0
// Draws a crosshair marker and team display name at a map tile coordinate.

extern "C" {
void *__fastcall Graph_GetDrawBitmap(void);
void __fastcall Graph_DrawLine(void *bitmap, void *clip, void *dirtyGrid,
                               int x1, int y1, int x2, int y2, int color);
const char *__fastcall provisional_sub_23d0(int team);
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int flags,
                              int fontIndex, void *paletteRemaps, void *clip,
                              int reserved);

extern int g_mapViewX;
extern int g_mapViewY;
extern void *g_graphWorldClip;
extern unsigned char g_paletteRemaps[];
}

extern "C" void __fastcall IgiDisp_DrawTeamStartMarker(int team, int tileX,
                                                       int tileY) {
    int screenX = tileX * 24 - g_mapViewX;
    int screenY = tileY * 24 - g_mapViewY + 32;

    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   screenX - 15, screenY, screenX + 15, screenY, 0x16);
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                   screenX, screenY - 15, screenX, screenY + 15, 0x16);
    provisional_sub_5a900(screenX - 15, screenY - 15, provisional_sub_23d0(team), 0, 1,
                  g_paletteRemaps, g_graphWorldClip, 0);
}
