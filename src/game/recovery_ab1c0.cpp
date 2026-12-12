/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000ab1c0, size: 95 bytes
 * Provisional queue symbol: provisional_sub_ab1c0
 */

#include <string.h>

#pragma intrinsic(strlen)
#ifndef DR_PORT_NATIVE

extern "C" __declspec(dllimport) void * __cdecl memmove(void *dst, const void *src, unsigned int count);
#endif

extern "C" int __fastcall Str_StripNewlines(char *str)
{
    int len = (int)strlen(str);
    int removed = 0;
    int idx = 0;

    while (str[idx] != '\0') {
        if (str[idx] == '\n') {
            memmove(&str[idx], &str[idx + 1], len - idx);
            len--;
            removed++;
        }
        idx++;
    }

    return removed;
}
