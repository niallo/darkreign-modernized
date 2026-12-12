// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x5eb90,0x5ed64).
// Independent reconstruction. Names and scalar parameter meanings are provisional.
// Caller RVA 0x5ee7f supplies reader in ECX, consumed in EDX, type on stack.
#include "text_reader.h"
#include "tfparse.h"
#include "game_report.h"
struct ExplosionType;
struct AnimType;
extern "C" {
extern char text_1e0760[], text_1e0770[], text_1e0780[], text_1e0784[];
extern char text_1e0788[], text_1e078c[], text_1e0790[], text_1e07b8[];
extern char text_1e07e4[], text_1e080c[];
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
int __fastcall Tfweapon_ParseRenderType(TextReader *, char *, int, int *);
AnimType *__fastcall AnimType_Find(const char *);
int __fastcall ExplosionType_AddAnimation(ExplosionType *, int, int, int, AnimType *, int);
}
extern "C" int __fastcall provisional_sub_5eb90(TextReader *reader, int consumed, ExplosionType *type) {
    int start, lower, upper, state;
    char token[64], name[64];
    if (!consumed && !Tfparse_ExpectToken(reader, text_1e0760, token)) {
        if (!reader->atEnd) Tfparse_ReportExpected(reader, text_1e0770, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &start)) {
        Tfparse_ReportExpected(reader, text_1e0780, token); return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &lower)) {
        Tfparse_ReportExpected(reader, text_1e0784, token); return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &upper)) {
        Tfparse_ReportExpected(reader, text_1e0788, token); return 0;
    }
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, text_1e078c, name); return 0;
    }
    if (!Tfweapon_ParseRenderType(reader, token, sizeof(token), &state)) return 0;
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    AnimType *animation = AnimType_Find(name);
    if (!animation) {
        g_reportFile = text_1e0790; g_reportLine = 0x613;
        Game_Report(1, text_1e07b8, name); return 0;
    }
    if (!ExplosionType_AddAnimation(type, start, lower, upper, animation, state)) {
        g_reportFile = text_1e07e4; g_reportLine = 0x61a;
        Game_Report(1, text_1e080c, type); return 0;
    }
    return 1;
}
