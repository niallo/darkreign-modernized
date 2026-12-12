struct WorldMark {
    unsigned x, y;
    unsigned short kind;
    short offset;
};

struct WorldMarkSet;

struct MapElement {
    unsigned short words[7];
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_viewTeam;
char g_swaveVisibilityFile[] = "D:\\Dev\\Projects\\DarkReign\\Swave.c";
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall MapTile_IsVisible(int x, int y, int team);
}

static inline int clampCoord(int value, int limit) {
    if (value <= 0)
        value = 0;
    if (value >= limit)
        value = limit;
    return value;
}

extern "C" int __fastcall WorldMark_IsVisible(WorldMarkSet *, WorldMark *mark, int checkVisibility) {
    int visible = 0;
    int px = (int)(mark->x >> 8);
    int py = (int)(mark->y >> 8);
    int tx = clampCoord(px / 24, g_mapWidth - 1);
    int ty = clampCoord(py / 24, g_mapHeight - 1);
    MapElement *elem = Line_MapElementAt(tx, ty, g_swaveVisibilityFile, 218);
    if (elem->words[2] & 0xf)
        visible = 1;
    if (checkVisibility) {
        int vx = clampCoord((px + 12) / 24, g_mapWidth - 1);
        int vy = clampCoord((py + 12) / 24, g_mapHeight - 1);
        if (!MapTile_IsVisible(vx, vy, g_viewTeam))
            visible = 0;
    }
    return visible;
}
