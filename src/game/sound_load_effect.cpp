// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x336d0, 0x339f5).
// Loads a sound effect into the locked Miles sound cache, evicting LRU entries.
#include <string.h>
#include "game_report.h"
#include "packman.h"
#include "retail_strings.h"

struct SoundEffectCacheView {
    unsigned char disabled;
    unsigned char pad01[3];
    int useCount;          // +0x04 (DWORD, retail [edx+4] at RVA 0x33758)
    int cacheSize;         // +0x08
    void *data;            // +0x0c
    unsigned int packEntry[4]; // +0x10
};

struct SoundCacheSlot {
    SoundEffectCacheView *effect;
    void *lockedMem;
};

struct SoundChannel {
    void *sample;
    SoundEffectCacheView *effect;
    unsigned char rest[0x10];
};

extern "C" {
extern int g_soundCacheCount;
extern int g_soundCacheBytes;
extern int g_soundCacheLimit;
extern int g_soundUsedCount;
extern int g_soundLoadCount;
extern int g_soundHitCount;
extern int g_soundChannelCount;
SoundCacheSlot g_soundCache[100] = {};
extern SoundChannel g_soundChannels[8];

extern const char capacityFile[], capacityCondition[], budgetFile[], budgetFormat[];
extern const char evictionFile[], evictionCondition[], roomFile[], roomCondition[];
extern const char slotFile[], slotCondition[], readFile[], readFormat[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
__declspec(dllimport) int __stdcall AIL_sample_status(void *sample);
__declspec(dllimport) void *__stdcall AIL_mem_alloc_lock(unsigned size);
__declspec(dllimport) void __stdcall AIL_mem_free_lock(void *memory);

static inline int playingSound(const SoundEffectCacheView *effect)
{
    for (int j = 0; j < g_soundChannelCount; ++j)
        if (g_soundChannels[j].effect == effect &&
            AIL_sample_status(g_soundChannels[j].sample) != 2)
            return 1;
    return 0;
}

static inline unsigned char evictSound()
{
    if (!g_soundCacheCount)
        return 1;
    int found = 0;
    int best = 0;
    for (int i = 0; i < g_soundCacheCount; ++i) {
        SoundEffectCacheView *effect = g_soundCache[i].effect;
        if (effect->useCount <= g_soundCache[best].effect->useCount) {
            if (playingSound(effect))
                continue;
            found = 1;
            best = i;
        }
    }
    if (!found)
        return 0;
    g_soundCacheBytes -= g_soundCache[best].effect->cacheSize;
    if (g_soundCacheBytes < 0)
        Game_Assert(325, DR_STR(evictionFile, "D:\\Dev\\Projects\\DarkReign\\Sound.c"),
                    DR_STR(evictionCondition, "curcache >= 0"));
    AIL_mem_free_lock(g_soundCache[best].lockedMem);
    if (g_soundCacheCount > 1 && best < g_soundCacheCount - 1)
        memcpy(&g_soundCache[best], &g_soundCache[g_soundCacheCount - 1], sizeof(SoundCacheSlot));
    --g_soundCacheCount;
    return 1;
}

int __fastcall Sound_LoadEffect(SoundEffectCacheView *effect)
{
    if (g_soundCacheCount > 100)
        Game_Assert(367, DR_STR(capacityFile, "D:\\Dev\\Projects\\DarkReign\\Sound.c"),
                    DR_STR(capacityCondition, "cachecount <= SOUND_MAXCACHENUM"));
    if (g_soundCacheLimit < g_soundCacheBytes) {
        g_reportFile = DR_STR(budgetFile, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
        g_reportLine = 370;
        Game_Report(2, DR_STR(budgetFormat, "Cache exceeded max value %d %d"),
                    g_soundCacheBytes, g_soundCacheLimit);
        return -1;
    }
    if (effect->disabled)
        return -1;
    if (!effect->useCount)
        ++g_soundUsedCount;
    ++effect->useCount;
    for (int i = 0; i < g_soundCacheCount; ++i) {
        if (g_soundCache[i].effect == effect) {
            ++g_soundHitCount;
            return i;
        }
    }
    ++g_soundLoadCount;
    while (g_soundCacheLimit - g_soundCacheBytes < effect->cacheSize || g_soundCacheCount == 100) {
        if (!evictSound())
            return -1;
    }
    if (g_soundCacheLimit - g_soundCacheBytes < effect->cacheSize)
        Game_Assert(412, DR_STR(roomFile, "D:\\Dev\\Projects\\DarkReign\\Sound.c"),
                    DR_STR(roomCondition, "maxcache-curcache >= sfx->size"));
    if (g_soundCacheCount >= 100)
        Game_Assert(413, DR_STR(slotFile, "D:\\Dev\\Projects\\DarkReign\\Sound.c"),
                    DR_STR(slotCondition, "cachecount < SOUND_MAXCACHENUM"));
    SoundCacheSlot *slot = &g_soundCache[g_soundCacheCount];
    slot->lockedMem = AIL_mem_alloc_lock(effect->cacheSize);
    if (slot->lockedMem) {
        if (!Packman_ReadEntry(slot->lockedMem, reinterpret_cast<PackEntry *>(effect->packEntry))) {
            AIL_mem_free_lock(slot->lockedMem);
            effect->disabled = 1;
            g_reportFile = DR_STR(readFile, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
            g_reportLine = 431;
            Game_Report(2, DR_STR(readFormat, "Error reading [%s] from pack file"), effect->data);
            return -1;
        }
        slot->effect = effect;
        g_soundCacheBytes += effect->cacheSize;
        return g_soundCacheCount++;
    }
    return -1;
}
}
