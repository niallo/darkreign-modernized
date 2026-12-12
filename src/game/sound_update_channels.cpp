// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x34650, 0x34afd) (1197 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Sound.c.
// Semantic symbol: @Sound_Init@8 (direct caller at RVA 0xe0c0).
//
// Initializes the Miles Sound System digital audio driver (trying 11025 Hz
// 8-bit stereo, falling back to mono), allocates up to 8 sample channels,
// flushes any stale sound cache/effect list state, and opens Redbook CD audio.
//
// Legacy bound extern names from config/bindings.json (driverName, word_218a50,
// byte_218a54, text_*) are declared with their exact COFF symbols so relocation
// resolution matches retail; externally bound .data strings are wrapped with
// DR_STR for retail-byte verification.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"
#include "sound_accounting.h"
#include "sound_cd_stop.h"
#include "sound_channels.h"

struct PackClass;

struct WaveFormat {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short alignment;
    unsigned short bits;
};

extern "C" {
extern void *g_soundDriver;
extern unsigned char g_soundInitialized;
extern int g_soundSavedCdVolume;
extern unsigned int g_soundFirstCdTrack;
extern unsigned int g_soundCdDeadline;
extern int g_soundCacheLimit;
extern const PackClass *g_soundOriginalPackClass;
extern const PackClass *g_soundExpansionPackClass;
extern char driverName[];
extern int word_218a50;            // 0x218a50 (zeroed here; legacy bound symbol)
extern unsigned char byte_218a54;  // 0x218a54 (zeroed here; legacy bound symbol)

extern const char text_1d1890[];
extern const char text_1d18b4[];
extern const char text_1d232c[];
extern const char text_1d2350[];
extern const char text_1d2374[];
extern const char text_1d2398[];
extern const char text_1d23bc[];
extern const char text_1d23e0[];
extern const char text_1d2404[];
extern const char text_1d2410[];
extern const char text_1d2434[];
extern const char text_1d245c[];
extern const char text_1d2480[];
extern const char text_1d24a4[];
extern const char text_1d24c4[];
extern const char text_1d24e8[];
extern const char text_1d250c[];
extern const char text_1d2530[];
extern const char text_1d2554[];
extern const char text_1d2578[];

void __fastcall Game_FreeSlot(void *slot);

__declspec(dllimport) void __stdcall AIL_startup();
__declspec(dllimport) int __stdcall AIL_set_preference(int number, int value);
__declspec(dllimport) int __stdcall AIL_waveOutOpen(void **driver, void *hWaveOut,
                                                    int wDeviceID, WaveFormat *format);
__declspec(dllimport) const char *__stdcall AIL_last_error();
__declspec(dllimport) void __stdcall AIL_digital_configuration(void *driver, int *rate,
                                                               int *format, char *name);
__declspec(dllimport) void *__stdcall AIL_allocate_sample_handle(void *driver);
__declspec(dllimport) void __stdcall AIL_init_sample(void *sample);
__declspec(dllimport) void __stdcall AIL_mem_free_lock(void *memory);
__declspec(dllimport) void *__stdcall AIL_redbook_open(int which);
__declspec(dllimport) int __stdcall AIL_redbook_volume(void *redbook);

#define SOUND_REPORT_AT(file, line) \
    g_reportFile = (file); \
    g_reportLine = (line)

int __fastcall Sound_Init(int enableDigital, int enableCd) {
    if (g_soundInitialized == 1)
        return 0;

    memcpy(driverName, "No Sound Driver", sizeof("No Sound Driver"));
    g_soundDigitalActive = 0;
    g_soundInitialized = 1;
    g_soundCdPending = 0;
    g_soundCdTrack = 0;
    byte_218a54 = 0;
    g_soundRedbook = 0;
    g_soundOriginalPackClass = 0;
    g_soundExpansionPackClass = 0;
    g_soundCdStopEnabled = enableCd;
    g_soundSavedCdVolume = 0;
    word_218a50 = 0;
    g_soundChannelCount = 0;
    g_soundCacheBytes = 0;
    g_soundEffectSerial = 0;
    g_soundCacheCount = 0;
    g_soundLoadCount = 0;
    g_soundCdDeadline = 0;
    g_soundHitCount = 0;
    g_soundFirstCdTrack = 1;
    g_soundUsedCount = 0;

    AIL_startup();
    g_soundCacheLimit = 0x40000;

    if (enableDigital) {
        AIL_set_preference(15, 0);
        WaveFormat fmt;
        fmt.tag = 1;
        fmt.channels = 2;
        fmt.rate = 11025;
        fmt.bytesPerSecond = 22050;
        fmt.alignment = 2;
        fmt.bits = 8;

        int error = AIL_waveOutOpen(&g_soundDriver, 0, -1, &fmt);
        if (error) {
            SOUND_REPORT_AT(DR_STR(text_1d232c, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 1993);
            Game_Report(4, DR_STR(text_1d2350, "Stereo digital unavailable (EC %d)"), error);
            SOUND_REPORT_AT(DR_STR(text_1d2374, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 1994);
            Game_Report(4, AIL_last_error());
            SOUND_REPORT_AT(DR_STR(text_1d2398, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 1995);
            Game_Report(4, DR_STR(text_1d23bc, "Attempting to get mono digital..."));

            fmt.tag = 1;
            fmt.channels = 1;
            fmt.rate = 11025;
            fmt.bytesPerSecond = 11025;
            fmt.alignment = 1;
            fmt.bits = 8;
            error = AIL_waveOutOpen(&g_soundDriver, 0, -1, &fmt);
        }

        if (!error) {
            g_soundDigitalActive = 1;
            AIL_digital_configuration(g_soundDriver, 0, 0, driverName);
            for (g_soundChannelCount = 0; g_soundChannelCount < 8; ++g_soundChannelCount) {
                void *sample = AIL_allocate_sample_handle(g_soundDriver);
                g_soundChannels[g_soundChannelCount].sample = sample;
                if (!sample)
                    break;
                AIL_init_sample(sample);
                SoundPlaybackState &playback = soundPlayback(g_soundChannels[g_soundChannelCount]);
                playback.effect = 0;
                playback.owner = -1;
                playback.priority = -1;
                playback.field10 = -1;
                playback.reserved = 0;
            }
            SOUND_REPORT_AT(DR_STR(text_1d23e0, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2024);
            Game_Report(4, DR_STR(text_1d2404, "%s (%dv)"), driverName, g_soundChannelCount);
        } else {
            SOUND_REPORT_AT(DR_STR(text_1d2410, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2030);
            Game_Report(2, DR_STR(text_1d2434, "Failure on digital audio driver (EC %d)"), error);
            SOUND_REPORT_AT(DR_STR(text_1d245c, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2031);
            Game_Report(2, AIL_last_error());
        }
    } else {
        SOUND_REPORT_AT(DR_STR(text_1d2480, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2036);
        Game_Report(4, DR_STR(text_1d24a4, "Digital Audio was not requested"));
    }

    for (int i = 0; i < g_soundCacheCount; ++i) {
        const SoundEffect *effect = g_soundCache[i].effect;
        const int *sizePtr = &effect->cacheSize;
        if (g_soundCacheBytes < *sizePtr) {
            SOUND_REPORT_AT(DR_STR(text_1d1890, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 224);
            Game_Report(1, DR_STR(text_1d18b4, "Bad Cache size %d/%d"),
                        g_soundCacheBytes, *sizePtr);
            g_soundCacheBytes = 0;
        } else {
            g_soundCacheBytes -= *sizePtr;
        }
        AIL_mem_free_lock(g_soundCache[i].lockedMem);
    }
    g_soundCacheCount = 0;

    while (g_soundEffectList != 0) {
        SoundEffect *node = g_soundEffectList;
        g_soundEffectList = node->next;
        Game_FreeSlot(&node->data);
        Game_FreeSlot(&node);
    }

    g_soundUniqueCount = 0;
    g_soundDuplicateCount = 0;
    g_soundEffectSerial = 0;
    g_soundRedbook = AIL_redbook_open(0);
    if (g_soundRedbook) {
        if (g_soundCdStopEnabled)
            stopCdPlayback();
        g_soundSavedCdVolume = g_soundRedbook ? AIL_redbook_volume(g_soundRedbook) : 0;
        SOUND_REPORT_AT(DR_STR(text_1d24c4, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2053);
        Game_Report(4, DR_STR(text_1d24e8, "We have control of Redbook Audio"));
    } else {
        SOUND_REPORT_AT(DR_STR(text_1d250c, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2057);
        Game_Report(4, DR_STR(text_1d2530, "Unable to get Redbook Audio control"));
    }

    if (!g_soundCdStopEnabled) {
        SOUND_REPORT_AT(DR_STR(text_1d2554, "D:\\Dev\\Projects\\DarkReign\\Sound.c"), 2062);
        Game_Report(4, DR_STR(text_1d2578, "Not playing CD Music"));
    }
    return 1;
}
}
