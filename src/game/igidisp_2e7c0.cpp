// Target: GOG 2.1.0.46 DKREIGN.EXE [0x2e7c0, 0x2ea15) (597 bytes), Igidisp.c.
// Provisional queue symbol: sub_2e7c0
// Semantic symbol: IgiDisp_DrawBuildingPlacementPreview
// Compiler profile: vc42-squad

#include "building_full.h"
#include "graph_draw.h"
#include "sprite.h"
#include "team_data.h"

#ifdef DR_PORT_LP64
static_assert(sizeof(BuildingType) == 816, "BuildingType LP64 stride");
#endif

struct Unit;

extern "C" {
extern BuildingType *g_gridBuildingTypes;                // RVA 0x31793c
extern Unit *g_igiSelectedUnit;                      // RVA 0x343d80
extern int g_viewTeam;                                   // RVA 0x34d664
extern int g_mapViewTileX;                               // RVA 0x1d3df8
extern int g_mapViewTileY;                               // RVA 0x1d3dfc
extern int g_mapViewRemainderX;                          // RVA 0x1d3e00
extern int g_mapViewRemainderY;                          // RVA 0x1d3e04
extern const GraphClipRect *g_graphWorldClip;            // RVA 0x1f4440
extern unsigned char g_paletteRemaps[][256];             // SLIB_DAT RVA 0x36a000
extern unsigned char *g_paletteShadeTable;               // RVA 0x1c2e7c

// Semantic bindings pending review in config/bindings.json:
// - _g_igiSelectedBuildingIndex -> RVA 0x347148 (aliases _igi_347148)
// - _g_igiMouseTileX            -> RVA 0x346f68 (aliases _igi_346f68)
// - _g_igiMouseTileY            -> RVA 0x346f6a (aliases _igi_346f6a)
// - _g_igiPlacementMask         -> RVA 0x217db0 (unbound .data buffer)
extern unsigned short g_igiSelectedBuildingIndex;
extern unsigned short g_igiMouseTileX;
extern unsigned short g_igiMouseTileY;
extern unsigned char g_igiPlacementMask[];

int __fastcall Build_CanPlaceBuilding(Unit *unit, BuildingType *building,
                                      int tileX, int tileY,
                                      unsigned char *outMask);
int __fastcall Sprite_GetFormat(const Sprite *sprite);
int __fastcall Sprite_GetWidth(const Sprite *sprite);
int __fastcall Sprite_GetHeight(const Sprite *sprite);
const unsigned char *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame,
                                                    int rotation);
void __fastcall Graph_DrawPackedSprite(GraphBitmap *bitmap,
                                       const GraphClipRect *clip,
                                       GraphDirtyGrid *dirty, int x, int y,
                                       const unsigned char *frameData,
                                       int width, int height,
                                       const unsigned char *remap,
                                       int format, int flags);
void __fastcall Graph_RemapBitmapRect(GraphBitmap *bitmap,
                                      const GraphClipRect *clip,
                                      GraphDirtyGrid *dirty, int x, int y,
                                      int width, int height,
                                      const unsigned char *remap);
}

extern "C" void __fastcall IgiDisp_DrawBuildingPlacementPreview() {
    BuildingType *building = &g_gridBuildingTypes[g_igiSelectedBuildingIndex];

    int tileX = g_igiMouseTileX - building->width / 2;
    int drawX = (tileX - g_mapViewTileX) * 24 - g_mapViewRemainderX + 12;

    int tileY = g_igiMouseTileY - building->height / 2;
    int drawY = (tileY - g_mapViewTileY) * 24 - g_mapViewRemainderY + 44;

    Build_CanPlaceBuilding(g_igiSelectedUnit, building, tileX + 1, tileY + 1,
                           g_igiPlacementMask);

    Sprite *baseSprite = (Sprite *)building->primaryOverlayImage;
    Graph_DrawPackedSprite(
        Graph_GetDrawBitmap(), g_graphWorldClip, 0,
        drawX, drawY,
        Sprite_GetFrameData(baseSprite, 1, 0),
        Sprite_GetWidth(baseSprite),
        Sprite_GetHeight(baseSprite),
        g_paletteRemaps[g_teamData[g_viewTeam].palette],
        Sprite_GetFormat(baseSprite),
        0);

    Sprite *overlaySprite = (Sprite *)building->secondaryOverlayImage;
    Graph_DrawPackedSprite(
        Graph_GetDrawBitmap(), g_graphWorldClip, 0,
        drawX, drawY,
        Sprite_GetFrameData(overlaySprite, 1, 0),
        Sprite_GetWidth(overlaySprite),
        Sprite_GetHeight(overlaySprite),
        g_paletteRemaps[g_teamData[g_viewTeam].palette],
        Sprite_GetFormat(overlaySprite),
        0);

    for (int row = 0; row < building->height; ++row) {
        for (int col = 0; col < building->width; ++col) {
            unsigned char cell = g_igiPlacementMask[row * building->width + col];
            if (cell != 0) {
                const unsigned char *remap;
                if (cell == 1) {
                    remap = g_paletteShadeTable + 0x1800;
                } else {
                    remap = g_paletteRemaps[10];
                }
                Graph_RemapBitmapRect(
                    Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                    drawX + col * 24, drawY + row * 24,
                    24, 24, remap);
            }
        }
    }
}
