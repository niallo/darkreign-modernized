#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SoundEffect {
    unsigned char disabled;
    unsigned char unknown01[7];
    int cacheSize;
    void *data;
    unsigned int unknown10[8]; // LP64 sizeof(PackEntry) == 32 (+0x18..+0x37)
    unsigned int lastTime, lastVolume;
    struct SoundEffect *next;
} SoundEffect;

typedef struct SoundCacheSlot {
    SoundEffect *effect;
    void *lockedMem;
} SoundCacheSlot;

extern SoundEffect *g_soundEffectList;
extern int g_soundEffectSerial;
extern int g_soundCacheCount;
extern int g_soundCacheBytes;
extern SoundCacheSlot g_soundCache[100];
extern int g_soundDuplicateCount;
extern int g_soundUniqueCount;
extern int g_soundUsedCount;
extern int g_soundLoadCount;
extern int g_soundHitCount;

#ifdef __cplusplus
}
#endif
