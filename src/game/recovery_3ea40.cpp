// Recovered from GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x3ea40, 0x3eb5b) (283 bytes), provisional queue symbol: provisional_sub_3ea40
// Formats a date string of the form "DD?MM?YYYY<rest>" into "DD-Mon-YYYY<rest>".

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" void __fastcall String_CopyCounted(char *dst, const char *src, int count);

extern "C" int __fastcall Utils_FormatDateString(char *dst, const char *src)
{
    char day[3];
    char month[10];
    char year[5];
    char suffix[64];

    if ((int)strlen(src) < 10) {
        dst[0] = '\0';
        return -1;
    }

    String_CopyCounted(day, src, 2);
    String_CopyCounted(month, src + 3, 2);
    String_CopyCounted(year, src + 6, 4);
    strcpy(suffix, src + 10);

    switch (atoi(month)) {
    case 1:
        memcpy(month, "Jan", 4);
        break;
    case 2:
        memcpy(month, "Feb", 4);
        break;
    case 3:
        memcpy(month, "Mar", 4);
        break;
    case 4:
        memcpy(month, "Apr", 4);
        break;
    case 5:
        memcpy(month, "May", 4);
        break;
    case 6:
        memcpy(month, "Jun", 4);
        break;
    case 7:
        memcpy(month, "Jul", 4);
        break;
    case 8:
        memcpy(month, "Aug", 4);
        break;
    case 9:
        memcpy(month, "Sep", 4);
        break;
    case 10:
        memcpy(month, "Oct", 4);
        break;
    case 11:
        memcpy(month, "Nov", 4);
        break;
    case 12:
        memcpy(month, "Dec", 4);
        break;
    default:
        return -1;
    }

    sprintf(dst, "%s-%s-%s%s", day, month, year, suffix);
    return 0;
}
