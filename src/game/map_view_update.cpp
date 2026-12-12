extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_mapViewMode;
extern unsigned char g_mapViewTileFlags[20 * 20];
extern int g_viewTeam;
extern int g_mapViewColumns, g_mapViewRows;
extern int g_mapViewLeft, g_mapViewRight, g_mapViewTop, g_mapViewBottom;
extern int g_mapViewCosts[];
extern int g_mapIdLookup[400];
extern const char retail_source_path_001d444c[];
struct MapElement {
    unsigned short words[7];
};
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall MapTile_IsVisible(int x, int y, int team);
unsigned __fastcall provisional_sub_3cbf0(int x, int y);
int __fastcall MapView_RenderTile(int x, int y, int column, int row, int mode);
}

static inline void updateVisibleTile(int x, int y, int left, int top, int column, int row, unsigned char &flag) {
    MapElement *tile = Line_MapElementAt(x, y, retail_source_path_001d444c, 969);
    if (tile->words[2] != tile->words[3] && MapTile_IsVisible(x, y, g_viewTeam)) {
        tile->words[3] = tile->words[2];
        int prevRow = y > top ? (row > 0 ? row - 1 : 19) : row;
        int prevColumn = x > left ? (column > 0 ? column - 1 : 19) : column;
        g_mapViewTileFlags[prevRow * 20 + prevColumn] = 0x80;
        g_mapViewTileFlags[prevRow * 20 + column] = 0x80;
        g_mapViewTileFlags[row * 20 + prevColumn] = 0x80;
        flag = 0x80;
        g_mapViewMode = 0;
    }
}

extern "C" void __fastcall provisional_sub_3e400(int left, int top, int mode) {
    const int budget = g_mapViewCosts[0] * 80;
    int cost = 0;
    left = left > 0 ? left : 0;
    top = top > 0 ? top : 0;
    left = g_mapWidth - 19 < left ? g_mapWidth - 19 : left;
    top = g_mapHeight - 19 < top ? g_mapHeight - 19 : top;
    const int columns = g_mapWidth - left == 19 ? 19 : 20;
    const int rows = g_mapHeight - top == 19 ? 19 : 20;
    const int right = left + columns;
    int y = top;
    const int bottom = y + rows;
    g_mapViewMode = 1;
    int x, column, row;
    for (row = y % 20; y < bottom; ++y) {
        for (column = left % 20, x = left; x < right; ++x) {
            int index = row * 20 + column;
            unsigned char &flag = g_mapViewTileFlags[index];
            if (y < g_mapViewTop || y >= g_mapViewBottom ||
                x < g_mapViewLeft || x >= g_mapViewRight) {
                flag = mode | 0x80;
                g_mapViewMode = 0;
            } else if (flag & 0x80) {
                g_mapViewMode = 0;
            }
            if (g_mapIdLookup[index] != -1 && !(provisional_sub_3cbf0(x, y) & 0xffff)) {
                flag = 0x80;
                g_mapViewMode = 0;
            }
            updateVisibleTile(x, y, left, top, column, row, flag);
            if (column == 19) column = 0; else ++column;
        }
        if (row == 19) row = 0; else ++row;
    }
    if (!g_mapViewMode) {
        for (row = top % 20, y = top; y < bottom; ++y) {
            for (column = left % 20, x = left; x < right; ++x) {
                int flag = g_mapViewTileFlags[row * 20 + column];
                if (flag & 0x80) {
                    cost += g_mapViewCosts[MapView_RenderTile(x, y, column, row, flag & 0x7f)];
                    if (cost > budget) break;
                }
                if (column == 19) column = 0; else ++column;
            }
            if (cost > budget) break;
            if (row == 19) row = 0; else ++row;
        }
        if (cost <= budget) g_mapViewMode = 1;
    }
    g_mapViewColumns = columns;
    g_mapViewRows = rows;
    g_mapViewLeft = left;
    g_mapViewRight = right;
    g_mapViewTop = top;
    g_mapViewBottom = bottom;
}
