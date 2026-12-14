#include "battle_camera.h"
// LP64 override for src/igievent_play_positional_sound.cpp (RVA 0xab5c0, playSound).
// Reads int16_t volume at offset +2 of the packed 16-byte LP64 SoundRecord
// (+0: i16 serial, +2: i16 volume, +4: i32 loopCount, +8: SoundEffect *effect)
// instead of reading loopCount (1) at +4.
#include <stdint.h>
#include <string.h>
#include "retail_strings.h"
#include "sound_accounting.h"

struct PlaybackRequest {
    int16_t serial;
    int16_t volume;
    int32_t loopCount;
    SoundEffect *effect;
};
static_assert(sizeof(PlaybackRequest) == 16, "LP64 PlaybackRequest must be 16 bytes");

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall MapTile_IsVisible(int, int, int);
unsigned __fastcall Line_HypotenuseAt(int, int, const char *, int);
unsigned char __fastcall Sound_RequestHasNoEffect(PlaybackRequest *);
int __fastcall provisional_sub_334f0(PlaybackRequest *, int, int, int, int);
extern int g_viewTeam, g_mapViewTileX, g_mapViewTileY;
extern int g_igiSoundRadius;
extern unsigned char g_tacticsEnablePanning;
extern const char g_igiSoundRequestCondition[], g_igiSoundRadiusCondition[];
extern const char g_igiSoundRequestFile[], g_igiSoundRadiusFile[], g_igiSoundDistanceFile[];

int __fastcall IgiEvent_PlayPositionalSound(PlaybackRequest *request,
                                           int tileX, int tileY, int owner) {
    if (!request)
        DR_ASSERT_AT(83, g_igiSoundRequestFile, g_igiSoundRequestCondition, "se");
    if (!g_igiSoundRadius)
        DR_ASSERT_AT(84, g_igiSoundRadiusFile, g_igiSoundRadiusCondition, "tinfo.igi.sfxradius");
    int visible = 0;
    for (int x = tileX - 1; x <= tileX + 1 && !visible; ++x)
        for (int y = tileY - 1; !visible && y <= tileY + 1; ++y)
            visible = MapTile_IsVisible(x, y, g_viewTeam);
    if (!visible || Sound_RequestHasNoEffect(request))
        return 0;
    int deltaX = tileX - g_mapViewTileX - (BattleTilesX() + 1) / 2;
    int deltaY = tileY - g_mapViewTileY - (BattleTiles() + 1) / 2;
    int absY = deltaY < 0 ? -deltaY : deltaY;
    int absX = deltaX < 0 ? -deltaX : deltaX;
    int distance = (int)(Line_HypotenuseAt(absX, absY,
        DR_STR(g_igiSoundDistanceFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"), 100) / 100u);
    if (deltaX > g_igiSoundRadius || distance > g_igiSoundRadius)
        return 0;
    int16_t reqVolume = 0;
    memcpy(&reqVolume, reinterpret_cast<const unsigned char *>(request) + 2, sizeof(reqVolume));
    int priority = g_igiSoundRadius - distance;
    int volume = static_cast<int>(reqVolume) * priority / g_igiSoundRadius;
    int pan = 64;
    if (g_tacticsEnablePanning)
        pan = ((g_igiSoundRadius + deltaX) * 127) / (g_igiSoundRadius * 2);
    provisional_sub_334f0(request, owner, volume, priority, pan);
    return 1;
}
}
