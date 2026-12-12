/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000ab180, size: 61 bytes
 * Provisional queue symbol: provisional_sub_ab180
 */

#include <string.h>

#pragma intrinsic(strlen)
#ifndef DR_PORT_NATIVE

extern "C" __declspec(dllimport) void * __cdecl memmove(void *dst, const void *src, unsigned int count);
#endif

extern "C" void __fastcall Str_TrimLeadingSpaces(char *str)
{
    int idx = 0;

    while (str[idx] != '\0') {
        if (str[idx] != ' ') {
            break;
        }
        idx++;
    }

    memmove(str, str + idx, strlen(str + idx) + 1);
}
