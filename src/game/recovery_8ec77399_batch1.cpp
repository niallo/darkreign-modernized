/*
 * Recovery batch DRAIN-8ec77399-batch1 for GOG 2.1.0.46 decoded DKREIGN.EXE:
 *   1. [0x3ec10, 0x3ec7b) (107 B) - @Path_BuildJoinedPath@12
 *   2. [0x951e0, 0x9526d) (141 B) - @NR_ConvertMatrix@20 (D:\Dev\Projects\DarkReign\Nrutil.c)
 *   3. [0x190340, 0x19035f) (31 B) - @NetSlot_BroadcastLocalPlayerInfo@0
 */

#include <string.h>

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);

extern char s_pathFmtThreeParts[];           /* 0x1d45d0: "%sPATH_SEPARATOR%sPATH_SEPARATOR%s" */
extern char s_pathFmtTwoParts[];             /* 0x1d45f4: "%sPATH_SEPARATOR%s" */
extern char s_nrConvertMatrixAllocFailure[]; /* 0x1f2330: "allocation failure in convert_matrix()" */

int __fastcall NetSession_ConsoleIsHost(void);
int __fastcall NetSlot_GetLocalPlayerId(void);
void __fastcall NetSession_HandlePlayerInfo(int playerId, void *playerInfo);
void __cdecl Net_SendLocalPlayerInfo(void);
extern unsigned char g_netLocalPlayerInfo[]; /* 0x313ea0 (.data, 16-byte local player slot record) */
}

extern "C" char *__fastcall Path_BuildJoinedPath(const char *leafName, const char *baseDir, const char *subDir) {
    char *joinedPath = static_cast<char *>(Game_Allocate(256));
    if (strlen(subDir)) {
        sprintf(
            joinedPath,
            DR_STR(s_pathFmtThreeParts, "%sPATH_SEPARATOR%sPATH_SEPARATOR%s"),
            baseDir,
            subDir,
            leafName);
        return joinedPath;
    }
    sprintf(
        joinedPath,
        DR_STR(s_pathFmtTwoParts, "%sPATH_SEPARATOR%s"),
        baseDir,
        leafName);
    return joinedPath;
}

static inline void reportNrutilRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" float **__fastcall NR_ConvertMatrix(float *a, long nrl, long nrh, long ncl, long nch) {
    long i, j;
    long nrow = nrh - nrl + 1;
    long ncol = nch - ncl + 1;
    float **m;

    m = static_cast<float **>(Game_Allocate(static_cast<unsigned>(nrow * sizeof(float *))));
    if (!m) {
        reportNrutilRuntimeError(
            DR_STR(s_nrConvertMatrixAllocFailure, "allocation failure in convert_matrix()"));
    }
    m -= nrl;
    for (i = 0, j = nrl; i <= nrow - 1; i++, j++) {
        m[j] = a + ncol * i - ncl;
    }
    return m;
}

extern "C" void __fastcall NetSlot_BroadcastLocalPlayerInfo(void) {
    if (NetSession_ConsoleIsHost()) {
        NetSession_HandlePlayerInfo(NetSlot_GetLocalPlayerId(), g_netLocalPlayerInfo);
    } else {
        Net_SendLocalPlayerInfo();
    }
}
