// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5d3e0, 0x5d517) (311 bytes).
// Queue symbol: @tfweapon_self_destruct_5d3e0@12 (SetSelfDestruct parser in Tfweapon.c).
// Called from weapon definition parser (RVA 0x5d520) after matching "SetSelfDestruct"
// with keywordRead=1.

#include "retail_strings.h"
#include "text_reader.h"

// Local view of WeaponDefinition with self-destruct fields at +0xd0..+0xe3.
// Promote these fields into struct WeaponDefinition (include/part_type.h) during integration.
struct SelfDestructWeaponDefinition {
    unsigned char unknown00[0xe8];
    unsigned char hasSelfDestruct;
    unsigned char paddingD1[3];
    int selfDestructMinHitpointPercent;
    int selfDestructMinOffensePercent;
    int selfDestructMaxHitpointPercent;
    int selfDestructMaxOffensePercent;
};

extern "C" {
extern const char g_tfweaponSetSelfDestructKeyword[];   // RVA 0x1dfac8: "SetSelfDestruct"
extern const char g_tfweaponMinHitpointPercentToken[];  // RVA 0x1dfad8: "_MinHitpointPercent_"
extern const char g_tfweaponMinOffensePercentToken[];   // RVA 0x1dfaf0: "_MinOffensePercent_"
extern const char g_tfweaponMaxHitpointPercentToken[];  // RVA 0x1dfb04: "_MaxHitpointPercent_"
extern const char g_tfweaponMaxOffensePercentToken[];   // RVA 0x1dfb1c: "_MaxOffensePercent_"

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *found);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

unsigned __fastcall Tfweapon_ParseSelfDestruct(
    TextReader *reader,
    int keywordRead,
    SelfDestructWeaponDefinition *weapon)
{
    int maxOffensePercent;
    int maxHitpointPercent;
    int minOffensePercent;
    int minHitpointPercent;
    char token[64];

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(g_tfweaponSetSelfDestructKeyword, "SetSelfDestruct"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &minHitpointPercent)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponMinHitpointPercentToken, "_MinHitpointPercent_"), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &minOffensePercent)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponMinOffensePercentToken, "_MinOffensePercent_"), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &maxHitpointPercent)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponMaxHitpointPercentToken, "_MaxHitpointPercent_"), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &maxOffensePercent)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponMaxOffensePercentToken, "_MaxOffensePercent_"), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->hasSelfDestruct = 1;
    weapon->selfDestructMinHitpointPercent = minHitpointPercent;
    weapon->selfDestructMinOffensePercent = minOffensePercent;
    weapon->selfDestructMaxHitpointPercent = maxHitpointPercent;
    weapon->selfDestructMaxOffensePercent = maxOffensePercent;
    return 1;
}
}
