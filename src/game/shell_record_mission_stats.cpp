#include <stddef.h>
#include <string.h>
#include "team_data.h"

// Clean-room recovery of Shell_RecordMissionStats (GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x186e40, 0x186ee2), 162 bytes, queue symbol: @provisional_sub_186e40@0).
//
// Called from Tactics.c (RVA 0xf40b) at the end of a match before
// CloseGameSpecifics(). Snapshots currentMissionId and side into the summary
// fields of headerSettings (RVA 0x20c220) and copies per-team match statistics
// and team names for teams 0..7 from g_teamData (RVA 0x3611a0) into
// headerSettings.stats[0..7] (RVA 0x20c298).

extern "C" {

struct ShellTeamStatsEntry {
    int teamStatus;         // +0x00 (copied from TeamData+0x04)
    int side;               // +0x04 (copied from TeamData+0x10c)
    int waterCollected;     // +0x08 (copied from TeamData+0x228)
    int taelonCollected;    // +0x0c (copied from TeamData+0x22c)
    int unitsCreated;       // +0x10 (copied from TeamData+0x220)
    int buildingsCreated;   // +0x14 (copied from TeamData+0x224)
    int unitsLost;          // +0x18 (copied from TeamData+0x218)
    int buildingsLost;      // +0x1c (copied from TeamData+0x21c)
    int unitsDestroyed;     // +0x20 (copied from TeamData+0x210)
    int buildingsDestroyed; // +0x24 (copied from TeamData+0x214)
    char name[64];          // +0x28 .. +0x67 (strncpy from TeamData+0x08, 64)
};

typedef char DrShellTeamStatsEntrySizeCheck[sizeof(ShellTeamStatsEntry) == 0x68 ? 1 : -1];

struct ShellStatsHeaderSettings {
    unsigned char pad00[0x28];
    int currentMissionId;           // +0x28 (0x20c248)
    int side;                       // +0x2c (0x20c24c)
    unsigned char pad30[0x40];
    int statsMissionId;             // +0x70 (0x20c290)
    int statsSide;                  // +0x74 (0x20c294)
    ShellTeamStatsEntry stats[8];   // +0x78 (0x20c298 .. 0x20c5d7)
};

struct TeamStatsRecord {
    int type;                       // +0x000
    int teamStatus;                 // +0x004 (TeamData::value04)
    char name[0x10];                // +0x008 (NUL-terminated team name)
#ifdef DR_PORT_LP64
    unsigned char pad18[296 - 0x18];
    int side;                       // +0x10c (LP64: 296)
    unsigned char pad110[800 - 300];
#else
    unsigned char pad18[0xf4];      // +0x018 .. +0x10b
    int side;                       // +0x10c (TeamData::side)
    unsigned char pad110[0x100];    // +0x110 .. +0x20f
#endif
    int unitsDestroyed;             // +0x210 (LP64: 800, TeamData::unknown210 + 0x00)
    int buildingsDestroyed;         // +0x214 (LP64: 804, TeamData::unknown210 + 0x04)
    int unitsLost;                  // +0x218 (LP64: 808, TeamData::unknown210 + 0x08)
    int buildingsLost;              // +0x21c (LP64: 812, TeamData::unknown210 + 0x0c)
    int unitsCreated;               // +0x220 (LP64: 816, TeamData::unknown210 + 0x10)
    int buildingsCreated;           // +0x224 (LP64: 820, TeamData::unknown210 + 0x14)
    int waterCollected;             // +0x228 (LP64: 824, TeamData::unknown210 + 0x18)
    int taelonCollected;            // +0x22c (LP64: 828, TeamData::unknown210 + 0x1c)
#ifdef DR_PORT_LP64
    unsigned char pad230[904 - (800 + 32)];
#else
    unsigned char pad230[0x44];     // +0x230 .. +0x273
#endif
};

#ifdef DR_PORT_LP64
static_assert(sizeof(TeamStatsRecord) == sizeof(TeamData), "TeamStatsRecord LP64 stride");
static_assert(offsetof(TeamStatsRecord, side) == offsetof(TeamData, side), "TeamStatsRecord side LP64 offset");
static_assert(offsetof(TeamStatsRecord, unitsDestroyed) == offsetof(TeamData, unknown210), "TeamStatsRecord unknown210 LP64 offset");
#else
typedef char DrTeamStatsRecordSizeCheck[sizeof(TeamStatsRecord) == 0x274 ? 1 : -1];
#endif

extern ShellStatsHeaderSettings headerSettings; // RVA 0x20c220 (_headerSettings)
static inline const TeamStatsRecord *teamStatsView() {
    return reinterpret_cast<const TeamStatsRecord *>(g_teamData);
}

void __fastcall Shell_RecordMissionStats(void)
{
    int i;
    const TeamStatsRecord *teams = teamStatsView();

    headerSettings.statsMissionId = headerSettings.currentMissionId;
    headerSettings.statsSide = headerSettings.side;

    for (i = 0; i < 8; i++) {
        headerSettings.stats[i].teamStatus = teams[i].teamStatus;
        headerSettings.stats[i].side = teams[i].side;
        headerSettings.stats[i].waterCollected = teams[i].waterCollected;
        headerSettings.stats[i].taelonCollected = teams[i].taelonCollected;
        headerSettings.stats[i].unitsCreated = teams[i].unitsCreated;
        headerSettings.stats[i].buildingsCreated = teams[i].buildingsCreated;
        headerSettings.stats[i].unitsLost = teams[i].unitsLost;
        headerSettings.stats[i].buildingsLost = teams[i].buildingsLost;
        headerSettings.stats[i].unitsDestroyed = teams[i].unitsDestroyed;
        headerSettings.stats[i].buildingsDestroyed = teams[i].buildingsDestroyed;
        strncpy(headerSettings.stats[i].name, teams[i].name, 64);
    }
}

} // extern "C"
