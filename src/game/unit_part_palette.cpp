#include "building_id.h"
#include "unit_full.h"
#include "unit_part.h"
#include "team_data.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UnitPart_SetPalette(UnitPart *part, unsigned palette);
extern int g_viewTeam;

extern const char g_updatePartPaletteCondition[] = "u";
extern const char g_updatePartPaletteFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
}

struct UnitPaletteOverride {
    int mode;
    int team;
};

// The remaining UNIT layout exposes these fields through its opaque spans.
static inline const UnitPaletteOverride &unitPaletteOverride(const SquadMember *unit) {
    return *reinterpret_cast<const UnitPaletteOverride *>(&unit->specialMode);
}

static inline BuildId *unitPaletteBuildIds(SquadMember *unit) {
    return &unit->sourceBuilding;
}

extern "C" void __fastcall Unit_UpdatePartPalette(SquadMember *unit) {
    unsigned palette = g_teamData[unit->teamIndex].palette;
    if (!unit)
        Game_Assert(2234, g_updatePartPaletteFile, g_updatePartPaletteCondition);
    if (unitPaletteOverride(unit).mode != 2) {
        Building *building = BuildId_Get(&unit->destinationBuilding);
        if (building && Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4) &&
            (building->state == 9 || building->state == 10)) {
            palette = 10;
        } else if (unit->field08 == 4 &&
                   Team_HasMutualRelationship(unit->teamIndex, g_viewTeam, 4)) {
            building = BuildId_Get(unitPaletteBuildIds(unit));
            if (building && (building->state == 9 || building->state == 10))
                palette = 10;
        }
    } else {
        palette = g_teamData[unitPaletteOverride(unit).team].palette;
    }
    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_SetPalette(part, palette);
}
