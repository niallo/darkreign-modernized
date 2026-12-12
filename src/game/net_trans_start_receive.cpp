// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x194ec0, 0x194f10) (80 bytes).
// Queue symbol: provisional_sub_194ec0
// ActivLink/Net_trans.c (line 438): resets g_netTransReceiveComplete, copies
// the receive destination directory into g_netTransReceiveDir, and returns 1.

#include <string.h>

#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond); // 0x28740
extern const char g_netTransSourceFile[];                                  // 0x2117a4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"
extern const char g_netTransAssertDir[];                                   // 0x211980: "dir"
extern int g_netTransReceiveComplete;                                      // 0x315928
extern char g_netTransReceiveDir[];                                        // 0x315968

int __fastcall NetTrans_StartReceive(const char *dir) {
    if (!dir) {
        DR_ASSERT_FILE_AT(
            438,
            g_netTransSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c",
            g_netTransAssertDir,
            "dir");
    }

    g_netTransReceiveComplete = 0;
    strcpy(g_netTransReceiveDir, dir);
    return 1;
}
}
