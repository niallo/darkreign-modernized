// GOG 2.1.0.46 DKREIGN.EXE RVA [0x9bd40, 0x9be4e) (270 bytes).
// Queue symbol: @provisional_read_region_9bd40@4 (Tfendcnd_ReadRegion).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (.data strings at 0x1f3b98..0x1f3c44).
// Field names describe observed serialized/runtime positions, not recovered original identifiers.

#include "tfparse.h"
#include "retail_strings.h"

struct TfendcndRegion {
    int id;
    unsigned char shape; // 0 = rectangular, non-zero (1) = circular
};

struct TfendcndRegionPriority {
    TfendcndRegion *region;
    int regionId;
    int firstPriority;
    int secondPriority;
    int thirdPriority;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
TfendcndRegion *__fastcall Region_FindById(int regionId);

extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

// Externally bound retail .data diagnostic strings (0x1f3b98..0x1f3c44).
extern const char g_tfendcndRegionSyntaxFile[];
extern const char g_tfendcndRegionSyntaxError[];
extern const char g_tfendcndRegionMissingFile[];
extern const char g_tfendcndRegionMissingError[];
extern const char g_tfendcndRegionRectFile[];
extern const char g_tfendcndRegionRectError[];
}

extern "C" TfendcndRegionPriority *__fastcall Tfendcnd_ReadRegion(TextReader *reader)
{
    int regionId;
    int thirdPriority;
    int secondPriority;
    int firstPriority;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &regionId) ||
        !Tfparse_ReadIntegerToken(reader, token, &firstPriority) ||
        !Tfparse_ReadIntegerToken(reader, token, &secondPriority) ||
        !Tfparse_ReadIntegerToken(reader, token, &thirdPriority) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_tfparseErrorFile = DR_STR(g_tfendcndRegionSyntaxFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 1888;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndRegionSyntaxError, "Text file syntax error"));
    }

    TfendcndRegion *region = Region_FindById(regionId);
    if (!region) {
        g_tfparseErrorFile = DR_STR(g_tfendcndRegionMissingFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 1895;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndRegionMissingError, "Region ID %d does not exist"), regionId);
    } else if (region->shape != 0) {
        g_tfparseErrorFile = DR_STR(g_tfendcndRegionRectFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 1899;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndRegionRectError, "Tweak region must be a rectangular region - ID %d"), regionId);
    }

    TfendcndRegionPriority *entry = (TfendcndRegionPriority *)Game_Allocate(sizeof(TfendcndRegionPriority));
    entry->regionId = regionId;
    entry->firstPriority = firstPriority;
    entry->secondPriority = secondPriority;
    entry->thirdPriority = thirdPriority;
    entry->region = region;
    return entry;
}
