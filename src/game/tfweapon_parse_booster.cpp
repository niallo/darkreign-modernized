// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c0f0, 0x5c202) (274 bytes).
// Queue alias: @tfweapon_booster_5c0f0@12 (Tfparse SetBooster parser in Tfweapon.c).
// Called from Tfweapon_ParseWeaponDefinition (RVA 0x5d520) at RVA 0x5e549 after matching
// "SetBooster" with keywordRead=1.

#include "retail_strings.h"
#include "text_reader.h"
#include "tfparse.h"

// Local view of WeaponDefinition with booster fields at +0xc0..+0xcd.
// Promote these fields into struct WeaponDefinition (include/part_type.h) during integration.
struct BoosterWeaponDefinition {
    unsigned char unknown00[0xd8];
    int boosterRange;          // +0xc0: second integer argument
    int boosterScaleFixed;     // +0xc4: third (double) argument scaled by 256.0 (8.8 fixed-point)
    int boosterDuration;       // +0xc8: first integer argument
    unsigned char boosterFlag; // +0xcc: fourth integer argument truncated to byte
    unsigned char hasBooster;  // +0xcd: set to 1 when SetBooster is parsed
};

extern "C" {
extern const char g_tfweaponSetBoosterKeyword[];  // RVA 0x1df738: "SetBooster"
extern const char g_tfweaponSetBoosterExpected[]; // RVA 0x1df744: "SetBooster"
extern const double g_tfweaponBoosterScale;       // RVA 0x1b2288: IEEE-754 double 256.0

unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
unsigned __fastcall Tfparse_ReadDoubleToken(TextReader *reader, char *tokenBuffer, double *outValue);

unsigned __fastcall Tfweapon_ParseBooster(
    TextReader *reader,
    int keywordRead,
    BoosterWeaponDefinition *weapon)
{
    int range;
    int duration;
    int flag;
    double scale;
    char token[64];

    if (!keywordRead) {
        if (!Tfparse_ExpectToken(
                reader,
                DR_STR(g_tfweaponSetBoosterKeyword, "SetBooster"),
                token)) {
            Tfparse_ReportExpected(
                reader,
                DR_STR(g_tfweaponSetBoosterExpected, "SetBooster"),
                token);
            return 0;
        }
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &duration)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &range)) {
        return 0;
    }

    if (!Tfparse_ReadDoubleToken(reader, token, &scale)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &flag)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->boosterFlag = static_cast<unsigned char>(flag);
    weapon->boosterDuration = duration;
    weapon->hasBooster = 1;
    weapon->boosterRange = range;
    weapon->boosterScaleFixed = static_cast<int>(scale * g_tfweaponBoosterScale);
    return 1;
}
}
