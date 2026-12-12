// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x193600, 0x193678) (120 bytes).
// Queue symbol: _NetSession_JoinCallback -> semantic name: NetSession_JoinCallback.
// Source unit: ActivLink/Net_session.c (line 2637 = 0xa4d).
// Compiler profile: vc42-omit-frame-pointer.
//
// Logs "SessionJoinCB : %s" ("OK" or "FAILED") via Game_Report(0x8000, ...).
// When sessionDesc is non-NULL, copies the 95-byte NetSessionDescriptor into
// g_netSessionJoinedDesc (0x313f44) and sets *joinStatus = 1; otherwise sets
// *joinStatus = 2. Always returns 1.

#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0f];            // 0x00..0x0e
    unsigned short karma;                  // 0x0f..0x10
    unsigned char body[0x4e];              // 0x11..0x5e (total 0x5f = 95 bytes)
};
#pragma pack(pop)

extern "C" {
extern const char *g_reportFile;                         // 0x327608 (_report_file_327608)
extern int g_reportLine;                                 // 0x32772c (_report_line_32772c)
extern const char g_netSessionSourcePath[];                    // 0x210b6c (_g_netSessionSourcePath)
extern const char g_netServerStatusOk[];                       // 0x211378 (_g_netServerStatusOk)
extern const char g_netServerStatusFailed[];                   // 0x211370 (_g_netServerStatusFailed)
extern const char g_netSessionJoinCbFmt[];                     // 0x211390 (unbound: "SessionJoinCB : %s")
NetSessionDescriptor g_netSessionJoinedDesc = {};            // 0x313f44 (unbound: 95-byte joined session descriptor)

void __cdecl Game_Report(unsigned int flags, const char *fmt, ...); // 0x61c90 (_Game_Report)

int __stdcall NetSession_JoinCallback(
    const NetSessionDescriptor *sessionDesc,
    unsigned long *timeOut,
    unsigned long flags,
    int *joinStatus) {
    (void)timeOut;
    (void)flags;

    const char *statusStr = DR_STR(g_netServerStatusOk, "OK");
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2637;
    if (sessionDesc == 0) {
        statusStr = DR_STR(g_netServerStatusFailed, "FAILED");
    }
    Game_Report(0x8000, DR_STR(g_netSessionJoinCbFmt, "SessionJoinCB : %s"), statusStr);

    if (sessionDesc != 0) {
        g_netSessionJoinedDesc = *sessionDesc;
        *joinStatus = 1;
        return 1;
    }

    *joinStatus = 2;
    return 1;
}
}
