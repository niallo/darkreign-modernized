#include <string.h>
// GOG 2.1.0.46 DKREIGN.EXE: provisional names and minimal observed layout.
// ECX context and EDX selector plus one callee-popped argument are supported
// by the five recorded callers. Context's original type remains unknown.
struct Context;
struct List;
struct State;
struct ConditionTable {
    List *states;
    int observed_04;
    int observed_08;
    int value;
    char *description;
};
extern "C" {
int __fastcall Tfparse_ExpectOpenParen(Context *);
int __fastcall Tfparse_ReadIntegerToken(Context *, char *, int *);
void __fastcall Tfparse_ReportExpected(Context *, const char *, char *);
int __fastcall Tfparse_ExpectCloseParen(Context *);
void *__fastcall Game_Allocate(unsigned);
void __fastcall StreamState_Reset(ConditionTable *);
int __fastcall Tfparse_ExpectOpenBrace(Context *);
int __fastcall Tfparse_ReadToken(Context *, char *, int);
int __fastcall Tfparse_ReadStringToken(Context *, char *, int);
char *__fastcall Game_DuplicateString(char *);
State *__fastcall provisional_Tfendcnd_c_routine_at_0x9be50(Context *, int);
List *__fastcall GLL_Create();
void __fastcall GLL_Insert(List *, State *);
void __fastcall Game_Assert(int, const char *, const char *);
void __cdecl Tfparse_ReportError(Context *, const char *, ...);
extern ConditionTable *g_endcondTeamStates[];
extern ConditionTable *g_endcondWinConditions[];
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char data_1f4314[], data_1f4318[], data_1f4340[], data_1f4348[], data_1f4354[];
extern const char data_1f4378[12], data_1f4384[16], data_1f43e0[2];
extern const char data_1f4294[], data_1f42ac[], data_1f42fc[], data_1f42d4[];
extern const char data_1f43bc[], data_1f4394[], data_1f43cc[], data_1f43e4[], data_1f440c[];
}
static __inline char *readDescription(Context *context, ConditionTable *table) {
    char text[64];
    if (table->description)
        Game_Assert(2217, data_1f42ac, data_1f4294);
    if (!Tfparse_ExpectOpenParen(context) || !Tfparse_ReadStringToken(context, text, 64) || !Tfparse_ExpectCloseParen(context)) {
        g_tfparseErrorFile = data_1f42d4;
        g_tfparseErrorLine = 2226;
        Tfparse_ReportError(context, data_1f42fc);
    }
    return Game_DuplicateString(text);
}
extern "C" int __fastcall provisional_Tfendcnd_c_routine_at_0x9c750(Context *context, int selector, int player) {
    char token[64];
    int value;
    if (!Tfparse_ExpectOpenParen(context)) return 0;
    if (!selector) {
        if (!Tfparse_ReadIntegerToken(context, token, &value)) {
            Tfparse_ReportExpected(context, data_1f4314, token);
            return 0;
        }
    } else value = 0;
    if (!Tfparse_ExpectCloseParen(context)) return 0;
    ConditionTable **slot = selector ? &g_endcondTeamStates[player] : &g_endcondWinConditions[player];
    if (*slot) {
        g_tfparseErrorFile = data_1f4318;
        g_tfparseErrorLine = 2272;
        Tfparse_ReportError(context, data_1f4354, selector ? data_1f4340 : data_1f4348);
    }
    *slot = (ConditionTable *)Game_Allocate(sizeof(ConditionTable));
    StreamState_Reset(*slot);
    ConditionTable *table = *slot;
    table->value = value;
    table->description = 0;
    if (!Tfparse_ExpectOpenBrace(context)) return 0;
    while (Tfparse_ReadToken(context, token, 64)) {
        if (!memcmp(token, data_1f4378, 12)) {
            table->description = readDescription(context, table);
        } else if (!memcmp(token, data_1f4384, 16)) {
            State *state = provisional_Tfendcnd_c_routine_at_0x9be50(context, player);
            if (state) {
                if (!table->states) table->states = GLL_Create();
                GLL_Insert(table->states, state);
            } else {
                g_tfparseErrorFile = data_1f4394;
                g_tfparseErrorLine = 2305;
                Tfparse_ReportError(context, data_1f43cc, data_1f43bc);
            }
        } else if (!memcmp(token, data_1f43e0, 2)) break;
        else {
            g_tfparseErrorFile = data_1f43e4;
            g_tfparseErrorLine = 2314;
            Tfparse_ReportError(context, data_1f440c, token);
        }
    }
    return 1;
}
