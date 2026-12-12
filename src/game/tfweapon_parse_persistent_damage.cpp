// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5d1f0, 0x5d372) (386 bytes).
// Provisional symbol: provisional_sub_5d1f0 (Tfparse PersistentDamage parser in Tfweapon.c).
// Called from weapon definition parser at RVA 0x5e6b9 (inside 0x5d520) after matching
// "PersistentDamage" with keywordRead=1.

#include "retail_strings.h"
#include "text_reader.h"

// Local view of WeaponDefinition with persistent-damage fields at +0xa8..+0xbf.
// Promote these fields into struct WeaponDefinition (include/part_type.h) during integration.
struct PersistentDamageWeaponDefinition {
    unsigned char unknown00[0xc0];
    unsigned char hasPersistentDamage;
    unsigned char paddingA9[3];
    int persistentDamageTimes;
    int persistentDamageRate;
    int persistentDamageOffenseClass;
    int persistentDamageWeaponStrength;
    int persistentDamageAreaEffect;
};

extern "C" {
extern const char g_tfweaponPersistentDamageKeyword[]; // RVA 0x1dfa5c: "PersistentDamage"
extern const char g_tfweaponTimesToken[];              // RVA 0x1dfa70: "_Times_"
extern const char g_tfweaponRateToken[];               // RVA 0x1dfa78: "_Rate_"
extern const char g_tfweaponOffenseClassToken[];       // RVA 0x1dfa80: "_OffenseClass_"
extern const char g_tfweaponWeaponStrengthToken[];     // RVA 0x1dfa90: "_WeaponStrength_"
extern const char g_tfweaponAreaEffectToken[];         // RVA 0x1dfaa4: "_AreaEffect_"

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int bufferSize);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *found);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

int __fastcall Damage_ParseOffenseCode(const char *code);  // RVA 0x57a20
int __fastcall provisional_Damage_0576f0(int offenseCode); // RVA 0x576f0

unsigned __fastcall Tfweapon_ParsePersistentDamage(
    TextReader *reader,
    int keywordRead,
    PersistentDamageWeaponDefinition *weapon)
{
    int areaEffect;
    int weaponStrength;
    int rate;
    int times;
    char token[64];
    int offenseClass;

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(g_tfweaponPersistentDamageKeyword, "PersistentDamage"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &times)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponTimesToken, "_Times_"), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &rate)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponRateToken, "_Rate_"), token);
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponOffenseClassToken, "_OffenseClass_"), token);
        return 0;
    }

    offenseClass = provisional_Damage_0576f0(Damage_ParseOffenseCode(token));

    if (!Tfparse_ReadIntegerToken(reader, token, &weaponStrength)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponWeaponStrengthToken, "_WeaponStrength_"), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &areaEffect)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponAreaEffectToken, "_AreaEffect_"), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->hasPersistentDamage = 1;
    weapon->persistentDamageTimes = times;
    weapon->persistentDamageRate = rate;
    weapon->persistentDamageOffenseClass = offenseClass;
    weapon->persistentDamageWeaponStrength = weaponStrength;
    weapon->persistentDamageAreaEffect = areaEffect;
    return 1;
}
}
