// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9a4a0, 0x9a59c) (252 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 939).
// Former queue symbol: @provisional_parse_harass_region_9a4a0@8.
// Field names for offsets +0x10..+0x18 describe observed CritHarassRegion
// parse/initialization behavior (+0x18 zero-initialized); their exact
// original source identifiers remain provisional.

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndHarassRegionCriteria {
    unsigned short type;
    unsigned short reserved;
    int unusedField;
    int regionId;
    void *region;
    int harassDuration;
    int harassThreshold;
    int elapsedHarassDuration;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
void *__fastcall Region_FindById(int regionId);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

// Externally bound retail .data strings in Tfendcnd.c (0x1f31c0..0x1f31f4).
extern const char g_tfendcndHarassRegionIdExpected[];
extern const char g_tfendcndHarassRegionDurationExpected[];
extern const char g_tfendcndHarassRegionThresholdExpected[];
extern const char g_tfendcndHarassRegionNotFoundFile[];
extern const char g_tfendcndHarassRegionNotFoundFormat[];

int __fastcall Tfendcnd_ParseHarassRegion(TextReader *reader, TfendcndHarassRegionCriteria *criteria)
{
    int parsedValue;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &parsedValue)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndHarassRegionIdExpected, ""),
            token);
        return 0;
    }
    criteria->regionId = parsedValue;

    if (!Tfparse_ReadIntegerToken(reader, token, &parsedValue)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndHarassRegionDurationExpected, ""),
            token);
        return 0;
    }
    criteria->harassDuration = parsedValue;

    if (!Tfparse_ReadIntegerToken(reader, token, &parsedValue)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndHarassRegionThresholdExpected, ""),
            token);
        return 0;
    }
    criteria->harassThreshold = parsedValue;

    criteria->region = Region_FindById(criteria->regionId);
    if (!criteria->region) {
        g_tfparseErrorFile = DR_STR(g_tfendcndHarassRegionNotFoundFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 939;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndHarassRegionNotFoundFormat, "Region %d does not exist"), criteria->regionId);
    }

    criteria->elapsedHarassDuration = 0;
    return Tfparse_ExpectCloseParen(reader) != 0;
}
}
