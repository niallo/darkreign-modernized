// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c5b0, 0x5c718) (360 bytes).
// Queue symbol: @tfweapon_attributes_5c5b0@12 (Tfparse SetAttributes parser in Tfweapon.c).
// Called from weapon definition parser at RVA 0x5d7eb (inside 0x5d520) after matching
// "SetAttributes" with keywordRead=1.

#include "retail_strings.h"
#include "text_reader.h"

// Local view of WeaponDefinition with attribute fields at +0x44..+0x5b.
// Offsets +0x44 (range), +0x48 (maxRangeTiles), +0x4c (minRangeTiles) and
// +0x54 (firingInterval) are corroborated by include/part_type.h and
// src/weapon_check_shot.cpp; +0x50 and +0x58 remain provisional integer attributes.
struct WeaponAttributesDefinition {
    unsigned char unknownPrefix[0x44];
    float range;
    int maxRangeTiles;
    int minRangeTiles;
    int attributeThree;
    int firingInterval;
    int attributeFive;
};

extern "C" {
extern const char g_tfweaponSetAttributesKeyword[];   // RVA 0x1df86c: "SetAttributes"
extern const char g_tfweaponMinRangeExpected[];       // RVA 0x1df87c: ""
extern const char g_tfweaponMaxRangeExpected[];       // RVA 0x1df880: ""
extern const char g_tfweaponAttributeThreeExpected[]; // RVA 0x1df884: ""
extern const char g_tfweaponFiringIntervalExpected[]; // RVA 0x1df888: ""
extern const char g_tfweaponAttributeFiveExpected[];  // RVA 0x1df88c: ""
extern const double g_tfweaponRangeHalfTileOffset;    // RVA 0x1b2298 (.rdata): 0.5
extern const float g_tfweaponRangePixelsPerTile;      // RVA 0x1b22a0 (.rdata): 24.0f

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *found);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

unsigned __fastcall Tfweapon_ParseSetAttributes(
    TextReader *reader,
    int keywordRead,
    WeaponAttributesDefinition *weapon)
{
    int maxRangeTiles;
    int attributeFive;
    int firingInterval;
    int attributeThree;
    int minRangeTiles;
    char token[64];

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(g_tfweaponSetAttributesKeyword, "SetAttributes"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &minRangeTiles)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponMinRangeExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &maxRangeTiles)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponMaxRangeExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &attributeThree)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponAttributeThreeExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &firingInterval)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponFiringIntervalExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &attributeFive)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfweaponAttributeFiveExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->minRangeTiles = minRangeTiles;
    weapon->maxRangeTiles = maxRangeTiles;
    weapon->range = (float)((weapon->maxRangeTiles + g_tfweaponRangeHalfTileOffset) * g_tfweaponRangePixelsPerTile);
    weapon->attributeThree = attributeThree;
    weapon->firingInterval = firingInterval;
    weapon->attributeFive = attributeFive;
    return 1;
}
}
