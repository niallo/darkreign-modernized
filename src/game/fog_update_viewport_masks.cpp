// Fog.c viewport fog renderer at RVA 0x194f0 ([0x194f0, 0x195f7), 263 bytes).
// Queue symbol: provisional_sub_194f0.
// Retail ABI verified from caller at RVA 0x3003f (passes g_viewTeam in ECX)
// and pass-through call to @Fog_BuildViewportMasks@4 (RVA 0x19600):
// void __fastcall Fog_DrawViewport(int team).
//
// Builds viewport masks and stitches each row of RLE-encoded 24x24 tiles
// into the shared strip (20 tiles at retail scale). As before, it uses the
// scratch strip buffer g_fogRowBuffer (RVA 0x33f8a0), terminates each scanline
// with the 0xc0 end-of-line marker, and draws each 24-pixel-tall strip through
// Graph_DrawFogBuffer.

#include "battle_camera.h"
#include "terrain_cache.h"
#include "graph_draw.h"

static const int FOG_VIEWPORT_TILES_X = TerrainCache::Side;
static const int FOG_VIEWPORT_TILES_Y = TerrainCache::Side;
static const int FOG_TILE_PIXELS = 24;
static const int FOG_ROW_BUFFER_STRIDE = FOG_VIEWPORT_TILES_X * FOG_TILE_PIXELS + 1;
static const int FOG_HUD_TOP_OFFSET = 32;
static const unsigned char FOG_RLE_EOL_MARKER = 0xc0;

extern "C" {
extern unsigned char g_fogLowEnabled;                                         // RVA 0x1c9ea4
extern unsigned char g_fogHighEnabled;                                        // RVA 0x1c9ea8
extern unsigned char g_bypassTileVisibility;                                  // RVA 0x1c9eac
extern int g_mapViewRemainderX;                                               // RVA 0x1d3e00
extern int g_mapViewRemainderY;                                               // RVA 0x1d3e04
extern GraphDirtyGrid *g_graphActiveDirtyGrid;                                // RVA 0x1f4428
extern const GraphClipRect *g_graphWorldClip;                                 // RVA 0x1f4440
extern unsigned char g_fogTileMask[FOG_VIEWPORT_TILES_Y][FOG_VIEWPORT_TILES_X]; // RVA 0x33f710
unsigned char g_fogRowBuffer[FOG_TILE_PIXELS][FOG_ROW_BUFFER_STRIDE] = {};  // RVA 0x33f8a0
extern unsigned char *fogtiles[][81];                                         // RVA 0x3427d0

int __fastcall SearchViewport_GetRows();
int __fastcall SearchViewport_GetColumns();
void __fastcall Fog_BuildViewportMasks(int team);                             // RVA 0x19600
void __fastcall Graph_DrawFogBuffer(GraphBitmap *bitmap, const GraphClipRect *clip,
                                    GraphDirtyGrid *grid, int x, int y,
                                    int xSize, int ySize,
                                    const unsigned char *fogBuffer);          // RVA 0x9ffa0

void __fastcall Fog_DrawViewport(int team) {
    if (!g_fogHighEnabled && !g_fogLowEnabled) {
        return;
    }
    if (g_bypassTileVisibility) {
        return;
    }

    Fog_BuildViewportMasks(team);

    const int rows = SearchViewport_GetRows();
    const int columns = SearchViewport_GetColumns();
    const int extent = TerrainCache::viewTiles(BattleSpan());
    unsigned char *rowPtrs[FOG_TILE_PIXELS];
    int tileRow;
    int tileCol;
    int line;
    for (tileRow = 0; tileRow < extent; tileRow++) {
        for (line = 0; line < FOG_TILE_PIXELS; line++) {
            rowPtrs[line] = g_fogRowBuffer[line];
        }

        for (tileCol = 0; tileCol < TerrainCache::viewTiles(BattleSpanX()); tileCol++) {
            // Off-map padding must be opaque. The strip decoder consumes the
            // clipped width, so a short row may otherwise read past EOL.
            const int mask = tileRow < rows && tileCol < columns ? g_fogTileMask[tileRow][tileCol] : 80;
            const unsigned char *src = fogtiles[0][mask];
            for (line = 0; line < FOG_TILE_PIXELS; line++) {
                unsigned char *dst = rowPtrs[line];
                for (;;) {
                    unsigned char code = *src++;
                    if ((code & FOG_RLE_EOL_MARKER) == FOG_RLE_EOL_MARKER) {
                        break;
                    }
                    *dst++ = code;
                }
                rowPtrs[line] = dst;
            }
        }

        for (line = 0; line < FOG_TILE_PIXELS; line++) {
            *rowPtrs[line] = FOG_RLE_EOL_MARKER;
        }

        Graph_DrawFogBuffer(
            Graph_GetDrawBitmap(),
            g_graphWorldClip,
            g_graphActiveDirtyGrid,
            -g_mapViewRemainderX,
            tileRow * FOG_TILE_PIXELS - g_mapViewRemainderY + FOG_HUD_TOP_OFFSET,
            FOG_ROW_BUFFER_STRIDE,
            FOG_TILE_PIXELS,
            g_fogRowBuffer[0]);
    }
}
}
