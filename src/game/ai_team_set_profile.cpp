#include "squad.h"

struct MatchProfile {
    unsigned char unknown00[0x8c];
    void *buildPlan;
    const int *creditWeights;
    const int *creditLimits;
};

extern "C" {
// Claimed callees in config/claims.json:
// - 0x4f6f0: clears team->aibuild owner slot (src/aibuild_assign_owner_slot.cpp)
// - 0x4edd0: applies team credit weights and limits (src/aibuild_credit_weights.cpp)
// - 0x4f6b0: assigns team->aibuild owner slot (src/aibuild_assign_owner_slot.cpp)
// - 0x5b900: recalculates AIMatch per-team unit weights (src/ai_match.cpp)
void __fastcall provisional_Aibuild_c_routine_at_0x4f6f0(SquadOwner *team);
void __fastcall provisional_Aibuild_c_routine_at_0x4edd0(SquadOwner *team,
                                                         const int *weights,
                                                         const int *limits);
void __fastcall provisional_Aibuild_c_routine_at_0x4f6b0(SquadOwner *team, void *buildPlan);
void __fastcall AIMatch_SetTeamWeights(SquadOwner *team);

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x77cd0 (67 B, Ai_team.c; legacy binding @credits_helper_01@8).
void __fastcall AiTeam_SetProfile(SquadOwner *team, MatchProfile *profile) {
    if (team->profile)
        provisional_Aibuild_c_routine_at_0x4f6f0(team);
    team->profile = profile;
    provisional_Aibuild_c_routine_at_0x4edd0(team, profile->creditWeights, profile->creditLimits);
    provisional_Aibuild_c_routine_at_0x4f6b0(team, team->profile->buildPlan);
    AIMatch_SetTeamWeights(team);
}
}
