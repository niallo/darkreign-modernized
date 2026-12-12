// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5d100, 0x5d1ed) (237 bytes).
// Queue alias: provisional_sub_5d100 (Tfparse CopyWeapon parser in Tfweapon.c).
// Source path evidence: D:\Dev\Projects\DarkReign\Tfweapon.c (RVA 0x1dfa0c, line 918).

#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

struct WeaponTypeRecord {
    char name[64];
    unsigned char body[0x104 - 0x40];
};

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int capacity);
WeaponTypeRecord *__fastcall WeaponType_Find(const char *name);
char *__fastcall String_CopyBounded(char *dst, const char *src, int capacity);

extern char text_1df9fc[];                // RVA 0x1df9fc: "CopyWeapon"
extern char text_1dfa08[];                // RVA 0x1dfa08: ""
extern char retail_source_path_001dfa0c[]; // RVA 0x1dfa0c: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern char text_1dfa34[];                // RVA 0x1dfa34: "Couldn't find weapon type with name %s"
}

extern "C" unsigned __fastcall Tfweapon_ParseCopyWeapon(
    TextReader *reader,
    int keywordRead,
    WeaponTypeRecord *weapon) {
    char token[64];

    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df9fc, "CopyWeapon"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, DR_STR(text_1dfa08, ""), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    WeaponTypeRecord *source = WeaponType_Find(token);
    if (!source) {
        g_reportFile = DR_STR(retail_source_path_001dfa0c, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
        g_reportLine = 918;
        Game_Report(1, DR_STR(text_1dfa34, "Couldn't find weapon type with name %s"), token);
        return 0;
    }

    String_CopyBounded(token, weapon->name, sizeof(token));
    *weapon = *source;
    String_CopyBounded(weapon->name, token, sizeof(token));
    return 1;
}
