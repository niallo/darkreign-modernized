// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x24e50, 0x24e8a), size 58 bytes.
// Source unit: D:\Dev\Projects\DarkReign\Key.c.
// Queue symbol: @Key_LookupScanCode@8.
// Observed callers: 0x424954..0x4249bd (passes scanCode in ECX, defaultChar in DL; stores AL into key map).

#include <stdio.h>
#include "retail_strings.h"

extern "C" {

extern const char g_keyScanCodeFormat[]; // RVA 0x1cf490 ("ScanCode%d")

const unsigned char *__fastcall Text_LookUp(
    const char *key, int reportMissing, const char *fallback); // RVA 0x40f60

unsigned char __fastcall Key_LookupScanCode(int scanCode, unsigned char defaultChar) {
    char key[50];
    char fallback[2];

    fallback[0] = static_cast<char>(defaultChar);
    fallback[1] = '\0';
    sprintf(key, DR_STR(g_keyScanCodeFormat, "ScanCode%d"), scanCode);
    return Text_LookUp(key, 1, fallback)[0];
}

} // extern "C"
