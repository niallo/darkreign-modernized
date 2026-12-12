extern "C" {
void *g_soundRedbook;

__declspec(dllimport) void __stdcall AIL_redbook_set_volume(void *redbook, int volume);

void __fastcall Sound_SetCdVolume(int volume) {
    void *redbook = g_soundRedbook;
    if (redbook) {
        void (__stdcall *setVolume)(void *, int) = AIL_redbook_set_volume;
        if (volume <= 0)
            volume = 0;
        if (volume >= 127)
            volume = 127;
        setVolume(redbook, volume);
    }
}

unsigned char __fastcall Sound_HasRedbook() {
    return g_soundRedbook != 0;
}
}
#include "game_report.h"

struct SoundChannel {
    void *sample;
    unsigned char rest[0x14];
};

extern "C" {
extern int g_soundCdStopEnabled;
extern unsigned char g_soundCdPending;
extern const char g_soundCdStopSource[];
extern const char g_soundCdStopText[];

void *g_soundDriver = 0;
unsigned char g_soundDigitalActive = 0;
extern unsigned char g_soundInitialized;
int g_soundSavedCdVolume;
int g_soundChannelCount;
// Sound startup caps the table at eight 24-byte channels.
SoundChannel g_soundChannels[8];

void __fastcall Sound_LogStats();

__declspec(dllimport) void __stdcall AIL_release_sample_handle(void *sample);
__declspec(dllimport) void __stdcall AIL_waveOutClose(void *driver);
__declspec(dllimport) void __stdcall AIL_redbook_close(void *redbook);
__declspec(dllimport) void __stdcall AIL_shutdown();

// VC4.2 gives the shutdown path its retail register allocation with this local copy.
static inline void setCdVolumeInline(int volume) {
    void *redbook = g_soundRedbook;
    if (redbook) {
        void (__stdcall *setVolume)(void *, int) = AIL_redbook_set_volume;
        if (volume <= 0)
            volume = 0;
        if (volume >= 127)
            volume = 127;
        setVolume(redbook, volume);
    }
}

}

#include "sound_cd_stop.h"

extern "C" {
void __fastcall Sound_Shutdown() {
    if (!g_soundInitialized)
        return;
    g_soundInitialized = 0;
    Sound_LogStats();
    if (g_soundDigitalActive) {
        for (int i = 0; i < g_soundChannelCount; ++i)
            AIL_release_sample_handle(g_soundChannels[i].sample);
        AIL_waveOutClose(g_soundDriver);
        g_soundDriver = 0;
    }
    if (g_soundRedbook) {
        setCdVolumeInline(g_soundSavedCdVolume);
        if (g_soundCdStopEnabled)
            stopCdPlayback();
        AIL_redbook_close(g_soundRedbook);
    }
    AIL_shutdown();
    g_soundDigitalActive = 0;
}
}

#include "sound_accounting.h"

// The channel table has a 24-byte stride at all three callers.
struct PlaybackChannel {
    void *sample;
    SoundEffect *effect;
    int owner, priority, field10;
    unsigned char rest[4];
};

extern "C" {
extern const char soundCacheLower[], soundCacheUpper[], soundCorruptFile[];
extern const char retail_source_path_001d1bf0[], retail_source_path_001d1c34[];
extern const char retail_source_path_001d1c58[];
void __fastcall Game_Assert(int, const char *, const char *);
__declspec(dllimport) unsigned int __stdcall AIL_ms_count();
__declspec(dllimport) void __stdcall AIL_init_sample(void *);
__declspec(dllimport) void __stdcall AIL_set_sample_pan(void *, int);
__declspec(dllimport) int __stdcall AIL_set_sample_file(void *, void *, int);
__declspec(dllimport) void __stdcall AIL_set_sample_volume(void *, int);
__declspec(dllimport) void __stdcall AIL_set_sample_loop_count(void *, int);
__declspec(dllimport) void __stdcall AIL_start_sample(void *);

int __fastcall provisional_sub_33340(int cachepos, PlaybackChannel *channel, int volume,
                                    int owner, int priority, int field10,
                                    int loopCount, int pan) {
    if (cachepos < 0)
        Game_Assert(806, retail_source_path_001d1bf0, soundCacheLower);
    if (cachepos >= 100)
        Game_Assert(807, retail_source_path_001d1c34, soundCacheUpper);

    SoundEffect *effect = g_soundCache[cachepos].effect;
    if (AIL_ms_count() - effect->lastTime <= 200 &&
        (unsigned int)volume - effect->lastVolume < 32)
        return 0;
    effect->lastTime = AIL_ms_count();
    effect->lastVolume = volume;

    AIL_init_sample(channel->sample);
    AIL_set_sample_pan(channel->sample, pan);
    if (!AIL_set_sample_file(channel->sample, g_soundCache[cachepos].lockedMem, 0)) {
        g_reportFile = retail_source_path_001d1c58;
        g_reportLine = 836;
        Game_Report(2, soundCorruptFile, (const char *)effect->data);
        effect->disabled = 1;
        return 0;
    }
    channel->effect = effect;
    channel->owner = owner;
    channel->priority = priority;
    channel->field10 = field10;
    AIL_set_sample_volume(channel->sample, volume);
    AIL_set_sample_loop_count(channel->sample, loopCount);
    AIL_start_sample(channel->sample);
    return 1;
}
}
