// LP64 override for src/tfbuild_read_group.cpp (Tfbuild_ReadGroup).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "retail_strings.h"
#include "tfparse.h"
#include <string.h>

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);

extern char g_tfbuildGroupToken[];
extern char g_tfbuildGroupExpectedToken[];
extern char g_tfbuildMaskGivenAToken[];
extern char g_tfbuildMaskGivenAExpectedToken[];
extern char g_tfbuildRadiusGivenAToken[];
extern char g_tfbuildRadiusGivenAExpectedToken[];
extern char g_tfbuildMaskGivenBToken[];
extern char g_tfbuildMaskGivenBExpectedToken[];
extern char g_tfbuildRadiusGivenBToken[];
extern char g_tfbuildRadiusGivenBExpectedToken[];
}

static inline int &groupField(BuildingType *b, int idx) {
    return reinterpret_cast<int *>(b->unknown284)[idx];
}

extern "C" unsigned __fastcall Tfbuild_ReadGroup(
    TextReader *reader, int keywordRead, BuildingType *building) {
    char token[64];
    int value;

    groupField(building, 0) = 0;
    groupField(building, 1) = 0;
    groupField(building, 2) = 0;
    groupField(building, 3) = 0;

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildGroupToken, "SetGroup"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildGroupExpectedToken, "SetGroup"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenBrace(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, DR_STR(g_tfbuildMaskGivenAToken, "MaskGivenA"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildMaskGivenAExpectedToken, "MaskGivenA"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &value))
        return 0;
    groupField(building, 0) = value;
    if (value)
        building->flags |= 1u;
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, DR_STR(g_tfbuildRadiusGivenAToken, "RadiusGivenA"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildRadiusGivenAExpectedToken, "RadiusGivenA"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &value))
        return 0;
    groupField(building, 1) = value;
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, DR_STR(g_tfbuildMaskGivenBToken, "MaskGivenB"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildMaskGivenBExpectedToken, "MaskGivenB"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &value))
        return 0;
    groupField(building, 2) = value;
    if (value)
        building->flags |= 2u;
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, DR_STR(g_tfbuildRadiusGivenBToken, "RadiusGivenB"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildRadiusGivenBExpectedToken, "RadiusGivenB"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &value))
        return 0;
    groupField(building, 3) = value;
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    return Tfparse_ExpectCloseBrace(reader) != 0;
}
