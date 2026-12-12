// LP64 override for src/ai_squad_plan_reset_state.cpp (AiSquadPlan_ResetState).
// Places AiSquadPlan state flags at LP64 offsets 3968..4044 (avoiding grassfire
// grids at 152..191 and aibuild at 236..2000).

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[3940];
    int planActive;        // +3940 (flagA4)
    int squadPlanComplete; // +3944 (flagA8)
    int planPhase;         // +3948 (flagAC)
    int targetCount;       // +3952 (flagB0)
    unsigned char pad3956[3968 - 3956];
    int matchCount;        // +3968 (squadsPrepared)
    int selectedCount;     // +3972 (priorityTargetsReady)
    int pendingCount;      // +3976 (matchScoresReady)
    int assignedCount;     // +3980 (matchTableReady)
    int reservedCount;     // +3984 (assignmentsReady)
    int remainingAssigned; // +3988
    int planRetryCount;    // +3992 (flagCC)
    unsigned char unknownD0[4036 - 3996];
    int planTimer;         // +4036 (allocatedWeight)
#else
    unsigned char unknown00[0xa4];
    int planActive;        // +0xa4
    int squadPlanComplete; // +0xa8
    int planPhase;         // +0xac
    int targetCount;       // +0xb0
    int matchCount;        // +0xb4
    int selectedCount;     // +0xb8
    int pendingCount;      // +0xbc
    int assignedCount;     // +0xc0
    int reservedCount;     // +0xc4
    int remainingAssigned; // +0xc8
    int planRetryCount;    // +0xcc
    unsigned char unknownD0[0x18];
    int planTimer;         // +0xe8
#endif
};

extern "C" void __fastcall AiSquadPlan_ResetState(AiTeamPlanState *team) {
    team->planActive = 0;
    team->squadPlanComplete = 0;
    team->planPhase = 0;
    team->targetCount = 0;
    team->matchCount = 0;
    team->selectedCount = 0;
    team->pendingCount = 0;
    team->assignedCount = 0;
    team->reservedCount = 0;
    team->remainingAssigned = 0;
    team->planRetryCount = 0;
    team->planTimer = 0;
}
