// LP64 override for src/netsession_add_player.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x191830, 0x191ac3) (659 bytes).
// Provisional name: Net_session.c routine at 0x191830.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Original symbol, helper names, and aggregate type names are provisional;
// field layouts and calling conventions follow observed retail accesses and callers.
// Note: Retail was compiled with frame pointer omission (/Oy); under the assigned
// vc42-squad profile (/Oy-), VC4.2 emits an EBP frame prologue/epilogue while
// preserving full behavioral equivalence.

#include "game_report.h"
#include "retail_strings.h"

typedef unsigned short NetPlayerId;
typedef unsigned int U32;

#pragma pack(push, 1)
struct NetAddress {
    U32 low;
    U32 high;
    unsigned short tail;
};
#pragma pack(pop)

struct NetSessionAddPlayerPacket {
    NetPlayerId playerId;
    unsigned short reserved;
    NetAddress address;
    char name[16];
};

struct NetSessionPlayer {
    NetPlayerId playerId;
    unsigned short reserved;
    U32 state;
    char name[16];
    NetAddress address;
};

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

extern "C" {
// Bound / claimed symbols on origin/main:
//   g_reportFile (0x327608), g_reportLine (0x32772c), Game_Report (0x61c90) via game_report.h
void *__fastcall Game_Allocate(unsigned int size); // 0x26220 (@Game_Allocate@4)
#ifndef DR_PORT_NATIVE
__declspec(dllimport) char *__cdecl strncpy(char *dst, const char *src, unsigned int count); // 0x3686e4 (__imp__strncpy)
#endif

// Unbound ActivLink / Net_session.c globals (provisional names):
extern int g_netSessionLocked;            // 0x314104
extern char g_netSessionPlayerList[];     // 0x3140e8
extern NetPlayerId g_netSessionHostId;    // 0x314118

// Unbound .data string symbols (provisional names; 0x210b6c has undecorated
// retail_source_path_00210b6c in config/bindings.json):
extern const char g_netSessionSourcePath[];         // 0x210b6c
extern const char g_netSessionJoinDuringLockFmt[];  // 0x210f74
extern const char g_netSessionPlayerAddedFmt[];     // 0x210f34
extern const char g_netSessionHostChangedFmt[];     // 0x210f14
extern const char g_netSessionHostFoundFmt[];       // 0x210ef0
extern const char g_netSessionAssignSlotFmt[];      // 0x210ed4
extern const char g_netSessionSlotAssignFailedMsg[]; // 0x210eac
extern const char g_netSessionDuplicatePlayerMsg[]; // 0x210e84

// Unbound ActivLink callees (provisional names):
void __fastcall NetSession_DestroyPlayer(NetPlayerId playerId);            // 0x190f10 (Net_session.c)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (List.c)
NetSessionPlayer *__fastcall ActivList_First(ActivListIterator *it);       // 0x195cf0 (List.c)
NetSessionPlayer *__fastcall ActivList_Next(ActivListIterator *it);        // 0x195d50 (List.c)
void __fastcall ActivList_Append(void *list, NetSessionPlayer *record);    // 0x195c40 (List.c)
int __fastcall NetSession_CanAssignSlots();                                // 0x1921a0
int __fastcall NetSession_ConsoleIsHost();                                 // 0x191d00 (asserted as NET_SESSION_console_ishost)
int __fastcall NetSlot_FindPlayerSlot(NetPlayerId playerId);               // 0x1901d0 (Net_slot.c)
int __fastcall NetSlot_IsOpen(int slot);                                   // 0x18fed0 (Net_slot.c)
void __fastcall NetSlot_Claim(int slot);                                   // 0x18fff0 (Net_slot.c)
void __fastcall NetSlot_SetPlayerId(int slot, NetPlayerId playerId);       // 0x190360 (Net_slot.c)
void __fastcall Net_BroadcastSlots();                                      // 0x18ef20
}

static inline void NetAddress_Copy(NetAddress *dst, const NetAddress *src) {
    dst->low = src->low;
    dst->high = src->high;
    dst->tail = src->tail;
}

extern "C" void __fastcall NetSession_AddPlayer(NetSessionAddPlayerPacket *packet) {
    ActivListIterator it;
    int found = 0;

    if (g_netSessionLocked) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 926;
        Game_Report(
            2,
            DR_STR(g_netSessionJoinDuringLockFmt, "Player %d attempted to join during lock"),
            packet->playerId);
        NetSession_DestroyPlayer(packet->playerId);
        return;
    }

    ActivList_InitIterator(&it, g_netSessionPlayerList);
    NetSessionPlayer *entry = ActivList_First(&it);
    while (entry) {
        if (entry->playerId == packet->playerId) {
            found = 1;
            break;
        }
        entry = ActivList_Next(&it);
    }

    if (!found) {
        NetSessionPlayer *record = (NetSessionPlayer *)Game_Allocate(sizeof(NetSessionPlayer));
        record->playerId = packet->playerId;
        record->state = 0;
        strncpy(record->name, packet->name, 16);
        NetAddress_Copy(&record->address, &packet->address);

        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 960;
        unsigned char *addrBytes = (unsigned char *)&record->address;
        Game_Report(
            32768,
            DR_STR(g_netSessionPlayerAddedFmt, "Player Added to session (%d) %s [%02x:%02x:%02x:%02x:%02x:%02x]"),
            record->playerId,
            record->name,
            addrBytes[0],
            addrBytes[1],
            addrBytes[2],
            addrBytes[3],
            addrBytes[4],
            addrBytes[5]);

        ActivList_Append(g_netSessionPlayerList, record);

        if (g_netSessionHostId) {
            if (record->playerId < g_netSessionHostId) {
                g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
                g_reportLine = 970;
                Game_Report(
                    32768,
                    DR_STR(g_netSessionHostChangedFmt, "Old Host [%d] -> New Host [%d]"),
                    g_netSessionHostId,
                    record->playerId);
                g_netSessionHostId = record->playerId;
            }
        } else {
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 976;
            Game_Report(
                32768,
                DR_STR(g_netSessionHostFoundFmt, "At long last a host is found [%d]"),
                record->playerId);
            g_netSessionHostId = record->playerId;
        }

        int canAssign = NetSession_CanAssignSlots();
        if (canAssign & NetSession_ConsoleIsHost()) {
            int slot = 0;
            int assigned = 0;
            if (NetSlot_FindPlayerSlot(record->playerId) == -1) {
                for (; slot < 8; ++slot) {
                    if (NetSlot_IsOpen(slot)) {
                        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
                        g_reportLine = 994;
                        Game_Report(
                            32768,
                            DR_STR(g_netSessionAssignSlotFmt, "Assigning slot %d to [%d]"),
                            slot,
                            record->playerId);
                        assigned = 1;
                        NetSlot_Claim(slot);
                        NetSlot_SetPlayerId(slot, record->playerId);
                        Net_BroadcastSlots();
                        break;
                    }
                }
                if (!assigned) {
                    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
                    g_reportLine = 1008;
                    Game_Report(
                        1,
                        DR_STR(g_netSessionSlotAssignFailedMsg, "Could not assign a slot to player!!!"));
                    NetSession_DestroyPlayer(packet->playerId);
                    return;
                }
            }
        }
    } else {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1018;
        Game_Report(
            2,
            DR_STR(g_netSessionDuplicatePlayerMsg, "Duplicate player ID added to session"));
    }
}
