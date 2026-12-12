// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c720, 0x5c7d9) (185 bytes).
// Queue symbol: provisional_sub_5c720 (Tfparse SetDirectDamage parser in Tfweapon.c).

#include "retail_strings.h"
#include "text_reader.h"

// Local view of WeaponDefinition with direct-damage fields at +0x5c..+0x63.
// Both integer parameters are parsed by SetDirectDamage(int, int) and stored at
// +0x5c and +0x60 inside WeaponDefinition::unknown58 (include/part_type.h).
struct DirectDamageWeaponDefinition {
    unsigned char unknownPrefix[0x5c];
    int directDamageFirst;  // +0x5c
    int directDamageSecond; // +0x60
};

extern "C" {
extern const char text_1df890[];     // RVA 0x1df890: "SetDirectDamage" (legacy _text_1df890)
extern const char text_1df8a0[];  // RVA 0x1df8a0: "" (legacy _text_1df8a0)
extern const char text_1df8a4[]; // RVA 0x1df8a4: "" (legacy _text_1df8a4)

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *found);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

unsigned __fastcall Tfweapon_ParseSetDirectDamage(
    TextReader *reader,
    int keywordRead,
    DirectDamageWeaponDefinition *weapon)
{
    int directDamageSecond;
    int directDamageFirst;
    char token[64];

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(text_1df890, "SetDirectDamage"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &directDamageFirst)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(text_1df8a0, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &directDamageSecond)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(text_1df8a4, ""),
            token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->directDamageFirst = directDamageFirst;
    weapon->directDamageSecond = directDamageSecond;
    return 1;
}
}
