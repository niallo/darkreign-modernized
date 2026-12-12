// LP64 override for src/ai_89000.cpp (Ai_NotifyUnitBuilt, RVA 0x89000).
// Uses canonical LP64 UnitType (unit_type.h: prereqId=4066) and SquadMember (unit.h).
#include "team_data.h"
#include "unit.h"
#include "unit_type.h"
#include <stddef.h>

struct AiTeam {
    int team;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(UnitType, prereqId) == 4066, "LP64 UnitType::prereqId");
#endif

extern "C" {
extern AiTeam **creditTeams;

void __fastcall Aibuild_CompletePendingUnit(int team, int prereqType);
void __fastcall Ai_RegisterUnitParticipation(SquadMember *unit);

void __fastcall Ai_NotifyUnitBuilt(SquadMember *unit)
{
    unsigned char team = unit->teamIndex;
    if (g_teamData[team].type == 2) {
        Aibuild_CompletePendingUnit(creditTeams[team]->team, unit->type->prereqId);
        Ai_RegisterUnitParticipation(unit);
    }
}
}
