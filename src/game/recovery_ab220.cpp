/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000ab220, size: 101 bytes
 * Provisional queue symbol: provisional_sub_ab220
 */

#include <string.h>

#pragma intrinsic(strcpy, strlen, memset)

extern "C" void __fastcall Str_CopyPadRight(char *dst, const char *src, int width)
{
    int len;
    int pad;

    strcpy(dst, src);
    len = (int)strlen(dst);
    pad = width - len;
    if (pad > 0) {
        memset(dst + len, ' ', pad);
        dst[len + pad] = '\0';
    }
}
