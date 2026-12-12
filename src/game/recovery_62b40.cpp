#include "retail_strings.h"

namespace {

struct SoundState {
    int instance;
    int volume;
    int flags;
    void *resource;
};

struct MessageSound {
    SoundState sound;
    MessageSound *next;
};

struct MessageBlip {
    int form;
};

struct MessageDefinition {
    char name[64];
    int timingMode;
    MessageSound *sounds;
    unsigned char queueSound;
    int soundType;
    unsigned char useMultilingualString;
    MessageBlip *blip;
    char text[256];
    int delay;
    unsigned field15c;
    MessageDefinition *next;
};

} // namespace

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Sound_ResetState(SoundState *sound);
void __fastcall Sound_CreateEffect(SoundState *sound, const char *name, int volume);

extern const char gamemsgAssertQueueCondition[];
extern const char gamemsgAssertQueueFile[];
extern const char gamemsgAssertSoundMessageCondition[];
extern const char gamemsgAssertSoundMessageFile[];
extern const char gamemsgAssertSoundNameCondition[];
extern const char gamemsgAssertSoundNameFile[];
}

static inline MessageSound *__fastcall allocateMessageSound() {
    MessageSound *sound = static_cast<MessageSound *>(Game_Allocate(sizeof(MessageSound)));
    if (!sound)
        return 0;

    Sound_ResetState(&sound->sound);
    sound->next = 0;
    return sound;
}

static inline void __fastcall setQueueSound(MessageDefinition *message, unsigned char enabled) {
    if (!message)
        DR_ASSERT_FILE_AT(196, gamemsgAssertQueueFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c", gamemsgAssertQueueCondition, "msg");
    message->queueSound = enabled;
}

// Retail RVA 0x62b40 (204 B, Gamemsg.c, queue provisional_sub_62b40).
extern "C" unsigned __fastcall Gamemsg_AppendSound(MessageDefinition *message, const char *soundName) {
    if (!message)
        DR_ASSERT_FILE_AT(247, gamemsgAssertSoundMessageFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c", gamemsgAssertSoundMessageCondition, "msg");
    if (!soundName)
        DR_ASSERT_FILE_AT(248, gamemsgAssertSoundNameFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c", gamemsgAssertSoundNameCondition, "fname");
    if (!soundName[0])
        return 0;

    MessageSound *sound = allocateMessageSound();
    if (!sound)
        return 0;

    Sound_CreateEffect(&sound->sound, soundName, 80);
    MessageSound *tail = message->sounds;
    if (tail) {
        setQueueSound(message, 1);
        while (tail->next)
            tail = tail->next;
    }
    if (tail)
        tail->next = sound;
    else
        message->sounds = sound;
    return 1;
}
