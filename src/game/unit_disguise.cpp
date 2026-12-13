// Include the complete recovered Unitmove.c translation unit for codegen.
#include "unit.h"
#include "unit_type.h"
#include "unit_part.h"
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
#include "part_type.h"
#include "unit_part_draw.h"
#include "team.h"

extern "C" {
extern const char disguiseUnit[], disguiseType[], disguiseTeam[], disguisePartCount[];
extern const char retail_source_path_001d5c18[], retail_source_path_001d5c4c[];
extern const char retail_source_path_001d5ca0[], retail_source_path_001d5bec[];
void __fastcall provisional_sub_67a20(UnitPart *part, int team);
void __fastcall UnitPart_SetDrawInfo(UnitPart *part, const PartDrawInfo *info);
void __fastcall Unit_UpdateShadowDisplay(SquadMember *unit);
}

extern "C" void __fastcall Unit_ApplyDisguise(SquadMember *unit, UnitType *type, int team) {
    if (!unit)
        Game_Assert(1692, retail_source_path_001d5c18, disguiseUnit);
    if (!type)
        Game_Assert(1693, retail_source_path_001d5c4c, disguiseType);
    if (team < 0 || team >= 9)
        Game_Assert(1694, retail_source_path_001d5ca0, disguiseTeam);

    for (int i = 0; i < 9; ++i) {
        if (i == unit->teamIndex || Team_HasMutualRelationship(unit->teamIndex, i, 4) ||
            unit->visibleToTeam[i])
            unit->displayTeamForViewer[i] = unit->teamIndex;
        else
            unit->displayTeamForViewer[i] = static_cast<unsigned char>(team);
    }

    if (unit->type->partinfo.count != type->partinfo.count)
        Game_Assert(1638, retail_source_path_001d5bec, disguisePartCount);
    int partIndex = 0;
    for (UnitPart *part = unit->parts; part; part = part->next, ++partIndex) {
        provisional_sub_67a20(part, team);
        UnitPart_SetDrawInfo(part, reinterpret_cast<const PartDrawInfo *>(type->partinfo.types[partIndex]->unknown00 + 0x10));
    }
    Unit_UpdateShadowDisplay(unit);
    unit->specialMode = 2;
    unit->disguiseTeam = team;
}
