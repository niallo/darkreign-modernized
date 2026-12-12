#pragma once

#include "dr_types.h"
#include "projectile.h"
#include "team_data.h"
#include "unit_area_iterator.h"

// Additive area-cluster provider header (Iterate.c / Unitact.c).
// Preserves include/unit_area_iterator.h and include/unit_state.h untouched so
// existing behavioral callers (src/unitact_find_damaged_ally_target.cpp,
// src/unitact_find_service_unit_target.cpp, src/unit_update_team_visibility.cpp)
// do not suffer VC4.2 symbol-table hash drift.
//
// Reconciled contracts:
// - UnitAreaIterator_Start (RVA 0x6b820, @UnitAreaIterator_Start@32, 306 B):
//   __fastcall with 6 stack args (ret 0x18); clamps [minX..maxX]/[minY..maxY]
//   against g_mapWidth (0x1e5a7c) / g_mapHeight (0x1e5a80), indexes
//   g_teamData[team].relationships[currentTeam] (TeamData+0x20, 0x3611c0,
//   stride 0x274), and delegates initial cell scan to UnitAreaIterator_SeekFirst.
// - UnitAreaIterator_SeekFirst (RVA 0x6b960, @UnitAreaIterator_SeekFirst@4, 258 B):
//   sole direct callee of UnitAreaIterator_Start at 0x6b940; walks g_mapgridRows
//   (0x1ce46c) cell heads (+0x48, column stride 0x75c) and MapgridUnit::nextInCell.
// - UnitAct_CountThreatsAndSelectTarget (RVA 0xa3580,
//   @UnitAct_CountThreatsAndSelectTarget@16, 527 B, Unitact.c line 3821):
//   scans enemy units via UnitAreaIterator_Start / UnitAreaIterator_Next,
//   checks engagement via UnitAct_CanEngageTarget (0x41590) and range/shot
//   eligibility via Unit_CheckShotCandidateDefault (0x41550).

DR_I386_SIZE_CHECK(DrAreaTeamDataSizeCheck, sizeof(TeamData) == 0x274);
DR_I386_SIZE_CHECK(DrAreaProjectileTargetSizeCheck, sizeof(ProjectileTarget) == 0x14);

extern "C" {
void __fastcall UnitAreaIterator_SeekFirst(UnitAreaIterator *iterator);
int __fastcall UnitAct_CountThreatsAndSelectTarget(
    Unit *unit, int x, int y, ProjectileTarget *outTarget);
}
