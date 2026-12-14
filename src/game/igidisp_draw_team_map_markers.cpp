#include "battle_camera.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x2c060,0x2c585).
// Descriptive names, not recovered original spelling. Local declarations are
// proposed shared-header promotions; no offset-punned accesses are used.
#include "graph_blit.h"
#include "team_data_full.h"
struct MinimapBounds { unsigned short x, y, width, height; };
struct Waypoint;
struct WaypointList { Waypoint *first, *last; };
struct BitmapInput { const char *name; unsigned short width, height; unsigned flags; };
extern "C" {
extern int g_viewTeam, g_mapWidth, g_mapHeight;
extern int g_mapViewTileX, g_mapViewTileY;
extern int minimapOffsetX, minimapOffsetY;
extern MinimapBounds minimapBounds;
GraphClipRect minimapClip = {};
extern GraphBitmap g_overviewBitmap, g_igiStaticBitmaps[8];
extern GraphBitmap g_igiInterfaceBitmaps[29];
extern BitmapInput provisional_bitmapInputs[29];
extern unsigned char g_paletteRemaps[25 * 256];
extern int g_igiOrderMode;
extern WaypointList g_igiPendingTrail;
extern WaypointList *g_igiSelectedTrail;
void __fastcall Blip_UpdateMinimapMarkers();
void __fastcall Blip_DrawMinimapMarkers(GraphBitmap *, const GraphClipRect *, int, int, int, int);
unsigned __fastcall Random_NextClockSeeded(unsigned);
void __fastcall Graph_BlitOpaqueRemapped(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, const GraphBitmap *, int, int, int, int, const unsigned char *);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall Graph_DrawPixel(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int);
void __fastcall provisional_rectangle(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall Igidisp_DrawMinimapWaypoints(WaypointList *, unsigned char);
Waypoint *__fastcall provisional_sub_56630(WaypointList *, int *, int *, int *, int *);
}
extern "C" void __fastcall IgiDisp_DrawTeamMapMarkers() {
    Blip_UpdateMinimapMarkers();
    TeamData *team = &g_teamData[g_viewTeam];
    if (team->minimapRestricted && !team->minimapRestrictionBypass) {
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, minimapBounds.x, minimapBounds.y,
            &g_igiStaticBitmaps[Random_NextClockSeeded(8)], 0, 0, minimapBounds.width, minimapBounds.height);
        return;
    }
    if (minimapOffsetX < 0) minimapOffsetX = 0;
    else if (minimapOffsetX > g_mapWidth - minimapBounds.width)
        minimapOffsetX = g_mapWidth - minimapBounds.width;
    if (minimapOffsetY < 0) minimapOffsetY = 0;
    else if (minimapOffsetY > g_mapHeight - minimapBounds.height)
        minimapOffsetY = g_mapHeight - minimapBounds.height;
    if (team->minimapAvailable > 0 && team->powerSupply >= team->powerDemand)
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, minimapBounds.x, minimapBounds.y,
            &g_overviewBitmap, minimapOffsetX, minimapOffsetY, minimapBounds.width, minimapBounds.height);
    else
        Graph_BlitOpaqueRemapped(Graph_GetDrawBitmap(), 0, 0, minimapBounds.x, minimapBounds.y,
            &g_overviewBitmap, minimapOffsetX, minimapOffsetY, minimapBounds.width, minimapBounds.height, g_paletteRemaps + 10 * 256);
    if (minimapBounds.width < 130 || minimapBounds.height < 127) {
        unsigned short left = minimapBounds.x - 1;
        unsigned short top = minimapBounds.y - 1;
        unsigned short right = minimapBounds.x + minimapBounds.width;
        unsigned short bottom = minimapBounds.y + minimapBounds.height;
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, top, right, top, 7);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, top, left, bottom, 7);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, right, top, right, bottom, 12);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, bottom, right, bottom, 12);
        Graph_DrawPixel(Graph_GetDrawBitmap(), 0, 0, left, bottom, 9);
        Graph_DrawPixel(Graph_GetDrawBitmap(), 0, 0, right, top, 9);
        Graph_DrawPixel(Graph_GetDrawBitmap(), 0, 0, right, bottom, 14);
    }
    int sourceX = minimapOffsetX > 0 ? provisional_bitmapInputs[11].width >> 1 : 0;
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 448, 403, &g_igiInterfaceBitmaps[11],
        sourceX, 0, provisional_bitmapInputs[11].width >> 1, provisional_bitmapInputs[11].height);
    sourceX = g_mapWidth - minimapBounds.width > minimapOffsetX ? provisional_bitmapInputs[12].width >> 1 : 0;
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 583, 403, &g_igiInterfaceBitmaps[12],
        sourceX, 0, provisional_bitmapInputs[12].width >> 1, provisional_bitmapInputs[12].height);
    int sourceY = minimapOffsetY > 0 ? provisional_bitmapInputs[13].height >> 1 : 0;
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 510, 343, &g_igiInterfaceBitmaps[13],
        0, sourceY, provisional_bitmapInputs[13].width, provisional_bitmapInputs[13].height >> 1);
    sourceY = g_mapHeight - minimapBounds.height > minimapOffsetY ? provisional_bitmapInputs[14].height >> 1 : 0;
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 510, 475, &g_igiInterfaceBitmaps[14],
        0, sourceY, provisional_bitmapInputs[14].width, provisional_bitmapInputs[14].height >> 1);
    team = &g_teamData[g_viewTeam];
    if (team->minimapAvailable > 0 && team->powerSupply >= team->powerDemand)
        Blip_DrawMinimapMarkers(Graph_GetDrawBitmap(), &minimapClip,
            minimapBounds.x, minimapBounds.y, minimapOffsetX, minimapOffsetY);
    if (g_igiOrderMode == 3) {
        if (g_igiSelectedTrail) Igidisp_DrawMinimapWaypoints(g_igiSelectedTrail, 1);
        if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0))
            Igidisp_DrawMinimapWaypoints(&g_igiPendingTrail, 2);
    }
    provisional_rectangle(Graph_GetDrawBitmap(), &minimapClip, 0,
        minimapBounds.x - minimapOffsetX + g_mapViewTileX,
        minimapBounds.y - minimapOffsetY + g_mapViewTileY, BattleTilesX(), BattleTiles(), 15);
}
