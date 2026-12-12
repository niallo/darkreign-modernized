#include <time.h>
/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x3f230 (68 bytes)
 * Queue symbol: provisional_sub_3f230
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
extern const char g_timeOnlyFormatStr[]; /* RVA 0x1d46cc */
}

extern "C" void __fastcall TimeUtil_FormatCurrentTime(char *outBuf) {
    time_t now;
    time(&now);
    CrtTm *tmInfo = localtime(&now);
    sprintf(
        outBuf,
        DR_STR(g_timeOnlyFormatStr, "%02d:%02d:%02d"),
        tmInfo->tm_hour,
        tmInfo->tm_min,
        tmInfo->tm_sec);
}
