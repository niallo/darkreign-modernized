// GOG 2.1.0.46 DKREIGN.EXE recovery; queue provenance is retained per body.
#include <string.h>
#include <stdio.h>
#include "building_full.h"
#include "map_element.h"
#include "tfparse.h"
#include "retail_strings.h"
extern "C" {
extern char g_tfbuildBridgeToken[], g_tfbuildBridgeExpected[];
extern char g_tfbuildNotBuilderEaterToken[], g_tfbuildNotBuilderEaterExpected[];
extern char g_tfbuildBuiltFromEdgeToken[], g_tfbuildBuiltFromEdgeExpected[];
extern char retail_source_path_001d3ee4[], retail_source_path_001d3f04[];
extern int g_mapWidth, g_mapHeight;
extern int g_mapViewTileX, g_mapViewTileY, g_mapViewRemainderX, g_mapViewRemainderY;
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}

// RVA 0x38c40; queue provisional_sub_38c40. Unsigned parser status is normalized.
extern "C" unsigned __fastcall Tfbuild_ParseBridge(BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildBridgeToken, "IsBridge"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildBridgeExpected, "IsBridge"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    building->flags |= 0x100;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// RVA 0x38cc0; queue provisional_sub_38cc0. Unsigned parser status is normalized.
extern "C" unsigned __fastcall Tfbuild_ParseNotBuilderEater(BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildNotBuilderEaterToken, "IsNotBuilderEater"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildNotBuilderEaterExpected, "IsNotBuilderEater"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    building->flags |= 0x1000;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// RVA 0x38d40; queue provisional_sub_38d40. Unsigned parser status is normalized.
extern "C" unsigned __fastcall Tfbuild_ParseBuiltFromEdge(BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildBuiltFromEdgeToken, "IsBuiltFromEdge"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildBuiltFromEdgeExpected, "IsBuiltFromEdge"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    building->flags |= 0x2000;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

// RVA 0x3c660; queue provisional_sub_3c660. Packed word bits 4..5.
extern "C" void __fastcall Map_SetTileCategory(int x, int y, unsigned short category) {
    if (x >= 0 && g_mapWidth > x && y >= 0 && g_mapHeight > y) {
        MapElement *tile = Line_MapElementAt(x, y, DR_STR(retail_source_path_001d3ee4, "D:\\Dev\\Projects\\DarkReign\\Map.c"), 185);
        tile->words[2] ^= ((category << 4) ^ tile->words[2]) & 0x30;
    }
}
// RVA 0x3c6b0; queue provisional_sub_3c6b0. Packed word bits 6..8.
extern "C" void __fastcall Map_SetTileVariant(int x, int y, unsigned short variant) {
    if (x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight) {
        MapElement *tile = Line_MapElementAt(x, y, DR_STR(retail_source_path_001d3f04, "D:\\Dev\\Projects\\DarkReign\\Map.c"), 197);
        tile->words[2] ^= ((variant << 6) ^ tile->words[2]) & 0x1c0;
    }
}
// RVA 0x3e740; queue provisional_sub_3e740. Pinned VC4.2 arithmetic
// retains low-32-bit signed multiply/add before signed division, as retail.
extern "C" void __fastcall MapView_ScaleScreenToTile(int x, int y, int *tileX, int *tileY, int width, int height, int scale) {
    *tileX = g_mapViewTileX + (g_mapViewRemainderX + x) * scale / width;
    *tileY = g_mapViewTileY + (g_mapViewRemainderY + y - 32) * scale / height;
}
// RVA 0x3eea0; queue provisional_sub_3eea0. Preserve fgets result and
// remove one trailing LF only; a preceding CR remains untouched.
extern "C" char *__fastcall File_ReadLineWithoutLf(char *buffer, int capacity, FILE *stream) {
    char *result = fgets(buffer, capacity, stream);
    if (!result) return 0;
    unsigned length = strlen(buffer);
    if (length && buffer[length - 1] == '\n') buffer[length - 1] = 0;
    return result;
}
