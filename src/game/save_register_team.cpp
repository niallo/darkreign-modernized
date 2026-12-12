// GOG 2.1.0.46 DKREIGN.EXE RVA 0x81090..0x811dc.
// Prior entry name: provisional_sub_81090 / @provisional_81090@4.
// This save type "team" (tag 0x89, size 0x1028) is distinct from
// include/team_data.h's 0x274-byte TeamData runtime record.
// Field roles below are inferred from save descriptor tags; original names
// and the contents of the unvisited scalar storage remain unknown.
#include "save_team_record.h"
extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
// Semantic alias proposed for existing @provisional_80f20@4 at RVA 0x80f20.
extern "C" void __fastcall Save_RegisterAiBuild(void *record);
extern "C" void __fastcall Save_RegisterTeam(SaveTeamRecord *team) {
    Save_RegisterPointer(&team->unitHead, team->unitHead, 0x6e);
    Save_RegisterPointer(&team->unitCurrent, team->unitCurrent, 0x6e);
    Save_RegisterPointer(&team->unitTail, team->unitTail, 0x6e);
    Save_RegisterPointer(&team->squadPrimaryHead, team->squadPrimaryHead, 0x7b);
    Save_RegisterPointer(&team->squadPrimaryCurrent, team->squadPrimaryCurrent, 0x7b);
    Save_RegisterPointer(&team->squadPrimaryTail, team->squadPrimaryTail, 0x7b);
    Save_RegisterPointer(&team->squadSecondaryHead, team->squadSecondaryHead, 0x7b);
    Save_RegisterPointer(&team->squadSecondaryCurrent, team->squadSecondaryCurrent, 0x7b);
    Save_RegisterPointer(&team->squadSecondaryTail, team->squadSecondaryTail, 0x7b);
    Save_RegisterPointer(&team->aiPlayer, team->aiPlayer, 0x56);
    Save_RegisterPointer(&team->validGoals, team->validGoals, 0x78);
    Save_RegisterPointer(&team->goodMatches, team->goodMatches, 0x7a);
    Save_RegisterPointer(&team->mapGridSortList, team->mapGridSortList, 0x72);
    Save_RegisterPointer(&team->squadMatchingSortList, team->squadMatchingSortList, 0x74);
    Save_RegisterPointer(&team->opaqueHead, team->opaqueHead, 0x01);
    Save_RegisterPointer(&team->opaqueCurrent, team->opaqueCurrent, 0x01);
    Save_RegisterPointer(&team->opaqueTail, team->opaqueTail, 0x01);
    Save_RegisterPointer(&team->opaqueOwner, team->opaqueOwner, 0x01);
    Save_RegisterPointer(&team->opaqueContext, team->opaqueContext, 0x01);
    Save_RegisterAiBuild(team->aiBuild);
    Save_RegisterPointer(&team->opaqueExtension, team->opaqueExtension, 0x01);
}
