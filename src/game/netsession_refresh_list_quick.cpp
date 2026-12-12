// LP64 override for src/netsession_refresh_list_quick.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1915a0, 0x19167e) (222 bytes).
// Queue symbol: provisional_sub_1915a0 (@NetSession_RefreshListQuick@0).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 772 (0x304).
// Adjacent sibling of NetSession_RefreshList (0x1914c0, line 734, 5000ms throttle/timeout);
// this variant uses a 2000ms (0x7d0) throttle/timeout and its own throttle tick at 0x313f1c.
// Direct caller: 0x16c0f9 (retry loop before polling NetSession_IsReadyOrRefresh at 0x191680).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

#pragma intrinsic(memset)

typedef unsigned int U32;

struct ActivList {
    void *head;
    void *tail;
    unsigned int count;
};

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0d];            // 0x00..0x0c
    unsigned short sessionType;            // 0x0d..0x0e (0x29d = Dark Reign session type)
    unsigned short currentPlayers;         // 0x0f..0x10
    unsigned short maxPlayers;             // 0x11..0x12
    unsigned short karma;                  // 0x13..0x14
    unsigned short flags;                  // 0x15..0x16
    char sessionName[0x20];                // 0x17..0x36
    unsigned char reservedAfterName[0x0a]; // 0x37..0x40
    U32 passwordChecksum;                  // 0x41..0x44
    unsigned char reservedMid[0x0a];       // 0x45..0x4e
    U32 extraFlags;                        // 0x4f..0x52
    unsigned char tail[0x0c];              // 0x53..0x5e (total 0x5f = 95 bytes)
};
#pragma pack(pop)

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime(void); // 0x368830 (__imp__timeGetTime@0)

extern unsigned int g_netSessionQuickRefreshThrottleTick;       // 0x313f1c (.data/BSS)
extern int g_netSessionListReady;                                // 0x210b4c (.data, initial value 1)
extern unsigned int g_netSessionLastRefreshTick;                // 0x313fb0 (.data/BSS)
extern ActivList g_netSessionEnumList;                           // 0x313f10 (.data/BSS, 12 bytes)
extern ActivList g_netSessionPendingEnumList;                    // 0x3140f8 (.data/BSS, 12 bytes)
extern void *net_context_20f4f0;                                 // 0x20f4f0 (.data, active dp_t* handle)
extern const char g_netSessionSourcePath[];                      // 0x210b6c ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c")
extern const char g_netSessionDpEnumSessionsFailedFmt[];         // 0x210e44 ("dpEnumSessions failed: error [%d]")

void __fastcall ActivList_Clear(ActivList *list);                // 0x195be0 (@ActivList_Clear@4)
void __fastcall ActivList_Init(ActivList *list);                 // 0x195bb0 (@ActivList_Init@4)
int __cdecl NetSession_EnumSessionsCallback(
    const NetSessionDescriptor *desc,
    long *timeout,
    long flags,
    void *context);                                              // 0x193680
int __cdecl dpEnumSessions(
    void *dp,
    NetSessionDescriptor *desc,
    void *reserved,
    long timeout,
    int (__cdecl *callback)(const NetSessionDescriptor *, long *, long, void *),
    void *context);                                              // 0x19f868 (import thunk -> IAT 0x368854)

void __fastcall NetSession_RefreshListQuick(void) {
    NetSessionDescriptor desc;
    int err;

    if (timeGetTime() - g_netSessionQuickRefreshThrottleTick < 2000) {
        return;
    }

    g_netSessionQuickRefreshThrottleTick = timeGetTime();
    g_netSessionListReady = 0;
    g_netSessionLastRefreshTick = timeGetTime();

    ActivList_Clear(&g_netSessionEnumList);
    g_netSessionEnumList = g_netSessionPendingEnumList;
    ActivList_Init(&g_netSessionPendingEnumList);

    memset(&desc, 0, sizeof(desc));
    desc.sessionType = 0x29d;
    g_netSessionListReady = 0;

    err = dpEnumSessions(
        net_context_20f4f0,
        &desc,
        0,
        2000,
        NetSession_EnumSessionsCallback,
        &g_netSessionListReady);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 772;
        Game_Report(
            1,
            DR_STR(g_netSessionDpEnumSessionsFailedFmt, "dpEnumSessions failed: error [%d]"),
            err);
    }
}
}
