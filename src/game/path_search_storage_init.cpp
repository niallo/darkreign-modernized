#include "path_search_state.h"
// GOG decoded RVA 0x6e90. Original routine and field names are unknown.
// The three field widths/offsets follow the 12-byte allocation and its stores.
struct SearchStorage {
    int count;
    int capacity;
    void **entries;
};
extern "C" {
void * __fastcall Game_Allocate(unsigned int);
void __fastcall Game_Assert(int, const char *, const char *);
extern int g_localPathParity;
extern const char retail_1c3874[], retail_1c3878[], retail_1c38a0[], retail_1c38ac[];
extern SearchStorage *g_searchOpenHeap;
extern unsigned char **g_pathSearchRows, *g_searchDebugGenerations;
extern int retail_34f528, retail_34f52c, retail_34f530;
void __fastcall provisional_sub_6e90(int capacity, int unused, int limit)
{
    g_localPathParity = 0;
    int actualCapacity = capacity > 16384 ? capacity : 16384;
    SearchStorage *storage = (SearchStorage *)Game_Allocate(sizeof(SearchStorage));
    if (!storage) Game_Assert(422, retail_1c3878, retail_1c3874);
    storage->count = 0;
    storage->capacity = actualCapacity;
    storage->entries = (void **)Game_Allocate((actualCapacity + 1) * sizeof(void *));
    if (!storage->entries) Game_Assert(429, retail_1c38ac, retail_1c38a0);
    g_searchOpenHeap = storage;
    g_pathSearchRows = 0;
    g_searchDebugGenerations = 0;
    retail_34f52c = limit;
    g_activeSearchUnit.unit = 0;
    retail_34f530 = limit * 3;
    retail_34f528 = limit * 3;
    g_pathSearchTraceState.effects = nullptr;
    Path_Init(&g_pathSearchTraceState.revPath);
}
}
