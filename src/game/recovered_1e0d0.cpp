// Provisional names and partial layouts inferred from decoded GOG retail accesses.
struct ProvisionalNode {
    unsigned char unknown0[16];
    ProvisionalNode *previous, *next;
    unsigned char unknown10[16];
    int x, y;
};
struct ProvisionalCell {
    unsigned char unknown0[216];
    ProvisionalNode *head;
    unsigned char unknown98[4096 - 224];
};
extern "C" {
extern int g_mapWidth, g_mapHeight;
extern ProvisionalCell **g_mapgridRows;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char retail_source_path_001ce59c[], provisional_badCoordinates[];
void __cdecl Game_Report(int, const char *, ...);
void __fastcall provisional_insert_1e0d0(ProvisionalNode *node) {
    int x = node->x, y = node->y;
    if (x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight) {
        ProvisionalCell *cell = &g_mapgridRows[y / 16][x / 16];
        node->next = cell->head;
        if (node->next) node->next->previous = node;
        node->previous = 0;
        cell->head = node;
    } else {
        g_reportFile = retail_source_path_001ce59c;
        g_reportLine = 769;
        Game_Report(1, provisional_badCoordinates, x, y, g_mapWidth, g_mapHeight);
    }
}
}
