/*
 * Retail RVA: 0x33a40 (size 119 B)
 * Queue symbol: provisional_sub_33a40
 * Semantic name: Sound_AllocChannel
 * LP64 override: SoundChannel is 32 bytes (void *sample + 16B + inUse at +24 + 7B),
 * matching port/overrides/sound_pending_clear.cpp.
 */

#include <stddef.h>
#include "retail_strings.h"

extern "C" {

struct SoundChannelHandle {
    int channelIndex;
    int field04;
#ifdef DR_PORT_LP64
    void *head;
    void *tail;
#else
    int field08;
    int field0c;
#endif
};

struct SoundChannelSlot {
#ifdef DR_PORT_LP64
    void *sample;              // +0x00
    unsigned char pad08[0x14]; // +0x08..+0x1b (effect, owner, priority, field10)
    unsigned char inUse;       // +0x1c (matches SoundPlaybackState::reserved)
    unsigned char pad1d[3];    // +0x1d..+0x1f
#else
    unsigned char inUse;
    unsigned char pad[23];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(SoundChannelSlot) == 32, "SoundChannelSlot LP64 stride");
static_assert(offsetof(SoundChannelSlot, inUse) == 0x1c, "SoundChannelSlot::inUse must be at +0x1c");
#endif

extern const char retail_source_path_001d1cf8[];
extern const char g_soundAssertCondR[];
extern unsigned char g_soundDigitalActive;
extern int g_soundChannelCount;
extern SoundChannelSlot g_soundChannels[];

void __fastcall Game_Assert(int line, const char* file, const char* cond);

int __fastcall Sound_AllocChannel(SoundChannelHandle* r)
{
    int index;

    if (!r) {
        DR_ASSERT_FILE_AT(
            1062,
            retail_source_path_001d1cf8,
            "D:\\Dev\\Projects\\DarkReign\\Sound.c",
            g_soundAssertCondR,
            "r");
    }

    r->channelIndex = -1;
    r->field04 = 0;
#ifdef DR_PORT_LP64
    r->head = 0;
    r->tail = 0;
#else
    r->field08 = 0;
    r->field0c = 0;
#endif

    if (!g_soundDigitalActive) {
        return 1;
    }

    for (index = g_soundChannelCount - 1; index >= 0; index--) {
        if (!g_soundChannels[index].inUse) {
            g_soundChannels[index].inUse = 1;
            r->channelIndex = index;
            return 1;
        }
    }

    return 0;
}

}
