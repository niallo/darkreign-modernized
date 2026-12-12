// GOG 2.1.0.46 DKREIGN.EXE RVA 0x32f60, 208 bytes.
// Queue provenance: provisional_sub_32f60. Sound.c line 224 diagnostic.
// Semantic name describes observed cleanup; original function name is unknown.
#include "sound_accounting.h"
#include "game_report.h"
#include "retail_strings.h"
extern "C" {
void __fastcall Game_FreeSlot(void *slot);
__declspec(dllimport) void __stdcall AIL_mem_free_lock(void *memory);
// Reuse existing bound string symbols (legacy address names).
extern const char text_1d1890[];
extern const char text_1d18b4[];

void __fastcall Sound_ClearEffectCache(void)
{
    int index;
    SoundEffect *node;
    for (index = 0; index < g_soundCacheCount; ++index) {
        const SoundEffect *effect = g_soundCache[index].effect;
        const int *size = &effect->cacheSize;
        if (g_soundCacheBytes < *size) {
            g_reportFile = DR_STR(text_1d1890, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
            g_reportLine = 224;
            Game_Report(1, DR_STR(text_1d18b4, "Bad Cache size %d/%d"),
                        g_soundCacheBytes, *size);
            g_soundCacheBytes = 0;
        } else {
            g_soundCacheBytes -= *size;
        }
        AIL_mem_free_lock(g_soundCache[index].lockedMem);
    }
    g_soundCacheCount = 0;
    while (g_soundEffectList != 0) {
        node = g_soundEffectList;
        g_soundEffectList = node->next;
        Game_FreeSlot(&node->data);
        Game_FreeSlot(&node);
    }
    g_soundUniqueCount = 0;
    g_soundDuplicateCount = 0;
    g_soundEffectSerial = 0;
}
}
