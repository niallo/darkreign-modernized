// LP64 override for src/tactics_victory.cpp (Tactics_CheckVictory).
// Uses LP64 TeamData field offsets:
//   - i386 +0xf8  (building list head) -> unknownE0 + 48 (void *)
//   - i386 +0x108 (unit count)         -> unknownE0 + 68 (int)
//   - i386 +0x23c (team won flag)      -> unknown210 + 0x2c (int)
#include "team_data.h"
#include "game_report.h"
#include <stdlib.h>
#include <string.h>

extern "C" {
extern unsigned char slot_34f162;
extern int g_runMode;
extern void *victoryEffect, *defeatEffect;
extern const char victoryFile[], lossFile[];
int __fastcall findWinner(int *);
int __fastcall Team_GetRelationship(int, int);
int __fastcall NetSession_IsActive();
void __fastcall provisional_Net_c_routine_at_0x18f940();
void __fastcall recordOutcome(int);
void __fastcall Gamemsg_Play(void *);
void __fastcall showOutcome(int);
int dr_sdl_video_is_headless(void);
}

#define SHARES_VICTORY(first, winner) \
    ((first) == (winner) || \
     (Team_GetRelationship((first), (winner)) == 4 && \
      Team_GetRelationship((winner), (first)) == 4))

static inline int teamUnitCount(int team) {
    int val = 0;
    memcpy(&val, g_teamData[team].unknownE0 + 68, sizeof(val));
    return val;
}

static inline void *teamBuildingHead(int team) {
    void *ptr = 0;
    memcpy(&ptr, g_teamData[team].unknownE0 + 48, sizeof(ptr));
    return ptr;
}

static inline void setTeamWonFlag(int team, int val) {
    memcpy(g_teamData[team].unknown210 + 0x2c, &val, sizeof(val));
}

extern "C" int g_drMissionWonOutcome = 0;

extern "C" void __fastcall Tactics_CheckVictory() {
    int winner = 0;
    extern int g_viewTeam;
    int team;
    int ended = 0;
    int won;
    if (slot_34f162 && findWinner(&winner) == 1) {
        ended = 1;
        won = SHARES_VICTORY(g_viewTeam, winner);
        g_reportFile = victoryFile;
        g_reportLine = 2684;
        Game_Report(4, "Team %d victory. (%s)", winner,
            won ? "you share in the spoils" : "you signed up with the wrong crowd");
    } else if (!NetSession_IsActive() && !teamUnitCount(g_viewTeam) &&
               !teamBuildingHead(g_viewTeam)) {
        ended = 1;
        won = 0;
        g_reportFile = lossFile;
        g_reportLine = 2695;
        Game_Report(4, "Single player loss - no units or buildings.");
    } else {
        won = winner;
    }

    for (team = 0; team < 8; ++team)
        setTeamWonFlag(team, SHARES_VICTORY(team, winner));

    if (ended) {
        g_drMissionWonOutcome = won ? 1 : 0;
        if (NetSession_IsActive())
            provisional_Net_c_routine_at_0x18f940();
        recordOutcome(won);
        Gamemsg_Play(won ? victoryEffect : defeatEffect);
        if (dr_sdl_video_is_headless() && !getenv("DR_TEST_OUTCOME_DIALOG")) {
            g_runMode = 6;
        } else {
            showOutcome(won);
            g_runMode = 4;
        }
    }
}
