extern const char *g_reportFile;
extern int g_reportLine;
extern unsigned char __cdecl Game_Report(int category, const char *fmt, ...);
extern void __fastcall Game_FreeSlot(void *slot);
extern __declspec(dllimport) void __stdcall AIL_mem_free_lock(void *ptr);

#include "sound_accounting.h"

void __fastcall Sound_LogStats(void)
{
    int i;
    SoundEffect *node;

    g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
    g_reportLine = 1781;
    Game_Report(0x10, "Clearing sfx knowledge");

    if (g_soundLoadCount + g_soundHitCount > 2000) {
        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1786;
        Game_Report(0x10, "");

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1787;
        Game_Report(0x10, "Sound Info :");

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1788;
        Game_Report(0x10, "");

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1789;
        Game_Report(0x10, "  Effects Initialised     : %ld",
                    g_soundDuplicateCount + g_soundUniqueCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1790;
        Game_Report(0x10, "  Unique / Duplicate      : %ld / %ld",
                    g_soundUniqueCount, g_soundDuplicateCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1791;
        Game_Report(0x10, "");

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1792;
        Game_Report(0x10, "  Effects Actually Used   : %ld",
                    g_soundUsedCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1793;
        Game_Report(0x10, "  Actual Requests         : %ld",
                    g_soundLoadCount + g_soundHitCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1794;
        Game_Report(0x10, "  Actual Loads            : %ld",
                    g_soundLoadCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1795;
        Game_Report(0x10, "");

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1796;
        Game_Report(0x10, "  Effective Requests      : %ld",
                    g_soundLoadCount - g_soundUsedCount + g_soundHitCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1797;
        Game_Report(0x10, "  Misses / Hits           : %ld / %ld",
                    g_soundLoadCount - g_soundUsedCount, g_soundHitCount);

        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
        g_reportLine = 1798;
        Game_Report(0x10, "");
    }

    for (i = 0; i < g_soundCacheCount; i++) {
        const SoundEffect *effect = g_soundCache[i].effect;
        const int *sizePtr = &effect->cacheSize;
        if (g_soundCacheBytes < *sizePtr) {
            g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
            g_reportLine = 224;
            Game_Report(1, "Bad Cache size %d/%d", g_soundCacheBytes, *sizePtr);
            g_soundCacheBytes = 0;
        } else {
            g_soundCacheBytes -= *sizePtr;
        }
        AIL_mem_free_lock(g_soundCache[i].lockedMem);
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
    g_soundLoadCount = 0;
    g_soundHitCount = 0;
    g_soundUsedCount = 0;
}
