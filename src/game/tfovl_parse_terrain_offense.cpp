// GOG 2.1.0.46 DKREIGN.EXE RVA 0x611b0, formerly provisional_sub_611b0.
// Semantic names are reconstructed, not recovered original identifiers.
#include <ctype.h>
#include "tfparse.h"
#include "retail_strings.h"
extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
// RVA 0x16590: ECX=row, EDX=column (-1 means all eight), stack=type,strength.
void __fastcall Terrain_SetOffense(int row, int column, int type, int strength);
extern const char g_tfovlTerrainOffenseToken[];
extern const char g_tfovlTerrainOffenseExpected[];
extern const char g_tfovlTerrainOffenseRowExpected[];
extern const char g_tfovlTerrainOffenseColumnExpected[];
extern const char g_tfovlTerrainOffenseTypeExpected[];
extern const char g_tfovlTerrainOffenseStrengthExpected[];
}
extern "C" int __fastcall Tfovl_ParseTerrainOffense(TextReader *reader, int haveToken) {
    int row, column, strength;
    char token[64], offenseType[64];
    if (!haveToken && !Tfparse_ExpectToken(reader,
            DR_STR(g_tfovlTerrainOffenseToken, "SetTerrainOffense"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlTerrainOffenseExpected, "SetTerrainOffense"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &row)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlTerrainOffenseRowExpected, ""), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &column)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlTerrainOffenseColumnExpected, ""), token);
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, offenseType, sizeof(offenseType))) {
        // Retail reports the existing integer-token buffer, not offenseType.
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlTerrainOffenseTypeExpected, "_OffenseType_"), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &strength)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlTerrainOffenseStrengthExpected, "_OffenseStrength_"), token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    // Retail zero extends both bytes. Deliberately does not validate the string.
    // Only the first byte is uppercased. Preserve the imported CRT call.
    int type = 10 * toupper((unsigned char)offenseType[0])
             + (unsigned char)offenseType[1] - 698;
    Terrain_SetOffense(row, column, type, strength);
    return 1;
}
