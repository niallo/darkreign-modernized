#include "unit.h"

// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x6d3a0, 0x6d3a8).
// Names follow existing bindings; original source names remain unestablished.
// The shared owner is src/unitmisc.cpp; no private layout is needed here.
extern "C" void __fastcall Unit_ChangeTeam(SquadMember *, int, int);

extern "C" void __fastcall ChangeUnitTeam(SquadMember *unit, int team) {
    Unit_ChangeTeam(unit, team, 0);
}
