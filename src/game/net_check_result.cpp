#include "game_error.h"
#include "game_report.h"

extern "C" {
extern const char g_netPortAssertFile[];
extern const char g_netResultBadFormat[] = "%s return BAD";
extern const char g_netResultFailedFormat[] = "%s failed: error [%d]";

int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line) {
    if (result == 5) {
        g_errorFile = file;
        g_errorLine = line;
        Game_Error(4, g_netResultBadFormat, operation);
    }
    if (result) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 2471;
        Game_Report(1, g_netResultFailedFormat, operation, result);
        return 0;
    }
    return 1;
}
}
