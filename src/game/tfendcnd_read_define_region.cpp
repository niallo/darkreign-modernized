#include "retail_strings.h"
#include "tfparse.h"
#include <string.h>

// GOG 2.1.0.46 DKREIGN.EXE: 0x98f40..0x99185 (581 bytes)
// Provisional queue symbol: provisional_sub_98f40 (binding @fn_98f40@8).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (.data strings at 0x1f2e5c..0x1f2ea0).

struct RegionDefinition {
    int id;
    unsigned shape : 8;       // 0 = rectangle ('r'), 1 = circle ('c')
    unsigned runtimeFlag : 1; // bit 8 cleared during parse; exact runtime meaning unresolved
    int x1;
    int y1;
    int x2;
    int y2;
    unsigned long reserved[9];
};

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int maxLen);
int __fastcall Part_ReserveId(int regionId);
RegionDefinition *__fastcall provisional_sub_56010(const RegionDefinition *source);

// Externally bound retail .data string literals (0x1f2e5c..0x1f2e9c).
extern const char g_tfendcndDefineRegionKeyword[];
extern const char g_tfendcndDefineRegionExpected[];
extern const char g_tfendcndDefineRegionIdExpected[];
extern const char g_tfendcndDefineRegionShapeExpected[];
extern const char g_tfendcndDefineRegionRectX1Expected[];
extern const char g_tfendcndDefineRegionRectY1Expected[];
extern const char g_tfendcndDefineRegionRectX2Expected[];
extern const char g_tfendcndDefineRegionRectY2Expected[];
extern const char g_tfendcndDefineRegionCircleXExpected[];
extern const char g_tfendcndDefineRegionCircleYExpected[];
extern const char g_tfendcndDefineRegionCircleRadiusExpected[];

unsigned __fastcall Tfendcnd_ReadDefineRegion(TextReader *reader, int keywordRead)
{
    int regionId;
    char token[64];
    RegionDefinition region;

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfendcndDefineRegionKeyword, "DefineRegion"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionExpected, "DefineRegion"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &regionId)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionIdExpected, ""), token);
        return 0;
    }

    region.id = regionId;
    region.runtimeFlag = 0;
    Part_ReserveId(regionId);

    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionShapeExpected, ""), token);
        return 0;
    }

    switch ((unsigned char)token[0]) {
    case 'r':
        if (!Tfparse_ReadIntegerToken(reader, token, &region.x1)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionRectX1Expected, ""), token);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &region.y1)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionRectY1Expected, ""), token);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &region.x2)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionRectX2Expected, ""), token);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &region.y2)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionRectY2Expected, ""), token);
            return 0;
        }
        region.shape = 0;
        break;
    case 'c':
        if (!Tfparse_ReadIntegerToken(reader, token, &region.x1)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionCircleXExpected, ""), token);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &region.y1)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionCircleYExpected, ""), token);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &region.x2)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfendcndDefineRegionCircleRadiusExpected, ""), token);
            return 0;
        }
        region.shape = 1;
        break;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    memset(region.reserved, 0, sizeof(region.reserved));
    provisional_sub_56010(&region);
    return 1;
}
}
