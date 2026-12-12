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

struct MinimapBounds {
    unsigned short x, y, width, height;
};

extern "C" {
extern MinimapBounds minimapBounds;
extern GraphClipRect minimapClip;
extern int minimapOffsetX, minimapOffsetY;
extern const char retail_source_path_001d1048[], retail_source_path_001d106c[];
extern const char minimapWaypointCondition[], minimapWaypointTypeError[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                               int, int, int, int, int);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                                     int, int, int, int, int);
}

extern "C" void __fastcall Igidisp_DrawMinimapWaypoints(WaypointList *tp, unsigned char mode) {
    int previousX = 0, previousY = 0, havePrevious = 0;
    int color = 0;
    if (!tp)
        Game_Assert(2341, retail_source_path_001d1048, minimapWaypointCondition);
    for (Waypoint *point = tp->first; point; point = point->next) {
        switch (point->type) {
        case 0: color = 138; break;
        case 1: color = 22; break;
        default:
            g_reportFile = retail_source_path_001d106c;
            g_reportLine = 2352;
            Game_Report(1, minimapWaypointTypeError);
        }
        int x = point->tileX + minimapBounds.x - minimapOffsetX;
        int y = point->tileY + minimapBounds.y - minimapOffsetY;
        if (havePrevious)
            Graph_DrawLine(Graph_GetDrawBitmap(), &minimapClip, 0, x, y,
                           previousX, previousY, mode == 1 ? 22 : 24);
        if (point->type == 0) {
            previousX = x;
            previousY = y;
            havePrevious = 1;
        }
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), &minimapClip, 0, x - 1, y - 1, 3, 3, color);
    }
}
