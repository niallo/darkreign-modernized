#include <time.h>
/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x3f1d0 (93 bytes)
 * Queue symbol: provisional_sub_3f1d0
 */

#include "retail_strings.h"

#ifdef DR_PORT_NATIVE
typedef struct tm CrtTm;
#else
struct CrtTm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};
#endif

extern "C" {
#ifndef DR_PORT_NATIVE
__declspec(dllimport) long __cdecl time(long *timer);
#endif
#ifndef DR_PORT_NATIVE
__declspec(dllimport) CrtTm *__cdecl localtime(const long *timer);
#endif
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);
extern const char g_dateTimeFormatStr[]; /* RVA 0x1d4554 */
}

extern "C" void __fastcall TimeUtil_FormatCurrentDateTime(char *outBuf) {
    time_t now;
    time_t localTimeValue;
    time(&now);
    localTimeValue = now;
    CrtTm *tmInfo = localtime(&localTimeValue);
    sprintf(
        outBuf,
        DR_STR(g_dateTimeFormatStr, "%02d.%02d.%04d %02d:%02d:%02d"),
        tmInfo->tm_mday,
        tmInfo->tm_mon + 1,
        tmInfo->tm_year + 1900,
        tmInfo->tm_hour,
        tmInfo->tm_min,
        tmInfo->tm_sec);
}
