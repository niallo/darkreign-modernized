// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5cae0, 0x5cba6) (198 bytes).
// Queue symbol: provisional_sub_5cae0 (Tfparse SetAnimation parser in Tfweapon.c).

#include "part_type.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
extern char text_1df944[];                // RVA 0x1df944: "SetAnimation"
extern char text_1df688[];                // RVA 0x1df688: ""
extern char retail_source_path_001df68c[]; // RVA 0x1df68c: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern char text_1df6b4[];                // RVA 0x1df6b4: "Animation type \"%s\" not previously defined"

extern const char *g_reportFile; // RVA 0x327608
extern int g_reportLine;         // RVA 0x32772c

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int bufferSize);
AnimType *__fastcall AnimType_Find(const char *name);
void __cdecl Game_Report(int level, const char *format, ...);

static inline AnimType *Tfweapon_ReadAnimation(TextReader *reader, char *token, int tokenSize)
{
    AnimType *animation;

    if (!Tfparse_ReadStringToken(reader, token, tokenSize)) {
        Tfparse_ReportExpected(
            reader, DR_STR(text_1df688, ""), token);
        return 0;
    }

    animation = AnimType_Find(token);
    if (!animation) {
        g_reportFile = DR_STR(retail_source_path_001df68c, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
        g_reportLine = 281;
        Game_Report(
            1,
            DR_STR(
                text_1df6b4,
                "Animation type \"%s\" not previously defined"),
            token);
        return 0;
    }

    return animation;
}

unsigned __fastcall Tfweapon_ParseSetAnimation(
    TextReader *reader,
    int keywordRead,
    WeaponDefinition *weapon)
{
    char token[64];
    AnimType *animation;

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(text_1df944, "SetAnimation"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    animation = Tfweapon_ReadAnimation(reader, token, sizeof(token));
    if (!animation) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->animation = animation;
    return 1;
}
}
