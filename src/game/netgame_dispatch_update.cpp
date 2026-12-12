// GOG 2.1.0.46 DKREIGN.EXE [0x18f580, 0x18f60e) (142 bytes).
// Provisional inventory label: sub_18f580.
// Direct caller: 0x18ce34 (immediately after Game_Report("Launch!!")).
// Compiled under vc42-omit-frame-pointer (/Oy), matching ActivLink Net_*.c units.

#include <string.h>

struct NetSessionSettings {
    unsigned int reservedFlags0 : 2;
    unsigned int allowTogran : 1;
    unsigned int reservedFlags1 : 29;
    unsigned int extraWords[6];
};
static_assert(sizeof(NetSessionSettings) == 28, "NetSessionSettings must be 28 bytes");

struct NetSlotInfo {
    unsigned short playerId;
    unsigned char state;
    unsigned char color;
    unsigned char handicap : 6;
    unsigned char handicapReserved : 2;
    unsigned char relations[8];
    unsigned char assignment;
    unsigned char group;
    unsigned char padding;
};

struct NetLaunchPacket {
    unsigned int roundIntervalMs;
    NetSessionSettings settings;
    NetSlotInfo slots[8];
};

extern "C" {
extern int g_netIllegalTogranChange;                                       // 0x20fb14
extern int g_netIllegalHandicapChange;                                     // 0x20fb18

int __fastcall NetSession_GetAllowTogran();                                // 0x193100
unsigned char __fastcall NetSlot_GetHandicap(int slot);                    // 0x190790
void __fastcall NetSession_SetSettings(const NetSessionSettings *settings);// 0x192250
void __fastcall NetSlot_SetSlotInfo(int slot, const NetSlotInfo *slotInfo);// 0x190290
int __fastcall NetSlot_GetConsoleSlot();                                   // 0x190300
const NetSlotInfo *__fastcall NetSlot_GetSlotInfo(int slot);               // 0x190260
void __fastcall NetSlot_SetLocalPlayerInfo(const NetSlotInfo *slotInfo);   // 0x190320
void __fastcall NetSession_MarkLaunched();                                 // 0x190ef0
void __fastcall Timer_SetRate(unsigned int intervalMs);                    // 0x193d00

void __fastcall NetGame_HandleLaunch(int senderId, const void *rawPacket) {
    NetLaunchPacket pkt;
    memcpy(&pkt, rawPacket, sizeof(pkt));
    NetLaunchPacket *packet = &pkt;
    int slot;
    (void)senderId;

    int currentAllowTogran = NetSession_GetAllowTogran();
    int packetAllowTogran = packet->settings.allowTogran;
    if (currentAllowTogran != packetAllowTogran) {
        g_netIllegalTogranChange = 1;
    }

    for (slot = 0; slot < 8; ++slot) {
        if (NetSlot_GetHandicap(slot) != packet->slots[slot].handicap) {
            g_netIllegalHandicapChange = 1;
        }
    }

    NetSession_SetSettings(&packet->settings);

    for (slot = 0; slot < 8; ++slot) {
        NetSlot_SetSlotInfo(slot, &packet->slots[slot]);
    }

    NetSlot_SetLocalPlayerInfo(NetSlot_GetSlotInfo(NetSlot_GetConsoleSlot()));
    NetSession_MarkLaunched();
    Timer_SetRate(packet->roundIntervalMs);
}
}
