// Target: GOG 2.1.0.46 DKREIGN.EXE [0x18f4b0, 0x18f563) (179 bytes)
// Symbol: @Net_HandleSessionInfo@8
// Provenance: ActivLink/Net.c session info packet handler ('IS', 0x5349),
// called from 0x18cfd0. Updates session settings and all 8 player slot
// records from the incoming packet. If no console slot is assigned yet (-1),
// scans slots 0..7 for a slot matching the local player ID and assigns it as
// the console slot; otherwise refreshes local player info from the assigned
// console slot.

#include "game_report.h"
#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionSettings {
    unsigned int words[7];
};

struct NetSlotInfo {
    unsigned int words[4];
};

struct NetSessionInfoPayload {
    NetSessionSettings settings;
    NetSlotInfo slots[8];
};
#pragma pack(pop)

extern "C" {
// Bound symbols in config/bindings.json:
extern const char g_netPortAssertFile[];                                      // 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
const NetSlotInfo *__fastcall NetSlot_GetSlotInfo(int slot);                  // 0x190260 (@NetSlot_GetSlotInfo@4)
void __fastcall NetSlot_SetSlotInfo(int slot, const NetSlotInfo *info);       // 0x190290 (@NetSlot_SetSlotInfo@8)
void __fastcall NetSlot_SetConsoleSlot(int slot);                             // 0x1902f0 (@NetSlot_SetConsoleSlot@4)
int __fastcall NetSlot_GetConsoleSlot(void);                                  // 0x190300 (@NetSlot_GetConsoleSlot@0)
void __fastcall NetSlot_SetLocalPlayerInfo(const NetSlotInfo *info);          // 0x190320 (@NetSlot_SetLocalPlayerInfo@4)
unsigned short __fastcall NetSlot_ReadPlayerId(int slot);                           // 0x1906e0 (@slot_id_1906e0@4)
unsigned short __fastcall Net_GetLocalPlayerId(void);                         // 0x191d10 (@Net_GetLocalPlayerId@0)
void __fastcall NetSession_SetSettings(const NetSessionSettings *settings);   // 0x192250 (@NetSession_SetSettings@4)

// Unbound retail symbol (proposed binding in handoff):
extern const char g_netConsoleSlotAssignedFormat[];                           // 0x2107b8 ("Console has been assigned slot %d [%d]")

void __fastcall Net_HandleSessionInfo(unsigned short senderId, const NetSessionInfoPayload *info) {
    int i;

    (void)senderId;
    NetSession_SetSettings(&info->settings);

    for (i = 0; i < 8; i++) {
        NetSlot_SetSlotInfo(i, &info->slots[i]);
    }

    if (NetSlot_GetConsoleSlot() == -1) {
        for (i = 0; i < 8; i++) {
            if (NetSlot_ReadPlayerId(i) != 0xFA01 &&
                NetSlot_ReadPlayerId(i) == Net_GetLocalPlayerId() &&
                NetSlot_GetConsoleSlot() != i) {
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 2054;
                Game_Report(
                    0x8000,
                    DR_STR(g_netConsoleSlotAssignedFormat, "Console has been assigned slot %d [%d]"),
                    i,
                    Net_GetLocalPlayerId()
                );
                NetSlot_SetConsoleSlot(i);
                return;
            }
        }
    } else {
        NetSlot_SetLocalPlayerInfo(NetSlot_GetSlotInfo(NetSlot_GetConsoleSlot()));
    }
}
}
