#include "game_report.h"
#include "retail_strings.h"

// Retail RVA 0x62910 (233 bytes, [0x62910, 0x629f9)), provisional_sub_62910.
// Source: D:\Dev\Projects\DarkReign\Gamemsg.c (lines 151-166).
// Allocates, initializes, links into g_gamemsgDefinitions, and names a new
// game message definition.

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

} // namespace

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);

extern MessageDefinition *g_gamemsgDefinitions;
extern const char gamemsgAssertNameCondition[];
extern const char gamemsgAssertNameFile[];
extern const char gamemsgEmptyNameFile[];
extern const char gamemsgEmptyNameFormat[];
extern const char gamemsgAllocationFile[];
extern const char gamemsgAllocationFormat[];
extern const char gamemsgAssertCopyCondition[];
extern const char gamemsgAssertCopyFile[];
}

static inline MessageDefinition *__fastcall allocateDefinition() {
    MessageDefinition *message = static_cast<MessageDefinition *>(Game_Allocate(sizeof(MessageDefinition)));
    if (!message)
        return 0;

    message->name[0] = '\0';
    message->timingMode = 0;
    message->sounds = 0;
    message->queueSound = 0;
    message->soundType = 0;
    message->useMultilingualString = 0;
    message->blip = 0;
    message->text[0] = '\0';
    message->delay = 0;
    message->lastPlayedTime = 0;
    message->next = g_gamemsgDefinitions;
    g_gamemsgDefinitions = message;
    return message;
}

extern "C" MessageDefinition *__fastcall Gamemsg_CreateDefinition(const char *msgsym) {
    // VC4.2 retains the address test across the allocation.
    if (!reinterpret_cast<unsigned long>(msgsym))
        DR_ASSERT_AT(151, gamemsgAssertNameFile, gamemsgAssertNameCondition, "msgsym");
    if (!msgsym[0]) {
        g_reportFile = DR_STR(gamemsgEmptyNameFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c");
        g_reportLine = 155;
        Game_Report(1, DR_STR(gamemsgEmptyNameFormat, "Null game message symbol name"));
        return 0;
    }

    MessageDefinition *message = allocateDefinition();
    if (!message) {
        g_reportFile = DR_STR(gamemsgAllocationFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c");
        g_reportLine = 161;
        Game_Report(1, DR_STR(gamemsgAllocationFormat, "AllocateNewMsg failed"));
        return 0;
    }

    if (!reinterpret_cast<unsigned long>(msgsym))
        DR_ASSERT_AT(166, gamemsgAssertCopyFile, gamemsgAssertCopyCondition, "msgsym");
    String_CopyBounded(message->name, msgsym, sizeof(message->name));
    return message;
}
