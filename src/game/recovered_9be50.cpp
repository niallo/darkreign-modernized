#include "dr_types.h"
extern "C" const char tfendCloseToken_1f4254[2];
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x9be50.
// Names describe observed roles; original names and complete owner types are unknown.
// Error paths deliberately continue after diagnostics, including failed allocations
// and failed integer reads. This reproduces the retail pinned VC4.2 behavior;
// other compilers/profiles are separate verification targets.
#include <string.h>
struct TextReader;
struct ProvisionalActions {
    void *conditions, *regionPriorities, *flags;
    void *haveSpecial, *triggerSpecial, *releaseSpecial, *giveSpecial, *credits;
    void *messages;
    char aipFile[13];
    void *aipAuxiliary;
    char messageFile[13];
    void *alliance;
    int stopMessages;
};
struct ProvisionalCredits { int player, amount; };
extern "C" {
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall Tfparse_ExpectOpenParen(TextReader *);
int __fastcall Tfparse_ExpectCloseParen(TextReader *);
int __fastcall Tfparse_ExpectOpenBrace(TextReader *);
int __fastcall Tfparse_ReadToken(TextReader *, char *, int);
int __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
int __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
int __fastcall Tfparse_ReadFilename(TextReader *, char *, int);
void __cdecl Tfparse_ReportError(TextReader *, const char *, ...);
void __cdecl Game_Error(int, const char *, ...);
int __fastcall Ai_FindSpecialForces(int);
void *__fastcall Tfendcnd_ReadHaveSpecialForces(TextReader *);
void *__fastcall Tfendcnd_ReadTriggerSpecialForces(TextReader *);
void *__fastcall Tfendcnd_ParseGiveSpecialForces(TextReader *);
void *__fastcall Tfendcnd_ReadSetFlag(TextReader *, int);
void *__fastcall Tfendcnd_ReadAlliances(TextReader *);
void *__fastcall Tfendcnd_ReadRegion(TextReader *);
void *__fastcall Tfendcnd_ReadCondition(TextReader *);
void *__fastcall GLL_Create();
void __fastcall GLL_Insert(void *, void *);
extern const char provisional_data_1f2950[];
extern const char provisional_data_1f2978[];
extern const char provisional_data_1f29a0[];
extern const char provisional_data_1f29c8[];
extern const char provisional_data_1f2b0c[];
extern const char provisional_data_1f2b34[];
extern const char provisional_data_1f2b50[];
extern const char provisional_data_1f2b64[];
extern const char provisional_data_1f2c58[];
extern const char provisional_data_1f2c60[];
extern const char provisional_data_1f2c88[];
extern const char provisional_data_1f2cb0[];
extern const char provisional_data_1f2cc8[];
extern const char provisional_data_1f2cf0[];
extern const char provisional_data_1f3c78[];
extern const char provisional_data_1f3c8c[];
extern const char provisional_data_1f3cb4[];
extern const char provisional_data_1f3cc8[];
extern const char provisional_data_1f3cdc[];
extern const char provisional_data_1f3cf4[];
extern const char provisional_data_1f3d1c[];
extern const char provisional_data_1f3d34[];
extern const char provisional_data_1f3d48[];
extern const char provisional_data_1f3d60[];
extern const char provisional_data_1f3d88[];
extern const char provisional_data_1f3da0[];
extern const char provisional_data_1f3db4[];
extern const char provisional_data_1f3dc8[];
extern const char provisional_data_1f3df0[];
extern const char provisional_data_1f3e04[];
extern const char provisional_data_1f3e18[];
extern const char provisional_data_1f3e28[];
extern const char provisional_data_1f3e50[];
extern const char provisional_data_1f3e60[];
extern const char provisional_data_1f3e74[];
extern const char provisional_data_1f3e7c[];
extern const char provisional_data_1f3ea4[];
extern const char provisional_data_1f3eac[];
extern const char provisional_data_1f3ec0[];
extern const char provisional_data_1f3ed0[];
extern const char provisional_data_1f3ef8[];
extern const char provisional_data_1f3f08[];
extern const char provisional_data_1f3f1c[];
extern const char provisional_data_1f3f28[];
extern const char provisional_data_1f3f50[];
extern const char provisional_data_1f3f8c[];
extern const char provisional_data_1f3fb4[];
extern const char provisional_data_1f3fc0[];
extern const char provisional_data_1f3fd4[];
extern const char provisional_data_1f3fe4[];
extern const char provisional_data_1f400c[];
extern const char provisional_data_1f4048[];
extern const char provisional_data_1f4070[];
extern const char provisional_data_1f4088[];
extern const char provisional_data_1f40b0[];
extern const char provisional_data_1f40c8[];
extern const char provisional_data_1f40d8[];
extern const char provisional_data_1f4100[];
extern const char provisional_data_1f4110[];
extern const char provisional_data_1f4124[];
extern const char provisional_data_1f4130[];
extern const char provisional_data_1f4158[];
extern const char provisional_data_1f4170[];
extern const char provisional_data_1f4198[];
extern const char provisional_data_1f41b0[];
extern const char provisional_data_1f41c0[];
extern const char provisional_data_1f41e8[];
extern const char provisional_data_1f4200[];
extern const char provisional_data_1f4210[];
extern const char provisional_data_1f4238[];
extern const char provisional_data_1f4254[];
extern const char provisional_data_1f4258[];
extern const char provisional_data_1f4280[];
extern const char *g_errorFile;
extern int g_errorLine;
extern int g_tfparseErrorLine;
extern const char *g_tfparseErrorFile;
}
#define PARSE_NOTE(file,line) (g_tfparseErrorFile=(file), g_tfparseErrorLine=(line))
#define REPORT_NOTE(file,line) (g_errorFile=(file), g_errorLine=(line))
static inline void append(void *&list, void *item) {
    if (!list) list = GLL_Create();
    GLL_Insert(list, item);
}
static inline int read_release(TextReader *reader) {
    char token[64]; int player;
    if (!(Tfparse_ExpectOpenParen(reader) &&
          Tfparse_ReadIntegerToken(reader, token, &player) &&
          Tfparse_ExpectCloseParen(reader))) {
        REPORT_NOTE(provisional_data_1f2950,253);
        Game_Error(2,provisional_data_1f2978);
    }
    if (!Ai_FindSpecialForces(player)) {
        REPORT_NOTE(provisional_data_1f29a0,258);
        Game_Error(4,provisional_data_1f29c8,player);
    }
    return player;
}
static inline ProvisionalCredits *read_credits(TextReader *reader, int defaultPlayer) {
    char token[64]; int player, amount;
    if (!(Tfparse_ExpectOpenParen(reader) &&
          Tfparse_ReadIntegerToken(reader,token,&player) &&
          Tfparse_ReadIntegerToken(reader,token,&amount) &&
          Tfparse_ExpectCloseParen(reader))) {
        REPORT_NOTE(provisional_data_1f2b0c,328);
        Game_Error(2,provisional_data_1f2b34);
    }
    if (player < 0 || player > 9) player = defaultPlayer;
    ProvisionalCredits *item=(ProvisionalCredits *)Game_Allocate(sizeof(ProvisionalCredits));
    if (!item) Game_Assert(342,provisional_data_1f2b64,provisional_data_1f2b50);
    item->player=player; item->amount=amount;
    return item;
}
static inline char *read_message(TextReader *reader) {
    char *message=(char *)Game_Allocate(64);
    if (!message) Game_Assert(401,provisional_data_1f2c60,provisional_data_1f2c58);
    if (!Tfparse_ExpectOpenParen(reader)) {
        PARSE_NOTE(provisional_data_1f2c88,405);
        Tfparse_ReportError(reader,provisional_data_1f2cb0);
    }
    Tfparse_ReadStringToken(reader,message,64);
    if (!Tfparse_ExpectCloseParen(reader)) {
        PARSE_NOTE(provisional_data_1f2cc8,413);
        Tfparse_ReportError(reader,provisional_data_1f2cf0);
    }
    return message;
}
extern "C" ProvisionalActions *__fastcall provisional_Tfendcnd_c_routine_at_0x9be50(TextReader *reader, int defaultPlayer) {
    char token[64];
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    ProvisionalActions *actions=(ProvisionalActions *)Game_Allocate(sizeof(ProvisionalActions));
    memset(actions, 0, sizeof(ProvisionalActions));
    actions->haveSpecial=0; actions->triggerSpecial=0; actions->releaseSpecial=0;
    actions->giveSpecial=0; actions->credits=0;
    actions->flags=0; actions->regionPriorities=0; actions->conditions=0;
    actions->aipFile[0]=0; actions->aipAuxiliary=0; actions->messages=0;
    actions->messageFile[0]=0; actions->alliance=0; actions->stopMessages=0;
    if (!Tfparse_ExpectOpenBrace(reader)) return 0;
    while (Tfparse_ReadToken(reader,token,64)) {
        if (!memcmp(token,"HaveSpecialForces",sizeof("HaveSpecialForces"))) {
            void *item=Tfendcnd_ReadHaveSpecialForces(reader);
            if (item) append(actions->haveSpecial,item);
            else {
                PARSE_NOTE(provisional_data_1f3c8c,1972);
                Tfparse_ReportError(reader,provisional_data_1f3cc8,provisional_data_1f3cb4);
            }
        }
        else if (!memcmp(token,"TriggerSpecialForces",sizeof("TriggerSpecialForces"))) {
            void *item=Tfendcnd_ReadTriggerSpecialForces(reader);
            if (item) append(actions->triggerSpecial,item);
            else {
                PARSE_NOTE(provisional_data_1f3cf4,1991);
                Tfparse_ReportError(reader,provisional_data_1f3d34,provisional_data_1f3d1c);
            }
        }
        else if (!memcmp(token,"ReleaseSpecialForces",sizeof("ReleaseSpecialForces"))) {
            void *item=(void *)(dr_iptr)read_release(reader);
            if (item) append(actions->releaseSpecial,item);
            else {
                PARSE_NOTE(provisional_data_1f3d60,2010);
                Tfparse_ReportError(reader,provisional_data_1f3da0,provisional_data_1f3d88);
            }
        }
        else if (!memcmp(token,"GiveSpecialForces",sizeof("GiveSpecialForces"))) {
            void *item=Tfendcnd_ParseGiveSpecialForces(reader);
            if (item) append(actions->giveSpecial,item);
            else {
                PARSE_NOTE(provisional_data_1f3dc8,2028);
                Tfparse_ReportError(reader,provisional_data_1f3e04,provisional_data_1f3df0);
            }
        }
        else if (!memcmp(token,"BonusCredits",sizeof("BonusCredits"))) {
            void *item=read_credits(reader,defaultPlayer);
            if (item) append(actions->credits,item);
            else {
                PARSE_NOTE(provisional_data_1f3e28,2048);
                Tfparse_ReportError(reader,provisional_data_1f3e60,provisional_data_1f3e50);
            }
        }
        else if (!memcmp(token,"SetFlag",sizeof("SetFlag"))) {
            void *item=Tfendcnd_ReadSetFlag(reader,defaultPlayer);
            if (item) append(actions->flags,item);
            else {
                PARSE_NOTE(provisional_data_1f3e7c,2067);
                Tfparse_ReportError(reader,provisional_data_1f3eac,provisional_data_1f3ea4);
            }
        }
        else if (!memcmp(token,"TriggerMessage",sizeof("TriggerMessage"))) {
            void *item=read_message(reader);
            if (item) append(actions->messages,item);
            else {
                PARSE_NOTE(provisional_data_1f3ed0,2082);
                Tfparse_ReportError(reader,provisional_data_1f3f08,provisional_data_1f3ef8);
            }
        }
        else if (!memcmp(token,"SetAlliance",sizeof("SetAlliance"))) {
            if (actions->alliance) {
                PARSE_NOTE(provisional_data_1f3f28,2091);
                Tfparse_ReportError(reader,provisional_data_1f3f50);
            } else {
                actions->alliance=Tfendcnd_ReadAlliances(reader);
                if (!actions->alliance) {
                    PARSE_NOTE(provisional_data_1f3f8c,2096);
                    Tfparse_ReportError(reader,provisional_data_1f3fc0,provisional_data_1f3fb4);
                }
            }
        }
        else if (!memcmp(token,"StopMessages",sizeof("StopMessages"))) {
            if (actions->stopMessages) {
                PARSE_NOTE(provisional_data_1f3fe4,2106);
                Tfparse_ReportError(reader,provisional_data_1f400c);
            } else {
                actions->stopMessages=1;
                if (!Tfparse_ExpectOpenParen(reader)) {
                    PARSE_NOTE(provisional_data_1f4048,2114);
                    Tfparse_ReportError(reader,provisional_data_1f4070);
                }
                if (!Tfparse_ExpectCloseParen(reader)) {
                    PARSE_NOTE(provisional_data_1f4088,2119);
                    Tfparse_ReportError(reader,provisional_data_1f40b0);
                }
            }
        }
        else if (!memcmp(token,"AdjustRegionPri",sizeof("AdjustRegionPri"))) {
            void *item=Tfendcnd_ReadRegion(reader);
            if (item) append(actions->regionPriorities,item);
            else {
                PARSE_NOTE(provisional_data_1f40d8,2139);
                Tfparse_ReportError(reader,provisional_data_1f4110,provisional_data_1f4100);
            }
        }
        else if (!memcmp(token,"SetAIPFile",sizeof("SetAIPFile"))) {
            if (!Tfparse_ExpectOpenParen(reader)) {
                PARSE_NOTE(provisional_data_1f4130,2148);
                Tfparse_ReportError(reader,provisional_data_1f4158);
            }
            Tfparse_ReadFilename(reader,actions->aipFile,13);
            if (!Tfparse_ExpectCloseParen(reader)) {
                PARSE_NOTE(provisional_data_1f4170,2154);
                Tfparse_ReportError(reader,provisional_data_1f4198);
            }
        }
        else if (!memcmp(token,"SetMessageFile",sizeof("SetMessageFile"))) {
            if (!(Tfparse_ExpectOpenParen(reader) &&
                  Tfparse_ReadFilename(reader,actions->messageFile,13) &&
                  Tfparse_ExpectCloseParen(reader))) {
                PARSE_NOTE(provisional_data_1f41c0,2169);
                Tfparse_ReportError(reader,provisional_data_1f41e8);
            }
        }
        else if (!memcmp(token,"DefineCondition",sizeof("DefineCondition"))) {
            void *item=Tfendcnd_ReadCondition(reader);
            if (item) append(actions->conditions,item);
            else {
                PARSE_NOTE(provisional_data_1f4210,2188);
                Tfparse_ReportError(reader,provisional_data_1f4238);
            }
        }
        else if (!memcmp(token,tfendCloseToken_1f4254,2)) break;
        else {
            PARSE_NOTE(provisional_data_1f4258,2200);
            Tfparse_ReportError(reader,provisional_data_1f4280,token);
        }
    }
    return actions;
}
