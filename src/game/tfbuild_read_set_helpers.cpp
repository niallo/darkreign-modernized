#include "retail_strings.h"

// Retail span [0x393b0, 0x398b0) (1280 B) contains 6 separate Tfbuild parser helpers:
//   0x393b0 (164 B): Tfbuild_ReadSetShadowImage
//   0x39460 (240 B): Tfbuild_ReadSetBay
//   0x39550 (215 B): Tfbuild_ReadSetRooms
//   0x39630 (178 B): Tfbuild_ReadSetSeeingRange
//   0x396f0 (181 B): Tfbuild_ReadSetSeeingHeight
//   0x397b0 (249 B): Tfbuild_ReadSetRadarBay

struct TextReader;

struct BuildingType {
    unsigned char pad_00[50];
    char shadowImage[13];               // arm64: 50
    unsigned char pad_33[616 - 63];     // -> 616
    unsigned int spriteW : 12;          // arm64: 616
    unsigned int spriteH : 12;
    unsigned int radarA : 4;
    unsigned int radarB : 4;
    unsigned int bayX : 4;              // arm64: 620
    unsigned int bayY : 4;
    unsigned int seeingHeight : 4;
    unsigned int bayPad : 20;
    unsigned char pad_230[4];           // arm64: 624
    unsigned char seeingRange;          // arm64: 628
    unsigned char pad_235[692 - 629];   // -> 692
    unsigned char roomsA;               // arm64: 692
    unsigned char roomsB;               // arm64: 693
};

extern "C" unsigned int __fastcall Tfparse_ExpectToken(
    TextReader *reader,
    const char *expected,
    char *token);
extern "C" void __fastcall Tfparse_ReportExpected(
    TextReader *reader,
    const char *expected,
    const char *actual);
extern "C" unsigned int __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
extern "C" unsigned int __fastcall Tfparse_ReadIntegerToken(
    TextReader *reader,
    char *token,
    int *outValue);
extern "C" unsigned int __fastcall Tfparse_ReadStringToken(
    TextReader *reader,
    char *token,
    int maxLen);
extern "C" unsigned int __fastcall Tfparse_ExpectCloseParen(TextReader *reader);
extern "C" void __fastcall String_CopyBounded(
    char *dst,
    const char *src,
    int maxLen);

extern "C" char g_tfbuildSetShadowImageToken[];
extern "C" char g_tfbuildSetShadowImageExpected[];
extern "C" char g_tfbuildSetShadowImageEmptyExpected[];

extern "C" char g_tfbuildSetBayToken[];
extern "C" char g_tfbuildSetBayExpected[];
extern "C" char g_tfbuildSetBayArg1EmptyExpected[];
extern "C" char g_tfbuildSetBayArg2EmptyExpected[];

extern "C" char g_tfbuildSetRoomsToken[];
extern "C" char g_tfbuildSetRoomsExpected[];
extern "C" char g_tfbuildSetRoomsArg1EmptyExpected[];
extern "C" char g_tfbuildSetRoomsArg2EmptyExpected[];

extern "C" char g_tfbuildSetSeeingRangeToken[];
extern "C" char g_tfbuildSetSeeingRangeExpected[];
extern "C" char g_tfbuildSetSeeingRangeEmptyExpected[];

extern "C" char g_tfbuildSetSeeingHeightToken[];
extern "C" char g_tfbuildSetSeeingHeightExpected[];
extern "C" char g_tfbuildSetSeeingHeightEmptyExpected[];

extern "C" char g_tfbuildSetRadarBayToken[];
extern "C" char g_tfbuildSetRadarBayExpected[];
extern "C" char g_tfbuildSetRadarBayArg1EmptyExpected[];
extern "C" char g_tfbuildSetRadarBayArg2EmptyExpected[];

// Retail RVA 0x393b0 (164 B)
extern "C" int __fastcall Tfbuild_ReadSetShadowImage(
    BuildingType *building,
    TextReader *reader,
    int keywordRead)
{
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader,
            DR_STR(g_tfbuildSetShadowImageToken, "SetShadowImage"),
            token)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetShadowImageExpected, "SetShadowImage"),
            token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, token, 64)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetShadowImageEmptyExpected, ""),
            token);
        return 0;
    }

    String_CopyBounded(building->shadowImage, token, 13);
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// Retail RVA 0x39460 (240 B)
extern "C" int __fastcall Tfbuild_ReadSetBay(
    BuildingType *building,
    TextReader *reader,
    int keywordRead)
{
    char token[64];
    int bayX;
    int bayY;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader,
            DR_STR(g_tfbuildSetBayToken, "SetBay"),
            token)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetBayExpected, "SetBay"),
            token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &bayX)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetBayArg1EmptyExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &bayY)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetBayArg2EmptyExpected, ""),
            token);
        return 0;
    }

    building->bayX = bayX;
    building->bayY = bayY;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// Retail RVA 0x39550 (215 B)
extern "C" int __fastcall Tfbuild_ReadSetRooms(
    BuildingType *building,
    TextReader *reader,
    int keywordRead)
{
    char token[64];
    int roomsA;
    int roomsB;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader,
            DR_STR(g_tfbuildSetRoomsToken, "SetRooms"),
            token)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetRoomsExpected, "SetRooms"),
            token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &roomsA)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetRoomsArg1EmptyExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &roomsB)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetRoomsArg2EmptyExpected, ""),
            token);
        return 0;
    }

    building->roomsA = (unsigned char)roomsA;
    building->roomsB = (unsigned char)roomsB;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// Retail RVA 0x39630 (178 B)
extern "C" int __fastcall Tfbuild_ReadSetSeeingRange(
    BuildingType *building,
    TextReader *reader,
    int keywordRead)
{
    char token[64];
    int range;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader,
            DR_STR(g_tfbuildSetSeeingRangeToken, "SetSeeingRange"),
            token)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetSeeingRangeExpected, "SetSeeingRange"),
            token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &range)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetSeeingRangeEmptyExpected, ""),
            token);
        return 0;
    }

    int value = range;
    if (value >= 20) {
        value = 20;
    }
    if (value <= 0) {
        value = 0;
    }

    building->seeingRange = (unsigned char)value;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// Retail RVA 0x396f0 (181 B)
extern "C" int __fastcall Tfbuild_ReadSetSeeingHeight(
    BuildingType *building,
    TextReader *reader,
    int keywordRead)
{
    char token[64];
    int height;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader,
            DR_STR(g_tfbuildSetSeeingHeightToken, "SetSeeingHeight"),
            token)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetSeeingHeightExpected, "SetSeeingHeight"),
            token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &height)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetSeeingHeightEmptyExpected, ""),
            token);
        return 0;
    }

    building->seeingHeight = height;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// Retail RVA 0x397b0 (249 B)
extern "C" int __fastcall Tfbuild_ReadSetRadarBay(
    BuildingType *building,
    TextReader *reader,
    int keywordRead)
{
    char token[64];
    int radarA;
    int radarB;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader,
            DR_STR(g_tfbuildSetRadarBayToken, "SetBay"),
            token)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetRadarBayExpected, "SetBay"),
            token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &radarA)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetRadarBayArg1EmptyExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &radarB)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildSetRadarBayArg2EmptyExpected, ""),
            token);
        return 0;
    }

    building->radarA = radarA;
    building->radarB = radarB;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
