#include <time.h>
/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x3ebb0 (89 bytes)
 * Queue symbol: provisional_sub_3ebb0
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
__declspec(dllimport) int __cdecl sscanf(const char *buffer, const char *format, ...);
#ifndef DR_PORT_NATIVE
__declspec(dllimport) long __cdecl mktime(CrtTm *timeptr);
#endif
extern const char g_parseDateTimeFormatStr[]; /* RVA 0x1d45b0 */
}

extern "C" void __fastcall TimeUtil_ParseTimestamp(const char *text, long *outTime) {
    CrtTm parsed;
    sscanf(
        text,
        DR_STR(g_parseDateTimeFormatStr, "%02d.%02d.%04d %02d:%02d:%02d"),
        &parsed.tm_mday,
        &parsed.tm_mon,
        &parsed.tm_year,
        &parsed.tm_hour,
        &parsed.tm_min,
        &parsed.tm_sec);
    parsed.tm_mon -= 1;
    parsed.tm_year -= 1900;
    *outTime = mktime(&parsed);
}
