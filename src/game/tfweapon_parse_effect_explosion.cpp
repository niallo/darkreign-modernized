// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5cd80, 0x5ce49) (201 bytes).
// Queue alias: provisional_sub_5cd80 (Tfparse SetHitExplosion parser for weapon->effect in Tfweapon.c).
// Source path evidence: D:\Dev\Projects\DarkReign\Tfweapon.c (RVA 0x1df6e4, line 303).

#include "explosion.h"
#include "game_report.h"
#include "part_type.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int capacity);
ExplosionType *__fastcall ExplosionType_Find(const char *name);

extern char text_1df97c[];                // RVA 0x1df97c: "SetHitExplosion"
extern char text_1df6e0[];                // RVA 0x1df6e0: ""
extern char retail_source_path_001df6e4[]; // RVA 0x1df6e4: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern char text_1df70c[];                // RVA 0x1df70c: "Explosion type \"%s\" not previously defined\n"
}

static inline ExplosionType *__fastcall FindEffectExplosionType(
    TextReader *reader, char *name, int capacity) {
    if (!Tfparse_ReadStringToken(reader, name, capacity)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df6e0, ""), name);
        return 0;
    }
    ExplosionType *result = ExplosionType_Find(name);
    if (!result) {
        g_reportFile = DR_STR(retail_source_path_001df6e4, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
        g_reportLine = 303;
        Game_Report(1, DR_STR(text_1df70c, "Explosion type \"%s\" not previously defined\n"), name);
        return 0;
    }
    return result;
}

extern "C" unsigned __fastcall Tfweapon_ParseEffectExplosion(
    TextReader *reader,
    int keywordRead,
    WeaponDefinition *weapon) {
    char token[64];

    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df97c, "SetHitExplosion"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    ExplosionType *explosion = FindEffectExplosionType(reader, token, sizeof(token));
    if (!explosion) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->effect = explosion;
    return 1;
}
