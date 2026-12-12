// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5cbb0, 0x5ccae) (254 bytes).
// Queue alias: provisional_sub_5cbb0 (Tfparse SetSmokeExplosion parser in Tfweapon.c).
// Source path evidence: D:\Dev\Projects\DarkReign\Tfweapon.c (RVA 0x1df6e4, line 303).

#include "explosion.h"
#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

// Local view of WeaponDefinition with smoke-explosion fields at +0x80..+0x87.
// Promote these fields into struct WeaponDefinition (include/part_type.h) during integration.
struct SmokeExplosionWeaponDefinition {
    unsigned char unknown00[0x88];
    int smokeExplosionInterval;       // +0x80: integer argument
    ExplosionType *smokeExplosion;    // +0x84: resolved ExplosionType*
};

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int capacity);
ExplosionType *__fastcall ExplosionType_Find(const char *name);

extern char text_1df954[];                // RVA 0x1df954: "SetSmokeExplosion"
extern char text_1df968[];                // RVA 0x1df968: ""
extern char text_1df6e0[];                // RVA 0x1df6e0: ""
extern char retail_source_path_001df6e4[]; // RVA 0x1df6e4: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern char text_1df70c[];                // RVA 0x1df70c: "Explosion type \"%s\" not previously defined\n"
}

static inline ExplosionType *__fastcall FindSmokeExplosionType(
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

extern "C" unsigned __fastcall Tfweapon_ParseSmokeExplosion(
    TextReader *reader,
    int keywordRead,
    SmokeExplosionWeaponDefinition *weapon) {
    char token[64];
    int interval;

    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df954, "SetSmokeExplosion"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &interval)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df968, ""), token);
        return 0;
    }

    ExplosionType *explosion = FindSmokeExplosionType(reader, token, sizeof(token));
    if (!explosion) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->smokeExplosionInterval = interval;
    weapon->smokeExplosion = explosion;
    return 1;
}
