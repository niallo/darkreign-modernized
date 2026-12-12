// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194cf0..0x194eb1 (449 bytes).
// Provisional symbol: provisional_sub_194cf0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_Send (lines 392..415).
// Compiled with vc42-omit-frame-pointer (EBP is used as a general-purpose register).

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
// Existing claimed / bound symbols:
extern void *net_context_20f4f0; // 0x20f4f0: ANet dp_t* session context
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line); // 0x18fd90

// Unbound callees (recorded in missing_bindings):
// 0x191d10: returns local ANet player ID (dpid_t, unsigned short) from global at 0x313fb8
unsigned short __fastcall Net_GetLocalPlayerId(void);
// 0x194fc0: ActivLink/Net_trans.c (lines 474+) packages files from dir into buffer, updating *datasize
int __fastcall NetTrans_PackageFiles(const char *dir, const char *files, void *data, int *datasize);
// 0x19f880: IAT thunk (jmp ds:0x768848) -> anet2.dll!dpSetPlayerData
int __cdecl dpSetPlayerData(void *dp, unsigned short id, int key, void *buf, int buflen, int flags);
// 0x19f87a: IAT thunk (jmp ds:0x7688a4) -> anet2.dll!dpSendPlayerData
int __cdecl dpSendPlayerData(void *dp, unsigned short id, int key, unsigned short dest);

// Retail .data strings (recorded in missing_bindings):
extern const char g_netTransSourceFile[];        // 0x2117a4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"
extern const char g_netTransSendTitle[];         // 0x21196c: "File Transfer Send"
extern const char g_netTransSendToFmt[];         // 0x211964: "To %d"
extern const char g_netTransSendSrcDirFmt[];     // 0x211958: "Src dir %s"
extern const char g_netTransPackageErrorMsg[];   // 0x211940: "Error during packaging"
extern const char g_netTransSetPlayerDataFmt[];  // 0x21191c: "Setting Player Data : ID %d SIZE %d"
extern const char g_netTransOpSetPlayerData[];   // 0x21190c: "dpSetPlayerData"
extern const char g_netTransSendPlayerDataFmt[]; // 0x2118e0: "Sending Player Data : ID %d KEY %d To %d"
extern const char g_netTransOpSendPlayerData[];  // 0x2118cc: "dpSendPlayerData"
}

extern "C" int __fastcall NetTrans_Send(unsigned short destPlayerId, const char *srcDir, const char *files) {
    char buffer[1000000];
    int dataSize;
    int result;

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 392;
    Game_Report(0x8000, DR_STR(g_netTransSendTitle, "File Transfer Send"));

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 393;
    Game_Report(0x8000, DR_STR(g_netTransSendToFmt, "To %d"), destPlayerId);

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 394;
    Game_Report(0x8000, DR_STR(g_netTransSendSrcDirFmt, "Src dir %s"), srcDir);

    dataSize = 1000000;
    if (!NetTrans_PackageFiles(srcDir, files, buffer, &dataSize)) {
        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 400;
        Game_Report(1, DR_STR(g_netTransPackageErrorMsg, "Error during packaging"));
        return 0;
    }

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 406;
    Game_Report(0x1000,
                DR_STR(g_netTransSetPlayerDataFmt, "Setting Player Data : ID %d SIZE %d"),
                Net_GetLocalPlayerId(),
                dataSize);

    result = dpSetPlayerData(net_context_20f4f0, Net_GetLocalPlayerId(), 0, buffer, dataSize, 1);
    if (!Net_CheckResult(result,
                         DR_STR(g_netTransOpSetPlayerData, "dpSetPlayerData"),
                         DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"),
                         408)) {
        return 0;
    }

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 413;
    Game_Report(0x1000,
                DR_STR(g_netTransSendPlayerDataFmt, "Sending Player Data : ID %d KEY %d To %d"),
                Net_GetLocalPlayerId(),
                0,
                destPlayerId);

    result = dpSendPlayerData(net_context_20f4f0, Net_GetLocalPlayerId(), 0, destPlayerId);
    if (!Net_CheckResult(result,
                         DR_STR(g_netTransOpSendPlayerData, "dpSendPlayerData"),
                         DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"),
                         415)) {
        return 0;
    }

    return 1;
}
