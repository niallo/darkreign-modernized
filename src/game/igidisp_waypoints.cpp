#include "battle_camera.h"
#include <stdio.h>
#include "graph_draw.h"
#include "game_report.h"

struct Waypoint {
    int type, tileX, tileY;
    int unknown;
    Waypoint *next;
};

struct WaypointList {
    Waypoint *first;
};

extern "C" {
extern GraphClipRect *g_graphWorldClip;
extern int g_mapViewX, g_mapViewY;
extern unsigned char g_paletteRemaps[];
extern const char retail_source_path_001d0fdc[], retail_source_path_001d1000[];
extern const char waypointListCondition[], waypointTypeError[], waypointNumberFormat[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                               int, int, int, int, int);
void __fastcall provisional_rectangle(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                                      int, int, int, int, int);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                                     int, int, int, int, int);
void __fastcall provisional_sub_5a900(int, int, const unsigned char *, int, int,
                                      const unsigned char *, const GraphClipRect *, GraphBitmap *);
}

extern "C" void __fastcall Igidisp_DrawWaypoints(WaypointList *tp, unsigned char mode) {
    int previousX = 0, previousY = 0, havePrevious = 0;
    int color = 0, number = 1;
    char label[12];
    if (!tp)
        Game_Assert(2271, retail_source_path_001d0fdc, waypointListCondition);
    for (Waypoint *point = tp->first; point; point = point->next, ++number) {
        switch (point->type) {
        case 0: color = 138; break;
        case 1: color = 22; break;
        default:
            g_reportFile = retail_source_path_001d1000;
            g_reportLine = 2282;
            Game_Report(1, waypointTypeError);
        }
        int x = BattleScreenX(point->tileX * 24 - g_mapViewX);
        int y = BattleScreenY(point->tileY * 24 - g_mapViewY + 32);
        if (havePrevious)
            Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x, y,
                           previousX, previousY, mode == 1 ? 22 : 24);
        if (point->type == 0) {
            previousX = x;
            previousY = y;
            havePrevious = 1;
        }
        provisional_rectangle(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x-6, y-6, 12, 12, 0);
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x-5, y-5, 10, 10, color);
        sprintf(label, waypointNumberFormat, number);
        provisional_sub_5a900(x+9, y-5, (const unsigned char *)label, 0, 1,
                              g_paletteRemaps, g_graphWorldClip, 0);
    }
}

// Compile with the adjacent waypoint-list routine and its shared declarations.

extern "C" {
extern const char waypointCondition[], singleWaypointTypeError[];
extern const char retail_source_path_001d0f78[], retail_source_path_001d0f9c[];
}

extern "C" void __fastcall Igidisp_DrawWaypoint(Waypoint *wp, unsigned char mode) {
    int color;
    if (!wp)
        Game_Assert(2220, retail_source_path_001d0f78, waypointCondition);

    switch (wp->type) {
    case 0: color = 138; break;
    case 1: color = 22; break;
    default:
        g_reportFile = retail_source_path_001d0f9c;
        g_reportLine = 2227;
        Game_Report(1, singleWaypointTypeError);
    }

    int x = BattleScreenX(wp->tileX * 24 - g_mapViewX);
    int y = BattleScreenY(wp->tileY * 24 - g_mapViewY + 32);
    provisional_rectangle(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x-6, y-6, 12, 12, 0);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x-5, y-5, 10, 10, color);
    if (mode)
        provisional_rectangle(Graph_GetDrawBitmap(), g_graphWorldClip, 0, x-10, y-10,
                              20, 20, mode == 2 ? 15 : color);
}
