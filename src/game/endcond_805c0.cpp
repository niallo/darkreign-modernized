// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x805c0, 0x805e8) (40 bytes).
// Proposed semantic name: Endcond_GetRemainingTime (queue symbol: sub_805c0).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (strings at 0x8050b..0x8059d,
// adjacent to Endcond_SetTeamPath at 0x80650).
// Returns the remaining time-limit ticks for the given team's win-condition
// table (clamped to 0), or -1 if the team has no table or no time limit.

struct EndcondTeamCondition {
    void *states;         // +0x00
    int reserved_04;      // +0x04
    int elapsedTicks;     // +0x08
    int timeLimitTicks;   // +0x0c
    char *description;    // +0x10
};

extern "C" {
extern EndcondTeamCondition *g_endcondWinConditions[]; // RVA 0x319230 (alias of _data_319230)
}

extern "C" int __fastcall Endcond_GetRemainingTime(int team) {
    EndcondTeamCondition *table = g_endcondWinConditions[team];
    if (table == 0) {
        return -1;
    }
    if (table->timeLimitTicks == 0) {
        return -1;
    }
    int remaining = table->timeLimitTicks - table->elapsedTicks;
    if (remaining < 0) {
        remaining = 0;
    }
    return remaining;
}
