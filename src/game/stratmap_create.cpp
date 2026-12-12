#include <string.h>

extern "C" void * __fastcall Game_Allocate(unsigned int bytes);
extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" const char retail_source_path_001cf4ec[];
extern "C" const char provisional_condition_001cf4e0[];

// Provisional layout: nine independently freed slots (neighbor RVA 0x25750),
// followed by five scalar fields. Original type and member names are unknown.
struct ProvisionalStratmap {
    void *slots[9];
    int second;
    int first;
    int third;
    int field30;
    int field34;
};

extern "C" ProvisionalStratmap * __fastcall provisional_sub_256f0(int first, int second, int third)
{
    ProvisionalStratmap *map = (ProvisionalStratmap *)Game_Allocate(sizeof(ProvisionalStratmap));
    if (!map)
        Game_Assert(48, retail_source_path_001cf4ec, provisional_condition_001cf4e0);
    memset(map->slots, 0, sizeof(map->slots));
    map->first = first;
    map->second = second;
    map->third = third;
    map->field30 = 0;
    map->field34 = 0;
    return map;
}
