#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x62830, 0x62883) (83 bytes).
// Queue alias: provisional_sub_62830 (Gamemsg.c message definitions teardown).

#include <stddef.h>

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
    unsigned lastPlayedTime;
    MessageDefinition *next;
};

DR_I386_SIZE_CHECK(MessageSoundNextCheck, offsetof(MessageSound, next) == 0x10);
DR_I386_SIZE_CHECK(MessageDefSoundsCheck, offsetof(MessageDefinition, sounds) == 0x44);
DR_I386_SIZE_CHECK(MessageDefNextCheck, offsetof(MessageDefinition, next) == 0x160);

} // namespace

extern "C" {
void __fastcall Game_FreeSlot(void *slotAddress);
extern MessageDefinition *g_gamemsgDefinitions;
}

extern "C" void Gamemsg_FreeDefinitions(void) {
    MessageDefinition *nextDef = g_gamemsgDefinitions;
    g_gamemsgDefinitions = 0;

    while (nextDef != 0) {
        MessageDefinition *currentDef = nextDef;
        nextDef = nextDef->next;

        MessageSound *nextSound = currentDef->sounds;
        while (nextSound != 0) {
            MessageSound *currentSound = nextSound;
            nextSound = nextSound->next;
            Game_FreeSlot(&currentSound);
        }

        Game_FreeSlot(&currentDef);
    }
}
