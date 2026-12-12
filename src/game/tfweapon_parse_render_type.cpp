// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5ea60, 0x5eb82) (290 bytes).
// Provisional symbol: @provisional_sub_5ea60@16 (Tfparse _RenderType_ parser in Tfweapon.c).

#include <string.h>

#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
extern const char g_tfweaponRenderTypeToken[];         // RVA 0x1e06e4: "_RenderType_"
extern const char g_tfweaponRenderTypeOpaque[];        // RVA 0x1e06f4: "opaque"
extern const char g_tfweaponRenderTypeTranslucentA0[]; // RVA 0x1e06fc: "translucentA0"
extern const char g_tfweaponRenderTypeTranslucentA1[]; // RVA 0x1e070c: "translucentA1"
extern const char g_tfweaponRenderTypeTranslucentB0[]; // RVA 0x1e071c: "translucentB0"
extern const char g_tfweaponRenderTypeTranslucentB1[]; // RVA 0x1e072c: "translucentB1"
extern const char g_tfweaponRenderTypeLight[];         // RVA 0x1e073c: "light"
extern const char g_tfweaponRenderTypeNotRecognised[]; // RVA 0x1e0744: "_RenderType_ not recognised"

unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int bufferSize);

unsigned __fastcall Tfweapon_ParseRenderType(
    TextReader *reader,
    char *tokenBuffer,
    int bufferSize,
    int *outRenderType)
{
    if (!Tfparse_ReadStringToken(reader, tokenBuffer, bufferSize)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponRenderTypeToken, "_RenderType_"), tokenBuffer);
        return 0;
    }

    if (!_stricmp(tokenBuffer, DR_STR(g_tfweaponRenderTypeOpaque, "opaque"))) {
        *outRenderType = 0;
        return 1;
    }

    if (!_stricmp(tokenBuffer, DR_STR(g_tfweaponRenderTypeTranslucentA0, "translucentA0"))) {
        *outRenderType = 3;
        return 1;
    }

    if (!_stricmp(tokenBuffer, DR_STR(g_tfweaponRenderTypeTranslucentA1, "translucentA1"))) {
        *outRenderType = 4;
        return 1;
    }

    if (!_stricmp(tokenBuffer, DR_STR(g_tfweaponRenderTypeTranslucentB0, "translucentB0"))) {
        *outRenderType = 5;
        return 1;
    }

    if (!_stricmp(tokenBuffer, DR_STR(g_tfweaponRenderTypeTranslucentB1, "translucentB1"))) {
        *outRenderType = 6;
        return 1;
    }

    if (!_stricmp(tokenBuffer, DR_STR(g_tfweaponRenderTypeLight, "light"))) {
        *outRenderType = 9;
        return 1;
    }

    Tfparse_ReportExpected(
        reader,
        DR_STR(g_tfweaponRenderTypeNotRecognised, "_RenderType_ not recognised"),
        tokenBuffer);
    return 0;
}
}
