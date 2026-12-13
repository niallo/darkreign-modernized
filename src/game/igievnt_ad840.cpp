// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xad840, 0xadaa1) (609 bytes).
// Source unit: Igievnt.c (provisional queue symbol sub_ad840).
// Captures either a full-map tiled screenshot ("Da-Wktafd-BeegShot") when
// fullMap != 0 or a single-frame screen capture when fullMap == 0, saving to
// "tact%04d.pcx" and playing MSG_SCRNSHOT.
// Original function, local, and unbound global/helper names remain provisional.

#include <stdio.h>
#include "battle_camera.h"

#include "graph.h"
#include "graph_blit.h"
#include "retail_strings.h"

extern "C" {
// Bound globals (config/bindings.json)
extern int g_mapWidth;          // RVA 0x1e5a7c (_g_mapWidth)
extern int g_mapHeight;         // RVA 0x1e5a80 (_g_mapHeight)
extern int g_mapViewX, g_mapViewY;
extern char g_scenarioBaseName[]; // RVA 0x34e718 (_g_scenarioBaseName)

// Unbound globals and string literals (proposed for config/bindings.json)
extern int g_igiScreenshotCounter; // RVA 0x1f84c0 (initial value 0 in .data)
extern void *g_msgScreenshot;        // RVA 0x31832c (MSG_SCRNSHOT ID, set at RVA 0x90318)
extern const char g_igiBigShotBannerFormat[];     // RVA 0x1f8cfc (" Da-Wktafd-BeegShot of map [%s] ")
extern const char g_igiBigShotFilenameFormat[];   // RVA 0x1f8d20 ("tact%04d.pcx")
extern const char g_igiScreenshotFilenameFormat[]; // RVA 0x1f8d30 ("tact%04d.pcx")

// Claimed/bound callees
void __fastcall IgiDisp_DrawFramedText(int x, int y, const char *text); // RVA 0x29060 (@IgiDisp_DrawFramedText@12)
void __fastcall MapView_JumpToPosition(int x, int y);                   // RVA 0x3de40 (@MapView_JumpToPosition@8)
void __fastcall Gamemsg_Play(void *messageId);                            // RVA 0x63940 (@Gamemsg_Play@4)
void __fastcall Mouse_ShowCursor(void);                                 // RVA 0x86d70 (@Mouse_ShowCursor@0)
void __fastcall Mouse_HideCursor(void);                                 // RVA 0x86d90 (@Mouse_HideCursor@0)
GraphBitmap *__fastcall Graph_GetDrawBitmap(void);                      // RVA 0x9cba0 (@Graph_GetDrawBitmap@0)
void __fastcall Graph_GetPalette(GraphRgb *destination, int first, int count); // RVA 0x9cf30 (@Graph_GetPalette@12)
unsigned __fastcall Graph_SavePcx(const char *path, const GraphBitmap *bitmap, const GraphRgb *palette); // RVA 0xa0b30 (@Graph_SavePcx@12)

// Semantic aliases for legacy-bound callees (proposed for config/bindings.json)
void __fastcall Tactics_PumpInputMessages(void); // RVA 0x109d0 (semantic alias for @provisional_sub_109d0@0)
void __fastcall IgiDisp_UpdateDisplay(void);     // RVA 0x317f0 (semantic alias for @f_317f0@0)
}

extern "C" void __fastcall IgiEvnt_CaptureScreenshot(int fullMap)
{
    GraphRgb palette[256];
    char filename[260];
    char banner[256];
    GraphBitmap fullBitmap;

    Graph_GetPalette(palette, 0, 256);
    g_igiScreenshotCounter++;

    if (fullMap) {
        int lastTileY = -1;
        int lastTileX = -1;
        int fullWidth = g_mapWidth * 24;
        int fullHeight = g_mapHeight * 24;

        Mouse_HideCursor();
        if (Graph_InitBitmap(&fullBitmap, fullWidth, fullHeight, 0)) {
            // The PCX stitcher takes 448x448 native-pixel crops. Keep the
            // user's gameplay framing separate from this temporary camera.
            const int savedX = g_mapViewX;
            const int savedY = g_mapViewY;
            BattleSuspend(true);
            int tilesX = fullWidth / 448;
            int tilesY = fullHeight / 448;
            int remX = fullWidth % 448;
            if (remX) {
                lastTileX = tilesX++;
            }
            int remY = fullHeight % 448;
            if (remY) {
                lastTileY = tilesY++;
            }

            for (int tileX = 0; tileX < tilesX; tileX++) {
                for (int tileY = 0; tileY < tilesY; tileY++) {
                    MapView_JumpToPosition(tileX * 448, tileY * 448);
                    for (int frame = 0; frame < 5; frame++) {
                        IgiDisp_UpdateDisplay();
                    }
                    Tactics_PumpInputMessages();

                    if (tileX == 0 && tileY == 0) {
                        sprintf(banner, DR_STR(g_igiBigShotBannerFormat, " Da-Wktafd-BeegShot of map [%s] "), g_scenarioBaseName);
                        IgiDisp_DrawFramedText(20, 42, banner);
                    }

                    int srcX;
                    int copyWidth;
                    if (tileX == lastTileX) {
                        srcX = 448 - remX;
                        copyWidth = remX;
                    } else {
                        srcX = 0;
                        copyWidth = 448;
                    }

                    int srcY;
                    int copyHeight;
                    if (tileY == lastTileY) {
                        srcY = 480 - remY;
                        copyHeight = remY;
                    } else {
                        srcY = 32;
                        copyHeight = 448;
                    }

                    Graph_BlitBitmap(
                        &fullBitmap,
                        0,
                        0,
                        tileX * 448,
                        tileY * 448,
                        Graph_GetDrawBitmap(),
                        srcX,
                        srcY,
                        copyWidth,
                        copyHeight);
                }
            }

            BattleSuspend(false);
            MapView_JumpToPosition(savedX, savedY);
            sprintf(filename, DR_STR(g_igiBigShotFilenameFormat, "tact%04d.pcx"), g_igiScreenshotCounter);
            Graph_SavePcx(filename, &fullBitmap, palette);
            Graph_FreeBitmap(&fullBitmap);
            Gamemsg_Play(g_msgScreenshot);
        }
        Mouse_ShowCursor();
    } else {
        sprintf(filename, DR_STR(g_igiScreenshotFilenameFormat, "tact%04d.pcx"), g_igiScreenshotCounter);
        Graph_GetPalette(palette, 0, 256);
        Graph_SavePcx(filename, Graph_GetDrawBitmap(), palette);
        Gamemsg_Play(g_msgScreenshot);
    }
}
