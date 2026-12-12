#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18c3f0, 0x18c986) (1430 bytes).
// Queue symbol: @Net_Init@4 (ActivLink/Net.c).
// Initializes the ActivLink networking subsystem for the requested topology
// (ActiveNet/Internet, IPX, Modem, Serial, Manual IP, or Thaw from freeze.dat),
// creates the ANet dp_t context, initializes session/slot/ignore-list state,
// and resets network event callbacks.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

#pragma intrinsic(memset)

struct NetDriverEntry {
    char bytes[260];
};

struct NetCommInitReq {
    unsigned long reqLen;
    unsigned long sessionId;
    unsigned long portnum;
    unsigned long baud;
    unsigned long baseadr;
    unsigned long hwirq;
    unsigned long swint;
    const char *phonenum;
    const char *modeministr;
    unsigned long flags;
    unsigned long dialingMethod;
};

DR_I386_SIZE_CHECK(NetCommInitReqSizeCheck, sizeof(NetCommInitReq) == 0x2c);

extern "C" {
__declspec(dllimport) int __cdecl rand(void);
__declspec(dllimport) long __cdecl time(long *timer);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line);
void __fastcall Net_EmptyPacketQueue(void);
void __fastcall NetSession_Init(void);
void __fastcall NetSlot_ResetAll(void);
void __fastcall ActivList_Init(void *list);

int __cdecl dpCreate(void **dp, const char *dllName, NetCommInitReq *commInit, const char *thawFile);
void __cdecl dpDestroy(void *dp, int flags);
int __cdecl dpSetGameServerEx(void *dp, const char *serverName, unsigned short sessionType);

extern const char g_netPortAssertFile[];       // 0x20fc48: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c"
extern const char g_netTopologyCondition[];    // 0x20fc74: "topology < NET_MAX_TOPOLOGIES"
extern const char g_netInitEntryMsg[];         // 0x20fc3c: "NET_init"
extern const char g_netInitReinitMsg[];        // 0x20fc28: "Re-initialization"
extern const char g_netInitQueueNotEmptyMsg[]; // 0x20fbf8: "Initialization whilst items in the packet queue"
extern const char g_netInitUnknownTopologyMsg[]; // 0x20fb24: "Unknown Topology specified"
extern const char g_netOpDpCreate[];           // 0x20fbec: "dpCreate"
extern const char g_netOpDpSetGameServer[];    // 0x20fbdc: "dpSetGameServer"
extern const char g_netModemToneStr[];         // 0x20fba8: "TONE"
extern const char g_netModemPulseStr[];        // 0x20fba0: "PULSE"
extern const char g_netInitModemFmt[];         // 0x20fb60: "Modem : Port %d, Baud %d, PhoneNum \"%s\", IniStr \"%s\", Method %s"
extern const char g_netInitUsingDllFmt[];      // 0x20fbb0: "Using DLL \"%s\""
extern const char g_netInitSerialFmt[];        // 0x20fbc0: "Serial : Port %d, Baud %d"
extern const char g_netInitManualIpFmt[];      // 0x20fb4c: "Manual IP : Port %d"
extern const char g_netSessionFreezeFileName[]; // 0x20fb40: "freeze.dat"

extern NetDriverEntry g_netTopologyDrivers[6]; // 0x20f4f8: topology DLL name table
extern void *net_context_20f4f0;               // 0x20f4f0: ANet dp_t* context
extern int g_netActive;                        // 0x20f4f4: network initialized flag
extern void *g_netOutgoingQueueHead;           // 0x20fb1c: outgoing packet queue head
extern void *g_netOutgoingQueueTail;           // 0x20fb20: outgoing packet queue tail
extern int g_netSkipGameServer;                // 0x367d50: active topology index
extern char g_tacticsActiveNetServer[];        // 0x34f2f9: ActiveNet server hostname
extern unsigned long g_tacticsSerialPort;      // 0x34f348: serial COM port
extern unsigned long g_tacticsSerialBaud;      // 0x34f34c: serial baud rate
extern unsigned long g_modemPort;              // 0x34f350: modem COM port
extern unsigned long g_modemBaud;              // 0x34f354: modem baud rate
extern char g_modemInitString[];               // 0x34f358: modem init string
extern char slot_34f398[];                     // 0x34f398: modem phone number string
extern unsigned long g_modemToneDial;          // 0x34f418: modem tone/pulse dial flag

extern char g_netIgnoreList[];                 // 0x312f98: ActivList of ignored players
extern void *g_netHostNotRespondingCallback;   // 0x312fa4: host-not-responding callback
extern void *g_netChatMessageCallback;         // 0x3130b4: chat message callback
extern void *g_netEventCallback;               // 0x313e08: network event callback
extern void *g_netChatSpecialCallback;         // 0x313e0c: special chat callback
extern void *g_netSessionLostCallback;         // 0x313e10: session-lost callback

int __fastcall Net_Init(int topology) {
    NetCommInitReq commInit;
    int result;

    if (topology >= 6) {
        DR_ASSERT_AT(274, g_netPortAssertFile, g_netTopologyCondition,
                     "topology < NET_MAX_TOPOLOGIES");
    }

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 276;
    Game_Report(0x8000, DR_STR(g_netInitEntryMsg, "NET_init"));

    if (g_netActive) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 281;
        Game_Report(2, DR_STR(g_netInitReinitMsg, "Re-initialization"));
        return 1;
    }

    g_netSkipGameServer = topology;
    g_netActive = 1;
    net_context_20f4f0 = 0;

    if (g_netOutgoingQueueHead != 0 || g_netOutgoingQueueTail != 0) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 293;
        Game_Report(2, DR_STR(g_netInitQueueNotEmptyMsg,
                              "Initialization whilst items in the packet queue"));
        Net_EmptyPacketQueue();
    }

    switch (topology) {
    case 0:
        result = dpCreate(&net_context_20f4f0, g_netTopologyDrivers[topology].bytes, 0, 0);
        if (!Net_CheckResult(result, DR_STR(g_netOpDpCreate, "dpCreate"),
                             g_netPortAssertFile, 304)) {
            g_netActive = 0;
            return 0;
        }
        result = dpSetGameServerEx(net_context_20f4f0, g_tacticsActiveNetServer, 669);
        if (result == 5) {
            dpDestroy(net_context_20f4f0, 0);
            net_context_20f4f0 = 0;
            g_netActive = 0;
            return 0;
        }
        if (!Net_CheckResult(result, DR_STR(g_netOpDpSetGameServer, "dpSetGameServer"),
                             g_netPortAssertFile, 323)) {
            dpDestroy(net_context_20f4f0, 0);
            net_context_20f4f0 = 0;
            g_netActive = 0;
            return 0;
        }
        break;

    case 1:
        result = dpCreate(&net_context_20f4f0, g_netTopologyDrivers[topology].bytes, 0, 0);
        if (!Net_CheckResult(result, DR_STR(g_netOpDpCreate, "dpCreate"),
                             g_netPortAssertFile, 336)) {
            g_netActive = 0;
            return 0;
        }
        break;

    case 2: {
        unsigned long sessionId;
        memset(&commInit, 0, sizeof(commInit));
        commInit.reqLen = sizeof(commInit);
        sessionId = (unsigned long)rand() << 16;
        sessionId ^= (unsigned long)time(0);
        sessionId ^= timeGetTime();
        sessionId ^= (unsigned long)rand();
        commInit.sessionId = sessionId;
        commInit.portnum = g_modemPort;
        commInit.baud = g_modemBaud;
        commInit.phonenum = slot_34f398;
        commInit.modeministr = g_modemInitString;
        commInit.dialingMethod = g_modemToneDial;

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 391;
        Game_Report(0x8000,
                    DR_STR(g_netInitModemFmt,
                           "Modem : Port %d, Baud %d, PhoneNum \"%s\", IniStr \"%s\", Method %s"),
                    commInit.portnum, commInit.baud, slot_34f398, g_modemInitString,
                    g_modemToneDial ? DR_STR(g_netModemToneStr, "TONE")
                                    : DR_STR(g_netModemPulseStr, "PULSE"));

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 392;
        Game_Report(0x8000, DR_STR(g_netInitUsingDllFmt, "Using DLL \"%s\""),
                    g_netTopologyDrivers[topology].bytes);

        result = dpCreate(&net_context_20f4f0, g_netTopologyDrivers[topology].bytes,
                          &commInit, 0);
        if (!Net_CheckResult(result, DR_STR(g_netOpDpCreate, "dpCreate"),
                             g_netPortAssertFile, 396)) {
            g_netActive = 0;
            return 0;
        }
        break;
    }

    case 3: {
        unsigned long sessionId;
        memset(&commInit, 0, sizeof(commInit));
        commInit.reqLen = sizeof(commInit);
        sessionId = (unsigned long)rand() << 16;
        sessionId ^= (unsigned long)time(0);
        sessionId ^= timeGetTime();
        sessionId ^= (unsigned long)rand();
        commInit.sessionId = sessionId;
        commInit.portnum = g_tacticsSerialPort;
        commInit.baud = g_tacticsSerialBaud;

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 357;
        Game_Report(0x8000, DR_STR(g_netInitSerialFmt, "Serial : Port %d, Baud %d"),
                    commInit.portnum, commInit.baud);

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 358;
        Game_Report(0x8000, DR_STR(g_netInitUsingDllFmt, "Using DLL \"%s\""),
                    g_netTopologyDrivers[topology].bytes);

        result = dpCreate(&net_context_20f4f0, g_netTopologyDrivers[topology].bytes,
                          &commInit, 0);
        if (!Net_CheckResult(result, DR_STR(g_netOpDpCreate, "dpCreate"),
                             g_netPortAssertFile, 362)) {
            g_netActive = 0;
            return 0;
        }
        break;
    }

    case 4: {
        memset(&commInit, 0, sizeof(commInit));
        commInit.reqLen = sizeof(commInit);
        commInit.portnum = 4563;

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 416;
        Game_Report(0x8000, DR_STR(g_netInitManualIpFmt, "Manual IP : Port %d"), 4563);

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 417;
        Game_Report(0x8000, DR_STR(g_netInitUsingDllFmt, "Using DLL \"%s\""),
                    g_netTopologyDrivers[topology].bytes);

        result = dpCreate(&net_context_20f4f0, g_netTopologyDrivers[topology].bytes,
                          &commInit, 0);
        if (!Net_CheckResult(result, DR_STR(g_netOpDpCreate, "dpCreate"),
                             g_netPortAssertFile, 421)) {
            g_netActive = 0;
            return 0;
        }
        break;
    }

    case 5:
        result = dpCreate(&net_context_20f4f0, 0, 0,
                          DR_STR(g_netSessionFreezeFileName, "freeze.dat"));
        if (!Net_CheckResult(result, DR_STR(g_netOpDpCreate, "dpCreate"),
                             g_netPortAssertFile, 433)) {
            g_netActive = 0;
            return 0;
        }
        break;

    default:
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 442;
        Game_Report(1, DR_STR(g_netInitUnknownTopologyMsg, "Unknown Topology specified"));
        g_netActive = 0;
        return 0;
    }

    NetSession_Init();
    NetSlot_ResetAll();
    g_netChatMessageCallback = 0;
    g_netSessionLostCallback = 0;
    g_netHostNotRespondingCallback = 0;
    g_netEventCallback = 0;
    g_netChatSpecialCallback = 0;
    ActivList_Init(g_netIgnoreList);
    return 1;
}
}
