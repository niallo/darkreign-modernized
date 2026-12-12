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
char msgLoadTokenClose[] = "}";
char msgLoadTokenCreate[] = "CreateMsg";
char msgLoadMissingNameFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
char msgLoadMissingNameFormat[] = "Expected String";
char msgLoadUnknownFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
char msgLoadUnknownFormat[] = "Unknown function [%s] in %s";
char msgLoadBaseName[] = "gamemsg.txt";
char msgLoadBaseParseFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
char msgLoadBaseParseFormat[] = "Error parsing [%s]";
char msgLoadOpenFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
char msgLoadOpenFormat[] = "Game message file [%s]";
char msgLoadExtraName[] = "gamemsEx.txt";
char msgLoadExtraParseFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
char msgLoadExtraParseFormat[] = "Error parsing [%s]";
char msgLoadScenarioName[] = "gamemsg.txt";
char msgLoadScenarioParseFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
char msgLoadScenarioParseFormat[] = "Error parsing [%s]";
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

extern "C" void __fastcall provisional_sub_63ac0() {
    char path[260];
    Path_JoinParts(path, g_localDirectory, 0, 0, msgLoadBaseName, 0);
    TextReader *reader = Tfparse_OpenReader(path, 0);
    if (reader) {
        if (!readDefinitions(reader)) {
            g_errorFile = msgLoadBaseParseFile;
            g_errorLine = 779;
            Game_Error(2, msgLoadBaseParseFormat, path);
        }
        Tfparse_DestroyReader(reader);
    } else {
        g_errorFile = msgLoadOpenFile;
        g_errorLine = 786;
        Game_Error(0, msgLoadOpenFormat, path);
    }
    if (g_tacticsPostInitFlag) {
        Path_JoinParts(path, g_localDirectory, 0, 0, msgLoadExtraName, 0);
        reader = Tfparse_OpenReader(path, 0);
        if (reader) {
            if (!readDefinitions(reader)) {
                g_errorFile = msgLoadExtraParseFile;
                g_errorLine = 798;
                Game_Error(2, msgLoadExtraParseFormat, path);
            }
            Tfparse_DestroyReader(reader);
        }
    }
    Path_JoinParts(path, g_scenarioDirectory, 0, 0, msgLoadScenarioName, 0);
    reader = Tfparse_OpenReader(path, 0);
    if (reader) {
        if (!readDefinitions(reader)) {
            g_errorFile = msgLoadScenarioParseFile;
            g_errorLine = 810;
            Game_Error(2, msgLoadScenarioParseFormat, path);
        }
        Tfparse_DestroyReader(reader);
    }
}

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

MessageDefinition *g_gamemsgDefinitions = 0;
extern const char gamemsgAssertNameCondition[] = "msgsym";
extern const char gamemsgAssertNameFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgEmptyNameFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgEmptyNameFormat[] = "Null game message symbol name";
extern const char gamemsgAllocationFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAllocationFormat[] = "AllocateNewMsg failed";
extern const char gamemsgAssertCopyCondition[] = "msgsym";
extern const char gamemsgAssertCopyFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAssertIsSfxCondition[] = "msg";
extern const char gamemsgAssertIsSfxFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAssertTypeCondition[] = "msg";
extern const char gamemsgAssertTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAssertQueueCondition[] = "msg";
extern const char gamemsgAssertQueueFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAssertTimingCondition[] = "msg";
extern const char gamemsgAssertTimingFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAssertSoundMessageCondition[] = "msg";
extern const char gamemsgAssertSoundMessageFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgAssertSoundNameCondition[] = "fname";
extern const char gamemsgAssertSoundNameFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgCreateFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgCreateFormat[] = "Unable to create new gamemsg [%s]";
extern const char gamemsgTokenClose[] = "}";
extern const char gamemsgTokenSetSound[] = "SetSound";
extern const char gamemsgSoundReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgSoundReadFormat[] = "Expected String";
extern const char gamemsgSoundAddFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgSoundAddFormat[] = "Unable to add %s to %s";
extern const char gamemsgTokenIsSfx[] = "IsSfx";
extern const char gamemsgTokenSoundType[] = "SetSfxType";
extern const char gamemsgTypeReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgTypeReadFormat[] = "Expected String";
extern const char gamemsgTypeVoice[] = "VOICE";
extern const char gamemsgTypeSfx[] = "SFX";
extern const char gamemsgTypeLocalSfx[] = "LOCALSFX";
extern const char gamemsgTypeInvalidFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgTypeInvalidFormat[] = "Invalid sfx type : Expected VOICE, SFX, LOCALSFX";
extern const char gamemsgTokenQueueSound[] = "QueueSound";
extern const char gamemsgTokenTimeLimit[] = "SetTimeLimit";
extern const char gamemsgTimingFirstReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgTimingFirstReadFormat[] = "Expected Integer";
extern const char gamemsgTokenTimeQuiet[] = "SetTimeQuiet";
extern const char gamemsgTimingSecondReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgTimingSecondReadFormat[] = "Expected Integer";
extern const char gamemsgTokenMultilingual[] = "GetMLString";
extern const char gamemsgTextSourceReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgTextSourceReadFormat[] = "Expected Integer";
extern const char gamemsgTokenCreateBlip[] = "CreateBlip";
extern const char gamemsgBlipReadFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgBlipReadFormat[] = "Expected String";
extern const char gamemsgBlipKind[] = "CIRCLE";
extern const char gamemsgBlipKindInvalidFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgBlipKindInvalidFormat[] = "Invalid blip form : Expected CIRCLE";
extern const char gamemsgUnknownTokenFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char gamemsgUnknownTokenFormat[] = "Unknown String [%s] in CreateMsg(%s)";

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

extern "C" unsigned __fastcall Gamemsg_ReadDefinition(TextReader *reader, const char *name) {
    char token[64];
    char soundName[64];
    char typeName[64];
    char blipKind[64];
    int multilingual;
    int timeQuiet;
    int timeLimit;

    MessageDefinition *message = createDefinition(name);
    if (!message) {
        g_reportFile = gamemsgCreateFile;
        g_reportLine = 361;
        Game_Report(1, gamemsgCreateFormat, name);
        return 0;
    }
    if (!Tfparse_ExpectOpenBrace(reader))
        return 0;

    while (Tfparse_ReadToken(reader, token, sizeof(token)) &&
           memcmp(token, gamemsgTokenClose, sizeof(gamemsgTokenClose))) {
        if (!memcmp(token, gamemsgTokenSetSound, sizeof(gamemsgTokenSetSound))) {
            if (!Tfparse_ReadString(reader, soundName, sizeof(soundName))) {
                g_errorFile = gamemsgSoundReadFile;
                g_errorLine = 374;
                Game_Error(2, gamemsgSoundReadFormat);
                return 0;
            }
            if (!appendSound(message, soundName)) {
                g_reportFile = gamemsgSoundAddFile;
                g_reportLine = 376;
                Game_Report(2, gamemsgSoundAddFormat, soundName, message->name);
            }
        } else if (!memcmp(token, gamemsgTokenIsSfx, sizeof(gamemsgTokenIsSfx))) {
            if (!Tfparse_ExpectOpenParen(reader))
                return 0;
            if (!Tfparse_ExpectCloseParen(reader))
                return 0;
            if (!message)
                Game_Assert(176, gamemsgAssertIsSfxFile, gamemsgAssertIsSfxCondition);
            message->soundType = 1;
        } else if (!memcmp(token, gamemsgTokenSoundType, sizeof(gamemsgTokenSoundType))) {
            if (!Tfparse_ReadString(reader, typeName, sizeof(typeName))) {
                g_errorFile = gamemsgTypeReadFile;
                g_errorLine = 388;
                Game_Error(2, gamemsgTypeReadFormat);
                return 0;
            }
            if (!memcmp(typeName, gamemsgTypeVoice, sizeof(gamemsgTypeVoice))) {
                if (!message)
                    Game_Assert(185, gamemsgAssertTypeFile, gamemsgAssertTypeCondition);
                message->soundType = 0;
            } else if (!memcmp(typeName, gamemsgTypeSfx, sizeof(gamemsgTypeSfx))) {
                if (!message)
                    Game_Assert(185, gamemsgAssertTypeFile, gamemsgAssertTypeCondition);
                message->soundType = 1;
            } else if (!memcmp(typeName, gamemsgTypeLocalSfx, sizeof(gamemsgTypeLocalSfx))) {
                if (!message)
                    Game_Assert(185, gamemsgAssertTypeFile, gamemsgAssertTypeCondition);
                message->soundType = 2;
            } else {
                g_reportFile = gamemsgTypeInvalidFile;
                g_reportLine = 399;
                Game_Report(1, gamemsgTypeInvalidFormat);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
        } else if (!memcmp(token, gamemsgTokenQueueSound, sizeof(gamemsgTokenQueueSound))) {
            if (!Tfparse_ExpectOpenParen(reader))
                return 0;
            if (!Tfparse_ExpectCloseParen(reader))
                return 0;
            setQueueSound(message, 1);
        } else if (!memcmp(token, gamemsgTokenTimeLimit, sizeof(gamemsgTokenTimeLimit))) {
            if (!Tfparse_ReadIntegerList(reader, &timeLimit, 1)) {
                g_errorFile = gamemsgTimingFirstReadFile;
                g_errorLine = 412;
                Game_Error(2, gamemsgTimingFirstReadFormat);
                return 0;
            }
            if (!message)
                Game_Assert(206, gamemsgAssertTimingFile, gamemsgAssertTimingCondition);
            message->timingMode = 1;
            const int delay = static_cast<int>(static_cast<unsigned>(timeLimit) * 1000);
            message->delay = delay > 0 ? delay : 0;
        } else if (!memcmp(token, gamemsgTokenTimeQuiet, sizeof(gamemsgTokenTimeQuiet))) {
            if (!Tfparse_ReadIntegerList(reader, &timeQuiet, 1)) {
                g_errorFile = gamemsgTimingSecondReadFile;
                g_errorLine = 418;
                Game_Error(2, gamemsgTimingSecondReadFormat);
                return 0;
            }
            if (!message)
                Game_Assert(206, gamemsgAssertTimingFile, gamemsgAssertTimingCondition);
            message->timingMode = 2;
            const int delay = static_cast<int>(static_cast<unsigned>(timeQuiet) * 1000);
            message->delay = delay > 0 ? delay : 0;
        } else if (!memcmp(token, gamemsgTokenMultilingual, sizeof(gamemsgTokenMultilingual))) {
            if (!Tfparse_ReadIntegerList(reader, &multilingual, 1)) {
                g_errorFile = gamemsgTextSourceReadFile;
                g_errorLine = 424;
                Game_Error(2, gamemsgTextSourceReadFormat);
                return 0;
            }
            provisional_sub_40dd0(message->name, message->text, sizeof(message->text), 1);
            message->useMultilingualString = multilingual != 0;
        } else if (!memcmp(token, gamemsgTokenCreateBlip, sizeof(gamemsgTokenCreateBlip))) {
            if (!Tfparse_ReadString(reader, blipKind, sizeof(blipKind))) {
                g_errorFile = gamemsgBlipReadFile;
                g_errorLine = 432;
                Game_Error(2, gamemsgBlipReadFormat);
                return 0;
            }
            if (memcmp(blipKind, gamemsgBlipKind, sizeof(gamemsgBlipKind))) {
                g_reportFile = gamemsgBlipKindInvalidFile;
                g_reportLine = 439;
                Game_Report(1, gamemsgBlipKindInvalidFormat);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
            if (!provisional_sub_62c10(reader, message, 0))
                return 0;
        } else {
            g_reportFile = gamemsgUnknownTokenFile;
            g_reportLine = 447;
            Game_Report(1, gamemsgUnknownTokenFormat, token, name);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
    }
    return 1;
}

extern "C" {
extern const char blipAssertCondition[] = "msg";
extern const char blipAssertFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipCreateFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipCreateFormat[] = "Unable to add new blip type (BF%d) for %s";
extern const char blipClose[] = "}";
extern const char blipRGB[] = "CircleRGB";
extern const char blipRGBFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipRGBFormat[] = "Expected Integer";
extern const char blipLife[] = "CircleLife";
extern const char blipLifeFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipLifeFormat[] = "Expected Integer";
extern const char blipSpeed[] = "CircleSpeed";
extern const char blipSpeedFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipSpeedFormat[] = "Expected Integer";
extern const char blipRepeats[] = "CircleRepeats";
extern const char blipRepeatsFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipRepeatsFormat[] = "Expected Integer";
extern const char blipUnknownFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipUnknownFormat[] = "Unknown CIRCLE function [%s] in CreateMsg(%s)";
extern const char blipFormFile[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
extern const char blipFormFormat[] = "Unknown blip form %d in %s";
MessageBlip * __fastcall provisional_sub_55ae0(int);
void __fastcall setBlipRGB(MessageBlip *, int, int, int);
void __fastcall setBlipLife(MessageBlip *, int);
void __fastcall provisional_sub_55c40(MessageBlip *, int);
void __fastcall provisional_blip_55c90(MessageBlip *, int);
}

extern "C" unsigned __fastcall provisional_sub_62c10(TextReader *reader, MessageDefinition *message, int mode) {
    char token[64];
    // The RGB argument buffer starts 24 bytes below life in the retail frame.
    // Only its first three integers are passed to the color setter.
    int rgb[6];
    int repeats;
    int speed;
    int life;

    if (!message)
        Game_Assert(290, blipAssertFile, blipAssertCondition);
    message->blip = provisional_sub_55ae0(mode);
    if (!message->blip) {
        g_reportFile = blipCreateFile;
        g_reportLine = 295;
        Game_Report(2, blipCreateFormat, mode, message->name);
        return 0;
    }
    if (!Tfparse_ExpectOpenBrace(reader))
        return 0;
    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (message->blip->form == 0) {
            if (!memcmp(token, blipClose, sizeof(blipClose)))
                break;
            if (!memcmp(token, blipRGB, sizeof(blipRGB))) {
                if (!Tfparse_ReadIntegerList(reader, rgb, 3)) {
                    g_errorFile = blipRGBFile;
                    g_errorLine = 310;
                    Game_Error(2, blipRGBFormat);
                    return 0;
                }
                setBlipRGB(message->blip, rgb[0], rgb[1], rgb[2]);
            } else if (!memcmp(token, blipLife, sizeof(blipLife))) {
                if (!Tfparse_ReadIntegerList(reader, &life, 1)) {
                    g_errorFile = blipLifeFile;
                    g_errorLine = 319;
                    Game_Error(2, blipLifeFormat);
                    return 0;
                }
                setBlipLife(message->blip, life);
            } else if (!memcmp(token, blipSpeed, sizeof(blipSpeed))) {
                if (!Tfparse_ReadIntegerList(reader, &speed, 1)) {
                    g_errorFile = blipSpeedFile;
                    g_errorLine = 324;
                    Game_Error(2, blipSpeedFormat);
                    return 0;
                }
                provisional_sub_55c40(message->blip, speed);
            } else if (!memcmp(token, blipRepeats, sizeof(blipRepeats))) {
                if (!Tfparse_ReadIntegerList(reader, &repeats, 1)) {
                    g_errorFile = blipRepeatsFile;
                    g_errorLine = 329;
                    Game_Error(2, blipRepeatsFormat);
                    return 0;
                }
                provisional_blip_55c90(message->blip, repeats);
            } else {
                g_errorFile = blipUnknownFile;
                g_errorLine = 333;
                Game_Error(2, blipUnknownFormat, token, message->name);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
        } else {
            g_errorFile = blipFormFile;
            g_errorLine = 341;
            Game_Error(2, blipFormFormat, message->blip->form, message->name);
            return 0;
        }
    }
    return 1;
}

extern "C" {
extern const char gamemsgDispatchCondition[] = "msg";
extern const char retail_source_path_001e244c[] = "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c";
int __fastcall provisional_sub_71b40();
unsigned char __fastcall Sound_HasDigital();
void __cdecl IgiMsg_Printf(const char *, ...);
struct MessageSoundQueue;
extern MessageSoundQueue g_messageSoundQueue;
void __fastcall Sound_EnqueueEffect(MessageSoundQueue *, SoundState *);
void __fastcall Sound_PlayOnChannel(MessageSoundQueue *, SoundState *);
void __fastcall Sound_PlayRecord(SoundState *, int);
void __fastcall IgiEvent_PlayPositionalSound(char *, int, int, int);
int __fastcall provisional_sub_55ce0(MessageBlip *, int, int);
}

extern "C" int __fastcall Gamemsg_Dispatch(MessageDefinition *message, const char *text, int x, int y) {
    int played = 0;
    if (!message)
        Game_Assert(502, retail_source_path_001e244c, gamemsgDispatchCondition);
    switch (message->timingMode) {
    case 1:
        if (int(message->delay + message->field15c) > provisional_sub_71b40())
            return 0;
        break;
    case 2:
        if (int(message->delay + message->field15c) > provisional_sub_71b40()) {
            message->field15c = provisional_sub_71b40();
            return 0;
        }
        break;
    }

    if (text) {
        IgiMsg_Printf(text);
        played = 1;
    } else if ((message->useMultilingualString || !message->sounds || !Sound_HasDigital()) && message->text[0]) {
        IgiMsg_Printf(message->text);
        played = 1;
    }

    MessageSound *sound = message->sounds;
    if (sound) {
        switch (message->soundType) {
        case 0:
            if (message->queueSound) {
                if (sound) {
                    do {
                        Sound_EnqueueEffect(&g_messageSoundQueue, &sound->sound);
                        sound = sound->next;
                    } while (sound);
                }
            } else {
                Sound_PlayOnChannel(&g_messageSoundQueue, &sound->sound);
            }
            played = 1;
            break;
        case 1:
            Sound_PlayRecord(&sound->sound, -1);
            played = 1;
            break;
        case 2:
            if (x != -1 && y != -1) {
                IgiEvent_PlayPositionalSound(reinterpret_cast<char *>(sound), x, y, -1);
                played = 1;
            }
            break;
        }
    }

    if (played && message->blip && x > 0 && y > 0 && provisional_sub_55ce0(message->blip, x, y))
        played = 1;
    message->field15c = provisional_sub_71b40();
    return played;
}
