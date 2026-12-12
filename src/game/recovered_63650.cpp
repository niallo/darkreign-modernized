#include <string.h>
#include "game_report.h"
#include "game_error.h"
#include "tfparse.h"

extern "C" {
extern char g_localDirectory[260];
extern char g_scenarioDirectory[260];
extern int g_tacticsPostInitFlag;
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
TextReader *__fastcall Tfparse_OpenReader(const char *, int);
void __fastcall Tfparse_DestroyReader(TextReader *);
unsigned __fastcall Tfparse_ReadToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadString(TextReader *, char *, int);
unsigned __fastcall Gamemsg_ReadDefinition(TextReader *, const char *);
void __fastcall provisional_Tfparse_04a2b0(TextReader *);
extern char msgLoadTokenClose[2];
extern char msgLoadTokenCreate[10];
extern char msgLoadMissingNameFile[36];
extern char msgLoadMissingNameFormat[16];
extern char msgLoadUnknownFile[36];
extern char msgLoadUnknownFormat[28];
extern char msgLoadBaseName[12];
extern char msgLoadBaseParseFile[36];
extern char msgLoadBaseParseFormat[19];
extern char msgLoadOpenFile[36];
extern char msgLoadOpenFormat[23];
extern char msgLoadExtraName[13];
extern char msgLoadExtraParseFile[36];
extern char msgLoadExtraParseFormat[19];
extern char msgLoadScenarioName[12];
extern char msgLoadScenarioParseFile[36];
extern char msgLoadScenarioParseFormat[19];
}

static inline int readDefinitions(TextReader *reader) {
    char token[64];
    while (Tfparse_ReadToken(reader, token, sizeof(token)) &&
           memcmp(token, msgLoadTokenClose, sizeof(msgLoadTokenClose))) {
        if (!memcmp(token, msgLoadTokenCreate, sizeof(msgLoadTokenCreate))) {
            if (!Tfparse_ReadString(reader, token, sizeof(token))) {
                g_errorFile = msgLoadMissingNameFile;
                g_errorLine = 472;
                Game_Error(2, msgLoadMissingNameFormat);
                return 0;
            }
            if (!Gamemsg_ReadDefinition(reader, token))
                return 0;
        } else {
            g_reportFile = msgLoadUnknownFile;
            g_reportLine = 478;
            Game_Report(1, msgLoadUnknownFormat, token, reader);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
    }
    return 1;
}

extern "C" void __fastcall provisional_sub_63ac0();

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
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
int __fastcall Tfparse_ReadIntegerList(TextReader *reader, int *values, int capacity);
void __fastcall Sound_ResetState(SoundState *sound);
void __fastcall Sound_CreateEffect(SoundState *sound, const char *name, int volume);
unsigned __fastcall provisional_sub_40dd0(const char *name, char *text, int capacity, int mode);
unsigned __fastcall provisional_sub_62c10(TextReader *reader, MessageDefinition *message, int mode);

extern MessageDefinition *g_gamemsgDefinitions;
extern const char gamemsgAssertNameCondition[7];
extern const char gamemsgAssertNameFile[36];
extern const char gamemsgEmptyNameFile[36];
extern const char gamemsgEmptyNameFormat[30];
extern const char gamemsgAllocationFile[36];
extern const char gamemsgAllocationFormat[22];
extern const char gamemsgAssertCopyCondition[7];
extern const char gamemsgAssertCopyFile[36];
extern const char gamemsgAssertIsSfxCondition[4];
extern const char gamemsgAssertIsSfxFile[36];
extern const char gamemsgAssertTypeCondition[4];
extern const char gamemsgAssertTypeFile[36];
extern const char gamemsgAssertQueueCondition[4];
extern const char gamemsgAssertQueueFile[36];
extern const char gamemsgAssertTimingCondition[4];
extern const char gamemsgAssertTimingFile[36];
extern const char gamemsgAssertSoundMessageCondition[4];
extern const char gamemsgAssertSoundMessageFile[36];
extern const char gamemsgAssertSoundNameCondition[6];
extern const char gamemsgAssertSoundNameFile[36];
extern const char gamemsgCreateFile[36];
extern const char gamemsgCreateFormat[34];
extern const char gamemsgTokenClose[2];
extern const char gamemsgTokenSetSound[9];
extern const char gamemsgSoundReadFile[36];
extern const char gamemsgSoundReadFormat[16];
extern const char gamemsgSoundAddFile[36];
extern const char gamemsgSoundAddFormat[23];
extern const char gamemsgTokenIsSfx[6];
extern const char gamemsgTokenSoundType[11];
extern const char gamemsgTypeReadFile[36];
extern const char gamemsgTypeReadFormat[16];
extern const char gamemsgTypeVoice[6];
extern const char gamemsgTypeSfx[4];
extern const char gamemsgTypeLocalSfx[9];
extern const char gamemsgTypeInvalidFile[36];
extern const char gamemsgTypeInvalidFormat[49];
extern const char gamemsgTokenQueueSound[11];
extern const char gamemsgTokenTimeLimit[13];
extern const char gamemsgTimingFirstReadFile[36];
extern const char gamemsgTimingFirstReadFormat[17];
extern const char gamemsgTokenTimeQuiet[13];
extern const char gamemsgTimingSecondReadFile[36];
extern const char gamemsgTimingSecondReadFormat[17];
extern const char gamemsgTokenMultilingual[12];
extern const char gamemsgTextSourceReadFile[36];
extern const char gamemsgTextSourceReadFormat[17];
extern const char gamemsgTokenCreateBlip[11];
extern const char gamemsgBlipReadFile[36];
extern const char gamemsgBlipReadFormat[16];
extern const char gamemsgBlipKind[7];
extern const char gamemsgBlipKindInvalidFile[36];
extern const char gamemsgBlipKindInvalidFormat[36];
extern const char gamemsgUnknownTokenFile[36];
extern const char gamemsgUnknownTokenFormat[37];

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
    message->field15c = 0;
    message->next = g_gamemsgDefinitions;
    g_gamemsgDefinitions = message;
    return message;
}

static inline MessageSound *__fastcall allocateMessageSound() {
    MessageSound *sound = static_cast<MessageSound *>(Game_Allocate(sizeof(MessageSound)));
    if (!sound)
        return 0;

    Sound_ResetState(&sound->sound);
    sound->next = 0;
    return sound;
}

static inline MessageDefinition *__fastcall createDefinition(const char *name) {
    // VC4.2 retains the address test across the allocation.
    if (!reinterpret_cast<unsigned long>(name))
        Game_Assert(151, gamemsgAssertNameFile, gamemsgAssertNameCondition);
    if (!name[0]) {
        g_reportFile = gamemsgEmptyNameFile;
        g_reportLine = 155;
        Game_Report(1, gamemsgEmptyNameFormat);
        return 0;
    }

    MessageDefinition *message = allocateDefinition();
    if (!message) {
        g_reportFile = gamemsgAllocationFile;
        g_reportLine = 161;
        Game_Report(1, gamemsgAllocationFormat);
        return 0;
    }

    if (!reinterpret_cast<unsigned long>(name))
        Game_Assert(166, gamemsgAssertCopyFile, gamemsgAssertCopyCondition);
    String_CopyBounded(message->name, name, sizeof(message->name));
    return message;
}

static inline void __fastcall setQueueSound(MessageDefinition *message, unsigned char enabled) {
    if (!message)
        Game_Assert(196, gamemsgAssertQueueFile, gamemsgAssertQueueCondition);
    message->queueSound = enabled;
}

static inline unsigned __fastcall appendSound(MessageDefinition *message, const char *soundName) {
    if (!message)
        Game_Assert(247, gamemsgAssertSoundMessageFile, gamemsgAssertSoundMessageCondition);
    // The retail inline expansion retains this assertion for a stack buffer.
    if (!reinterpret_cast<unsigned long>(soundName))
        Game_Assert(248, gamemsgAssertSoundNameFile, gamemsgAssertSoundNameCondition);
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

extern "C" unsigned __fastcall Gamemsg_ReadDefinition(TextReader *reader, const char *name);

extern "C" {
extern const char blipAssertCondition[4];
extern const char blipAssertFile[36];
extern const char blipCreateFile[36];
extern const char blipCreateFormat[42];
extern const char blipClose[2];
extern const char blipRGB[10];
extern const char blipRGBFile[36];
extern const char blipRGBFormat[17];
extern const char blipLife[11];
extern const char blipLifeFile[36];
extern const char blipLifeFormat[17];
extern const char blipSpeed[12];
extern const char blipSpeedFile[36];
extern const char blipSpeedFormat[17];
extern const char blipRepeats[14];
extern const char blipRepeatsFile[36];
extern const char blipRepeatsFormat[17];
extern const char blipUnknownFile[36];
extern const char blipUnknownFormat[46];
extern const char blipFormFile[36];
extern const char blipFormFormat[27];
MessageBlip * __fastcall provisional_sub_55ae0(int);
void __fastcall setBlipRGB(MessageBlip *, int, int, int);
void __fastcall setBlipLife(MessageBlip *, int);
void __fastcall provisional_sub_55c40(MessageBlip *, int);
void __fastcall provisional_blip_55c90(MessageBlip *, int);
}

extern "C" unsigned __fastcall provisional_sub_62c10(TextReader *reader, MessageDefinition *message, int mode);

extern "C" {
extern const char gamemsgDispatchCondition[4];
extern const char retail_source_path_001e244c[36];
int __fastcall provisional_sub_71b40();
unsigned char __fastcall Sound_HasDigital();
void __cdecl IgiMsg_Printf(const char *, ...);
struct MessageSoundQueue;
extern MessageSoundQueue g_messageSoundQueue;
void __fastcall Sound_EnqueueEffect(MessageSoundQueue *, SoundState *);
void __fastcall Sound_PlayOnChannel(MessageSoundQueue *, SoundState *);
void __fastcall Sound_PlayRecord(SoundState *, int);
void __fastcall playSound(char *, int, int, int);
int __fastcall provisional_sub_55ce0(MessageBlip *, int, int);
}

extern "C" int __fastcall Gamemsg_Dispatch(MessageDefinition *message, const char *text, int x, int y);

// Provisional out-of-line token loop; original function name is unknown.
extern "C" int __fastcall provisional_sub_63650(TextReader *reader) {
    char token[64];
    while (Tfparse_ReadToken(reader, token, sizeof(token)) &&
           memcmp(token, msgLoadTokenClose, sizeof(msgLoadTokenClose))) {
        if (!memcmp(token, msgLoadTokenCreate, sizeof(msgLoadTokenCreate))) {
            if (!Tfparse_ReadString(reader, token, sizeof(token))) {
                g_errorFile = msgLoadMissingNameFile;
                g_errorLine = 472;
                Game_Error(2, msgLoadMissingNameFormat);
                return 0;
            }
            if (!Gamemsg_ReadDefinition(reader, token))
                return 0;
        } else {
            g_reportFile = msgLoadUnknownFile;
            g_reportLine = 478;
            Game_Report(1, msgLoadUnknownFormat, token, reader);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
    }
    return 1;
}
