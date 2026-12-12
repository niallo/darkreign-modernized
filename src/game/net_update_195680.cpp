// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x195680, 0x195753) (211 bytes).
// Queue symbol: provisional_sub_195680 (ActivLink/Net_update.c).
// Queries ActivNet dpGetAppVersion into g_netUpdateAppParam, logs version/status,
// and returns 0 when an update is required (dp_RES_OK) or 1 otherwise.

#include "game_report.h"
#include "retail_strings.h"

struct NetUpdateAppParam {
    unsigned char header[20];
    unsigned short type;
    unsigned short plat;
    unsigned char lang;
};

extern "C" {
extern void *net_context_20f4f0;
NetUpdateAppParam g_netUpdateAppParam = {};

extern const char g_netUpdateSourceFile[];
extern const char g_netUpdateVersionFormat[];
extern const char g_netUpdateLatestMsg[];
extern const char g_netUpdateRequiredMsg[];
extern const char g_netUpdateGetAppVersionOp[];

int __cdecl dpGetAppVersion(void *dp, NetUpdateAppParam *appParam);
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line);

int __fastcall NetUpdate_CheckVersion(void) {
    int result;

    result = dpGetAppVersion(net_context_20f4f0, &g_netUpdateAppParam);

    if (result == 2 || result == 0) {
        g_reportFile = DR_STR(g_netUpdateSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_update.c");
        g_reportLine = 58;
        Game_Report(
            0x8000,
            DR_STR(g_netUpdateVersionFormat, "dpGetAppVersion returns type %d, plat %d, lang %d"),
            g_netUpdateAppParam.type,
            g_netUpdateAppParam.plat,
            g_netUpdateAppParam.lang);
    }

    if (result == 2) {
        g_reportFile = DR_STR(g_netUpdateSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_update.c");
        g_reportLine = 64;
        Game_Report(4, DR_STR(g_netUpdateLatestMsg, "User has the latest version"));
        return 1;
    }

    if (result == 0) {
        g_reportFile = DR_STR(g_netUpdateSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_update.c");
        g_reportLine = 70;
        Game_Report(4, DR_STR(g_netUpdateRequiredMsg, "User requires an update"));
        return 0;
    }

    Net_CheckResult(
        result,
        DR_STR(g_netUpdateGetAppVersionOp, "dpGetAppVersion"),
        DR_STR(g_netUpdateSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_update.c"),
        74);
    return 1;
}
}
