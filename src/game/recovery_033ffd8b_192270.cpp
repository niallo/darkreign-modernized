// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x192270, 0x1926ee) (1150 bytes).
// Symbol: @NetSession_HandlePlayerInfo@8 (bound in config/bindings.json at 0x192270).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// assertion at line 1565 ("NET_SESSION_console_ishost()") and Game_Report sites at
// lines 1570, 1580, 1595, 1602, 1608, 1617, 1627, 1637, 1647, 1657, 1667, 1677, 1689.
// Caller evidence: 0x18f570 (tail-jump) and 0x190355 (passes local playerId in ECX
// and &g_netLocalPlayerInfo in EDX).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.
// Note: Retail line 1647 (team change check) logs "Slot %d : Launch Status now %d"
// with info->launchStatus (original copy-paste quirk in Net_session.c), preserved here.

#include "game_report.h"
#include "retail_strings.h"

struct NetSlotInfo {
    unsigned short playerId;        // +0x00
    unsigned char state : 3;        // +0x02 bits 0..2
    unsigned char launchStatus : 1; // +0x02 bit 3 (0x08)
    unsigned char clearance : 2;    // +0x02 bits 4..5 (0x30)
    unsigned char haveMap : 1;      // +0x02 bit 6 (0x40)
    unsigned char reservedFlags : 1;// +0x02 bit 7 (0x80)
    unsigned char color : 4;        // +0x03 bits 0..3 (0x0f)
    unsigned char colorReserved : 4;// +0x03 bits 4..7
    unsigned char handicap : 6;     // +0x04 bits 0..5 (0x3f)
    unsigned char handicapRes : 2;  // +0x04 bits 6..7
    unsigned char relations[8];     // +0x05..+0x0c
    signed char side : 4;           // +0x0d bits 0..3
    signed char team : 4;           // +0x0d bits 4..7
    signed char group : 5;          // +0x0e bits 0..4
    signed char groupReserved : 3;  // +0x0e bits 5..7
    unsigned char reserved;         // +0x0f
};

extern "C" {
// Bound / claimed symbols:
//   g_reportFile (0x327608), g_reportLine (0x32772c), Game_Report (0x61c90) via game_report.h
extern int g_netSessionLocked;                         // 0x314104
extern const char g_netSessionSourcePath[];            // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];   // 0x210a9c

// Unbound .data string symbols in Net_session.c (provisional semantic names):
extern const char g_netSessionIgnorePlayerInfoLockoutMsg[]; // 0x211248
extern const char g_netSessionSlotNotFoundFmt[];            // 0x211220
extern const char g_netSessionPlayerIdChangeFmt[];          // 0x2111f0
extern const char g_netSessionPlayerTypeChangeFmt[];        // 0x2111bc
extern const char g_netSessionLaunchStatusNowFmt[];         // 0x21119c
extern const char g_netSessionClearanceNowFmt[];            // 0x211180
extern const char g_netSessionHaveMapNowFmt[];              // 0x211164
extern const char g_netSessionSideNowFmt[];                 // 0x21114c
extern const char g_netSessionTeamNowFmt[];                 // 0x211134
extern const char g_netSessionColorNowFmt[];                // 0x21111c
extern const char g_netSessionHandicapNowFmt[];             // 0x211100
extern const char g_netSessionRelationNowFmt[];             // 0x2110d8

// Claimed callees:
void __fastcall Game_Assert(int line, const char *file, const char *expr); // 0x28740
int __fastcall NetSession_ConsoleIsHost(void);                             // 0x191d00
int __fastcall NetSlot_FindPlayerSlot(unsigned short playerId);            // 0x1901d0
unsigned short __fastcall NetSlot_ReadPlayerId(int slot);                  // 0x1906e0
int __fastcall NetSlot_GetState(int slot);                                 // 0x1906f0
int __fastcall NetSlot_GetLaunchStatus(int slot);                          // 0x190700
unsigned char __fastcall Net_GetSlotClearance(int slot);                   // 0x190720
int __fastcall NetSlot_GetHaveMap(int slot);                               // 0x190730
signed char __fastcall NetSlot_GetSide(int slot);                          // 0x190750
signed char __fastcall NetSlot_GetTeam(int slot);                          // 0x190760
signed char __fastcall NetSlot_GetGroup(int slot);                         // 0x190770
unsigned char __fastcall NetSlot_GetColor(int slot);                       // 0x190780
unsigned char __fastcall NetSlot_GetHandicap(int slot);                    // 0x190790
unsigned char __fastcall NetSlot_GetRelationship(int slot, int otherSlot); // 0x1907a0
void __fastcall NetSlot_SetFlagBit3(int slot, int launchStatus);           // 0x1903e0
void __fastcall NetSlot_SetExpansionState(int slot, unsigned char clearance); // 0x190430
void __fastcall NetSlot_SetFlagBit6(int slot, int haveMap);                // 0x190480
void __fastcall NetSlot_SetLowAssignment(int slot, signed char side);      // 0x1904d0
void __fastcall NetSlot_SetHighAssignment(int slot, signed char team);     // 0x190510
void __fastcall NetSlot_SetGroup(int slot, signed char group);             // 0x190560
void __fastcall NetSlot_SetColor(int slot, unsigned char color);           // 0x1905a0
void __fastcall NetSlot_SetStartLocation(int slot, unsigned char handicap);// 0x1905e0
void __fastcall NetSlot_SetRelation(int slot, int otherSlot, unsigned char relation); // 0x190620
void __fastcall Net_BroadcastSlots(void);                                  // 0x18ef20

void __fastcall NetSession_HandlePlayerInfo(unsigned short playerId, NetSlotInfo *info) {
    int slot;
    int changed;
    int i;

    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_FILE_AT(
            1565,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }

    if (g_netSessionLocked) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1570;
        Game_Report(
            2,
            DR_STR(g_netSessionIgnorePlayerInfoLockoutMsg, "Ignoring Player information due to lockout!"));
        return;
    }

    slot = NetSlot_FindPlayerSlot(playerId);
    if (slot == -1) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1580;
        Game_Report(
            1,
            DR_STR(g_netSessionSlotNotFoundFmt, "Did not find a slot with that ID! [%d]"),
            playerId);
        return;
    }

    changed = 0;

    if (NetSlot_ReadPlayerId(slot) != info->playerId) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1595;
        Game_Report(
            1,
            DR_STR(g_netSessionPlayerIdChangeFmt, "Slot %d : Attempt to change player id [%d->%d]"),
            slot,
            NetSlot_ReadPlayerId(slot),
            info->playerId);
    }

    if (NetSlot_GetState(slot) != info->state) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1602;
        Game_Report(
            1,
            DR_STR(g_netSessionPlayerTypeChangeFmt, "Slot %d : Attempt to change player type [%d->%d]"),
            slot,
            NetSlot_GetState(slot),
            info->state);
    }

    if (NetSlot_GetLaunchStatus(slot) != info->launchStatus) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1608;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionLaunchStatusNowFmt, "Slot %d : Launch Status now %d"),
            slot,
            info->launchStatus);
        NetSlot_SetFlagBit3(slot, info->launchStatus);
    }

    if (Net_GetSlotClearance(slot) != info->clearance) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1617;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionClearanceNowFmt, "Slot %d : Clearance now %d"),
            slot,
            info->clearance);
        NetSlot_SetExpansionState(slot, info->clearance);
        changed = 1;
    }

    if (info->haveMap != NetSlot_GetHaveMap(slot)) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1627;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionHaveMapNowFmt, "Slot %d : HaveMap now %d"),
            slot,
            info->haveMap);
        NetSlot_SetFlagBit6(slot, info->haveMap);
        changed = 1;
    }

    if (NetSlot_GetSide(slot) != info->side) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1637;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionSideNowFmt, "Slot %d : Side now %d"),
            slot,
            info->side);
        NetSlot_SetLowAssignment(slot, info->side);
        changed = 1;
    }

    if (NetSlot_GetTeam(slot) != info->team) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1647;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionLaunchStatusNowFmt, "Slot %d : Launch Status now %d"),
            slot,
            info->launchStatus);
        NetSlot_SetHighAssignment(slot, info->team);
        changed = 1;
    }

    if (NetSlot_GetGroup(slot) != info->group) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1657;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionTeamNowFmt, "Slot %d : Team now %d"),
            slot,
            info->group);
        NetSlot_SetGroup(slot, info->group);
        changed = 1;
    }

    if (NetSlot_GetColor(slot) != info->color) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1667;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionColorNowFmt, "Slot %d : Color now %d"),
            slot,
            info->color);
        NetSlot_SetColor(slot, info->color);
        changed = 1;
    }

    if (NetSlot_GetHandicap(slot) != info->handicap) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 1677;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionHandicapNowFmt, "Slot %d : Handicap now %d"),
            slot,
            info->handicap);
        NetSlot_SetStartLocation(slot, info->handicap);
        changed = 1;
    }

    for (i = 0; i < 8; ++i) {
        if (NetSlot_GetRelationship(slot, i) != info->relations[i]) {
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 1689;
            Game_Report(
                0x8000,
                DR_STR(g_netSessionRelationNowFmt, "Slot %d : Relation with %d is now %d"),
                slot,
                i,
                info->relations[i]);
            NetSlot_SetRelation(slot, i, info->relations[i]);
            changed = 1;
        }
    }

    if (changed) {
        for (i = 0; i < 8; ++i) {
            NetSlot_SetFlagBit3(i, 0);
        }
    }

    Net_BroadcastSlots();
}

} // extern "C"
