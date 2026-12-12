// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9a5a0, 0x9a6a4) (260 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 985).
// Former queue symbol: @provisional_parse_hold_region_9a5a0@8.
// Field names for offsets +0x10..+0x18 describe observed CritHoldRegion
// parse/initialization behavior (+0x18 initialized from +0x10); their exact
// original source identifiers remain provisional.

#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndHoldRegionCriteria {
    unsigned short type;
    unsigned short reserved;
    int unusedField;
    int regionId;
    void *region;
    int holdDuration;
    int holdThreshold;
    int remainingHoldDuration;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void *__fastcall Region_FindById(int regionId);

// Externally bound retail .data strings in Tfendcnd.c (0x1f3210..0x1f3244).
extern const char g_tfendcndHoldRegionIdExpected[];
extern const char g_tfendcndHoldRegionDurationExpected[];
extern const char g_tfendcndHoldRegionThresholdExpected[];
extern const char g_tfendcndHoldRegionNotFoundFile[];
extern const char g_tfendcndHoldRegionNotFoundFormat[];

int __fastcall Tfendcnd_ParseHoldRegion(TextReader *reader, TfendcndHoldRegionCriteria *criteria)
{
    int parsedValue;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &parsedValue)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndHoldRegionIdExpected, ""),
            token);
        return 0;
    }
    criteria->regionId = parsedValue;

    if (!Tfparse_ReadIntegerToken(reader, token, &parsedValue)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndHoldRegionDurationExpected, ""),
            token);
        return 0;
    }
    criteria->holdDuration = parsedValue;

    if (!Tfparse_ReadIntegerToken(reader, token, &parsedValue)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndHoldRegionThresholdExpected, ""),
            token);
        return 0;
    }
    criteria->holdThreshold = parsedValue;

    criteria->region = Region_FindById(criteria->regionId);
    if (!criteria->region) {
        g_reportFile = DR_STR(g_tfendcndHoldRegionNotFoundFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_reportLine = 985;
        Game_Report(1, DR_STR(g_tfendcndHoldRegionNotFoundFormat, "Region %d does not exist"), criteria->regionId);
        return 0;
    }

    criteria->remainingHoldDuration = criteria->holdDuration;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
}
