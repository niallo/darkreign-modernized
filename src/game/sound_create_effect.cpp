// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x33030, 0x33234) (516 bytes).
// Queue symbol: @provisional_sub_33030@12 -> semantic name: Sound_CreateEffect.
// Initializes a SoundEffect handle and looks up or registers its SoundSfx entry
// in g_soundEffectList (inlined Sound_RegisterSfx helper from Sound.c lines 524-594).

#include <stddef.h>
#include <string.h>
#include "game_report.h"
#include "packman.h"
#include "retail_strings.h"

struct SoundSfx {
    unsigned char disabled;       // +0x00
    unsigned char pad01[3];
    int useCount;                 // +0x04
    int size;                     // +0x08
    char *filename;               // +0x10 on LP64
    PackEntry packEntry;          // +0x18..+0x37 on LP64 (32 bytes)
    int reserved20;               // +0x38 on LP64 (SoundEffect::lastTime)
    int reserved24;               // +0x3c on LP64 (SoundEffect::lastVolume)
    SoundSfx *next;               // +0x40 on LP64 (SoundEffect::next)
};
#ifdef DR_PORT_LP64
static_assert(sizeof(PackEntry) == 32, "LP64 PackEntry must be 32 bytes");
static_assert(offsetof(SoundSfx, reserved20) == 0x38, "SoundSfx::reserved20 must match SoundEffect::lastTime");
static_assert(offsetof(SoundSfx, reserved24) == 0x3c, "SoundSfx::reserved24 must match SoundEffect::lastVolume");
static_assert(offsetof(SoundSfx, next) == 0x40, "SoundSfx::next must match SoundEffect::next");
#endif

struct SoundEffect {
    int serial;                   // +0x00
    int volume;                   // +0x04
    int loopCount;                // +0x08
    SoundSfx *sfx;                // +0x0c
};

extern "C" {
SoundSfx *g_soundEffectList = {};            // RVA 0x1d1870
extern int g_soundEffectSerial;                // RVA 0x218a4c
extern PackClass *g_soundExpansionPackClass;   // RVA 0x218a58
extern PackClass *g_soundOriginalPackClass;    // RVA 0x218b74
extern int g_soundCacheLimit;                  // RVA 0x218b80
extern int g_soundUniqueCount;                 // RVA 0x218f68
extern int g_soundDuplicateCount;              // RVA 0x218f6c
extern const char *g_errorFile;                // RVA 0x318ac4
extern int g_errorLine;                        // RVA 0x318ac8

extern const char g_soundCreateEffectAssertCond[];  // RVA 0x1d1b8c
extern const char retail_source_path_001d1b90[];    // RVA 0x1d1b90
extern const char retail_source_path_001d1a94[];    // RVA 0x1d1a94
extern const char g_soundNullFilenameMsg[];         // RVA 0x1d1ab8
extern const char retail_source_path_001d1ad0[];    // RVA 0x1d1ad0
extern const char g_soundAllocErrorTag[];           // RVA 0x1d1af4
extern const char retail_source_path_001d1b00[];    // RVA 0x1d1b00
extern const char g_soundOpenErrorMsg[];            // RVA 0x1d1b24
extern const char retail_source_path_001d1b38[];    // RVA 0x1d1b38
extern const char g_soundCacheLimitMsg[];           // RVA 0x1d1b5c

void *__fastcall Game_Allocate(unsigned int size);
char *__fastcall Game_DuplicateString(const char *str);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Error(int code, const char *tag, ...);
__declspec(dllimport) int __cdecl _stricmp(const char *s1, const char *s2);

static inline SoundSfx *Sound_RegisterSfx(const char *filename)
{
    if (*filename == '\0') {
        g_reportFile = DR_STR(retail_source_path_001d1a94, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
        g_reportLine = 524;
        Game_Report(2, DR_STR(g_soundNullFilenameMsg, "Null effect filename"));
        return 0;
    }

    SoundSfx *sfx;
    for (sfx = g_soundEffectList; sfx != 0; sfx = sfx->next) {
        if (_stricmp(filename, sfx->filename) == 0) {
            g_soundDuplicateCount++;
            return sfx;
        }
    }

    sfx = static_cast<SoundSfx *>(Game_Allocate(sizeof(SoundSfx)));
    if (!sfx) {
        g_errorFile = DR_STR(retail_source_path_001d1ad0, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
        g_errorLine = 542;
        Game_Error(3, DR_STR(g_soundAllocErrorTag, "sound_sfx"));
    }

    g_soundUniqueCount++;
    sfx->useCount = 0;
    sfx->size = -1;
    sfx->reserved20 = 0;
    sfx->reserved24 = 0;
    sfx->filename = Game_DuplicateString(filename);
    sfx->disabled = 1;
    sfx->next = g_soundEffectList;
    g_soundEffectList = sfx;

    if ((g_soundExpansionPackClass && Packman_FindEntry(filename, g_soundExpansionPackClass, &sfx->packEntry)) ||
        (g_soundOriginalPackClass && Packman_FindEntry(filename, g_soundOriginalPackClass, &sfx->packEntry))) {
        sfx->size = static_cast<int>(sfx->packEntry.size);
    }

    if (sfx->size == -1) {
        g_reportFile = DR_STR(retail_source_path_001d1b00, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
        g_reportLine = 582;
        Game_Report(2, DR_STR(g_soundOpenErrorMsg, "Unable to open [%s]"), filename);
        return sfx;
    }

    if (sfx->size > g_soundCacheLimit) {
        g_reportFile = DR_STR(retail_source_path_001d1b38, "D:\\Dev\\Projects\\DarkReign\\Sound.c");
        g_reportLine = 594;
        Game_Report(2, DR_STR(g_soundCacheLimitMsg, "Effect [%s] exceeds current cache size (%dk)"),
                    filename, g_soundCacheLimit / 1024);
        return sfx;
    }

    sfx->disabled = 0;
    return sfx;
}

void __fastcall Sound_CreateEffect(SoundEffect *e, const char *filename, int volume)
{
    if (!e) {
        Game_Assert(622,
                    DR_STR(retail_source_path_001d1b90, "D:\\Dev\\Projects\\DarkReign\\Sound.c"),
                    DR_STR(g_soundCreateEffectAssertCond, "e"));
    }

    short serial = (short)g_soundEffectSerial;
    g_soundEffectSerial++;
    int loopCount = 1;
    if (volume <= 0) {
        volume = 0;
    }
    if (volume >= 127) {
        volume = 127;
    }
    short vol = (short)volume;
    SoundSfx *sfx = Sound_RegisterSfx(filename);
    unsigned char *dst = reinterpret_cast<unsigned char *>(e);
    memcpy(dst + 0, &serial, 2);
    memcpy(dst + 2, &vol, 2);
    memcpy(dst + 4, &loopCount, 4);
    memcpy(dst + 8, &sfx, 8);
}
}
