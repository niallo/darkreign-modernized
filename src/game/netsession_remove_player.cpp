// LP64 override for src/netsession_remove_player.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x191ad0, 0x191c40) (368 bytes).
// Provisional symbol: provisional_sub_191ad0 -> semantic name: NetSession_RemovePlayer.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Caller evidence: 0x18ccfa passes &packet in ECX right after 0x18ccec (NetSession_AddPlayer).
// Original symbol, helper names, and aggregate type names are provisional;
// field layouts and calling conventions follow observed retail accesses and callers.

#include "game_report.h"
#include "retail_strings.h"

typedef unsigned short NetPlayerId;
typedef unsigned int U32;

struct NetSessionRemovePlayerPacket {
    NetPlayerId playerId;
};

struct NetSessionPlayer {
    NetPlayerId playerId;
    unsigned short reserved;
    U32 state;
    char name[16];
    unsigned char address[10];
};

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

struct NetEventInfo {
    int type;
    unsigned char payload[32];
};

extern "C" {
// Bound / claimed symbols on origin/main:
//   g_reportFile (0x327608), g_reportLine (0x32772c), Game_Report (0x61c90) via game_report.h
extern const char g_netSessionSourcePath[];         // 0x210b6c (_g_netSessionSourcePath)
extern char g_netSessionPlayerList[];               // 0x3140e8 (_g_netSessionPlayerList)
NetPlayerId __fastcall Net_GetLocalPlayerId();      // 0x191d10 (@Net_GetLocalPlayerId@0)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (@ActivList_InitIterator@8)
NetSessionPlayer *__fastcall ActivList_First(ActivListIterator *it);       // 0x195cf0 (@ActivList_First@4)
NetSessionPlayer *__fastcall ActivList_Next(ActivListIterator *it);        // 0x195d50 (@ActivList_Next@4)
int __fastcall NetSession_CanAssignSlots();         // 0x1921a0 (@NetSession_CanAssignSlots@0)
int __fastcall NetSlot_FindPlayerSlot(NetPlayerId playerId); // 0x1901d0 (@NetSlot_FindPlayerSlot@4)
int __fastcall NetSession_ConsoleIsHost();          // 0x191d00 (@NetSession_ConsoleIsHost@0)

// Unbound symbols (or semantic alias for claimed 0x193ee0) needing binding review:
extern int g_netSessionPlayersChanged;              // 0x313f20 (.data)
extern const char g_netSessionKickedMsg[];          // 0x211028 (.data)
extern const char g_netSessionPlayerRemovedFmt[];   // 0x210fe4 (.data)
extern const char g_netSessionNoValidSlotFmt[];     // 0x210fb4 (.data)
extern const char g_netSessionSlotFreedFmt[];       // 0x210f9c (.data)

void __fastcall Net_InvokeKickCallback();           // 0x18ee90
void __fastcall ActivList_RemoveCurrent(ActivListIterator *it); // 0x195e20 (List.c)
int __fastcall NetRound_IsActive();                 // 0x193bd0 (Net_round.c)
void __fastcall NetRound_DropNodes();               // 0x193ee0 (Net_round.c; claimed as @provisional_sub_193ee0@0)
void __fastcall Igievnt_NotifyNetworkEvent(NetEventInfo *info); // 0xc0580 (Igievnt.c)
void __fastcall NetSlot_Reset(int slot);            // 0x18ff90 (Net_slot.c)
}

extern "C" void __fastcall NetSession_RemovePlayer(NetSessionRemovePlayerPacket *packet) {
    ActivListIterator it;
    NetEventInfo event;

    if (Net_GetLocalPlayerId() == packet->playerId) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1034;
        Game_Report(
            32768,
            DR_STR(g_netSessionKickedMsg, "I've been kicked out of the session !!!"));
        Net_InvokeKickCallback();
    }

    ActivList_InitIterator(&it, g_netSessionPlayerList);
    NetSessionPlayer *entry = ActivList_First(&it);
    while (entry) {
        if (packet->playerId == entry->playerId) {
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 1053;
            Game_Report(
                32768,
                DR_STR(g_netSessionPlayerRemovedFmt, "Player Removed from session (%d) %s [%02x:%02x:%02x:%02x:%02x:%02x]"),
                entry->playerId,
                entry->name,
                entry->address[0],
                entry->address[1],
                entry->address[2],
                entry->address[3],
                entry->address[4],
                entry->address[5]);
            ActivList_RemoveCurrent(&it);
            break;
        }
        entry = ActivList_Next(&it);
    }

    if (NetSession_CanAssignSlots()) {
        int slot = NetSlot_FindPlayerSlot(packet->playerId);
        if (slot == -1) {
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 1067;
            Game_Report(
                1,
                DR_STR(g_netSessionNoValidSlotFmt, "No valid slot found for the ID [%d] specified"),
                packet->playerId);
        } else {
            if (NetRound_IsActive() && NetSession_ConsoleIsHost()) {
                NetRound_DropNodes();
                event.type = 2;
                Igievnt_NotifyNetworkEvent(&event);
            }
            NetSlot_Reset(slot);
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 1083;
            Game_Report(
                32768,
                DR_STR(g_netSessionSlotFreedFmt, "Slot %d now freed up"),
                slot);
        }
    }

    g_netSessionPlayersChanged = 1;
}
