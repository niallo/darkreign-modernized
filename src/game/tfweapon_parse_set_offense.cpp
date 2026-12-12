// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5ce50, 0x5cf58) (264 bytes).
// Queue alias: @tfweapon_offense_5ce50@12 (Tfparse SetOffense parser in Tfweapon.c).
// Called from Tfweapon_ParseWeaponDefinition (RVA 0x5d520) at RVA 0x5e195 after matching
// "SetOffense" with keywordRead=1.

#include "retail_strings.h"
#include "text_reader.h"

// Local view of WeaponDefinition with offense fields at +0x90..+0x9b.
// Promote offenseClass (+0x90) and areaEffect (+0x98) alongside damage/weaponStrength (+0x94)
// into struct WeaponDefinition (include/part_type.h) during integration.
struct OffenseWeaponDefinition {
    unsigned char unknown00[0xa8];
    int offenseClass;   // +0x90: resolved offense index via Damage_ParseOffenseCode + lookup
    int weaponStrength; // +0x94: weapon strength / damage integer
    int areaEffect;     // +0x98: area-of-effect radius/value integer
};

extern "C" {
extern const char g_tfweaponSetOffenseKeyword[];             // RVA 0x1df98c: "SetOffense"
extern const char g_tfweaponSetOffenseEmptyExpected[];       // RVA 0x1df998: ""
extern const char g_tfweaponSetOffenseWeaponStrengthToken[]; // RVA 0x1df99c: "_WeaponStrength_"
extern const char g_tfweaponSetOffenseAreaEffectToken[];     // RVA 0x1df9b0: "_AreaEffect_"

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int bufferSize);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *found);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

int __fastcall Damage_ParseOffenseCode(const char *code);  // RVA 0x57a20
int __fastcall provisional_Damage_0576f0(int offenseCode); // RVA 0x576f0

unsigned __fastcall Tfweapon_ParseSetOffense(
    TextReader *reader,
    int keywordRead,
    OffenseWeaponDefinition *weapon)
{
    int areaEffect;
    int weaponStrength;
    char token[64];
    int offenseClass;

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(g_tfweaponSetOffenseKeyword, "SetOffense"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponSetOffenseEmptyExpected, ""), token);
        return 0;
    }

    offenseClass = provisional_Damage_0576f0(Damage_ParseOffenseCode(token));

    if (!Tfparse_ReadIntegerToken(reader, token, &weaponStrength)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponSetOffenseWeaponStrengthToken, "_WeaponStrength_"), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &areaEffect)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponSetOffenseAreaEffectToken, "_AreaEffect_"), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->offenseClass = offenseClass;
    weapon->weaponStrength = weaponStrength;
    weapon->areaEffect = areaEffect;
    return 1;
}
}
