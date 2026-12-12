/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000ab0b0, size: 102 bytes
 * Provisional queue symbol: provisional_sub_ab0b0
 */

#include <string.h>

#pragma intrinsic(strlen)
#ifndef DR_PORT_NATIVE

extern "C" __declspec(dllimport) char * __cdecl strncat(char *dst, const char *src, unsigned int count);
#endif

extern "C" void __fastcall Str_SafeCat(char *dst, unsigned int maxLen, unsigned int maxStart, const char *src)
{
    unsigned int dstLen = strlen(dst);
    unsigned int copyLen = strlen(src);

    if (dstLen + copyLen >= maxLen) {
        copyLen = maxLen - dstLen - 1;
    }

    if (dstLen <= maxStart) {
        strncat(dst, src, copyLen);
    } else {
        strncat(dst + maxStart - 1, src, copyLen);
    }
}
