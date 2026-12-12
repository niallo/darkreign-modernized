// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_slot.c: NetSlot_GetPlayerLatency [0x190680, 0x1906e0) (96 B)
// Profile: vc42-omit-frame-pointer

#include "retail_strings.h"

struct DpPlayerCaps {
    unsigned int reserved0;
    unsigned int reserved1;
    unsigned int reserved2;
    unsigned int reserved3;
    unsigned int latency;
    unsigned int reserved5;
    unsigned int reserved6;
    unsigned int reserved7;
    unsigned int reserved8;
    unsigned int reserved9;
};

extern "C" {

extern void *net_context_20f4f0;            // RVA 0x20f4f0 (.data)
extern char g_netSlotSourceFile[];          // RVA 0x2109f8 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c")
extern char g_netSlotDpGetPlayerCapsStr[];  // RVA 0x210ac0 ("dpGetPlayerCaps")

unsigned short __fastcall NetSlot_ReadPlayerId(int slot); // RVA 0x1906e0
int __cdecl dpGetPlayerCaps(void *netContext, unsigned short playerId, DpPlayerCaps *caps, int flags); // RVA 0x19f832
int __fastcall Net_CheckResult(int result, const char *apiName, const char *sourceFile, int line); // RVA 0x18fd90

unsigned int __fastcall NetSlot_GetPlayerLatency(int slot) {
    DpPlayerCaps caps;
    int result;

    if (NetSlot_ReadPlayerId(slot) == 0xFA01) {
        return 0;
    }

    result = dpGetPlayerCaps(net_context_20f4f0, NetSlot_ReadPlayerId(slot), &caps, 1);
    if (!Net_CheckResult(
            result,
            DR_STR(g_netSlotDpGetPlayerCapsStr, "dpGetPlayerCaps"),
            DR_STR(g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c"),
            478)) {
        return 0;
    }

    return caps.latency;
}

}
