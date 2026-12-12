// LP64 override for src/ai_match.cpp.
// Aligns MatchProfile::unitMultiplier (+176 = 0xb0) with port/overrides/aip.cpp::force_match_multiplier.
#include <stddef.h>
#include <stdlib.h>

#include "ai_match.h"
#include "squad.h"
#include "unit.h"
#include "unit_type.h"
#include "unitinit.h"

struct MatchProfile {
#ifdef DR_PORT_LP64
    unsigned char unknown00[176];
#else
    unsigned char unknown00[0xa0];
#endif
    float unitMultiplier[200];
};

#ifdef DR_PORT_LP64
static_assert(offsetof(MatchProfile, unitMultiplier) == 176, "LP64 Aip::force_match_multiplier");
#endif

struct MatchWeights {
    float baseSlopes[200];
    float baseOffsets[200];
    float slopes[9][200];
    float offsets[9][200];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MatchWeights g_matchWeights;

extern const char g_weightUnitCondition[] = "the_unit";
extern const char g_weightUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_weightTypeCondition[] = "the_unit->type";
extern const char g_weightTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_weightTeamCondition[] = "the_team";
extern const char g_weightTeamFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_weightTypeLowerCondition[] = "unit_type >= 0";
extern const char g_weightTypeLowerFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_weightTypeUpperCondition[] = "unit_type < Units_UnitTypeCount()";
extern const char g_weightTypeUpperFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
}

extern "C" void __fastcall AIMatch_SetTeamWeights(SquadOwner *team) {
    for (int type = 0; type < 200; ++type) {
        g_matchWeights.slopes[team->index][type] = team->profile->unitMultiplier[type] * g_matchWeights.baseSlopes[type];
        g_matchWeights.offsets[team->index][type] = team->profile->unitMultiplier[type] * g_matchWeights.baseOffsets[type];
    }
}

extern "C" void __fastcall AIMatch_ResetTeamWeights(SquadOwner *team) {
    for (int type = 0; type < 200; ++type) {
        g_matchWeights.slopes[team->index][type] = 1.0f;
        g_matchWeights.offsets[team->index][type] = 1.0f;
    }
}

extern "C" int __fastcall SquadMember_Weight(SquadMember *unit, SquadOwner *team) {
    if (!unit)
        Game_Assert(421, g_weightUnitFile, g_weightUnitCondition);
    if (!unit->type)
        Game_Assert(422, g_weightTypeFile, g_weightTypeCondition);
    if (!team)
        Game_Assert(423, g_weightTeamFile, g_weightTeamCondition);

    int unitType = unit->type->index;
    if (unitType < 0)
        Game_Assert(425, g_weightTypeLowerFile, g_weightTypeLowerCondition);
    if (unitType >= Units_UnitTypeCount())
        Game_Assert(426, g_weightTypeUpperFile, g_weightTypeUpperCondition);

    int weight = static_cast<int>(unit->health * g_matchWeights.slopes[team->index][unitType]
                                  + g_matchWeights.offsets[team->index][unitType]);
    if (weight < 1)
        weight = 1;
    return weight;
}

#include "save.h"

extern "C" void __fastcall AIMatch_RegisterWeights() {
    Save_RegisterBlock(1, &g_matchWeights, 0, sizeof(g_matchWeights));
}

#include "part_type.h"

extern "C" {
extern const char g_statsPartsCondition[] = "unit_type->partinfo.nrparts > 0";
extern const char g_statsPartsFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_statsPartCondition[] = "part_type";
extern const char g_statsPartFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_statsWeaponsUpperCondition[] = "part_type->nrweapons < 5";
extern const char g_statsWeaponsUpperFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_statsWeaponsLowerCondition[] = "part_type->nrweapons >= 0";
extern const char g_statsWeaponsLowerFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
}

extern "C" void __fastcall AIMatch_GetWeaponStats(UnitType *unitType, int *damage, int *interval) {
    *damage = 0;
    *interval = 1;
    if (unitType->partinfo.count <= 0)
        Game_Assert(85, g_statsPartsFile, g_statsPartsCondition);

    for (int partIndex = 0; partIndex < unitType->partinfo.count; ++partIndex) {
        PartType *part = unitType->partinfo.types[partIndex];
        if (!part)
            Game_Assert(93, g_statsPartFile, g_statsPartCondition);
        if (part->weaponCount >= 5)
            Game_Assert(96, g_statsWeaponsUpperFile, g_statsWeaponsUpperCondition);
        if (part->weaponCount < 0)
            Game_Assert(97, g_statsWeaponsLowerFile, g_statsWeaponsLowerCondition);
        int weaponIndex = 0;
        if (part->weaponCount > 0) {
            do {
                WeaponDefinition *weapon = part->weapons[weaponIndex].weapon;
                if (weapon) {
                    *damage = abs(weapon->damage);
                    *interval = weapon->firingInterval;
                    return;
                }
            } while (++weaponIndex < part->weaponCount);
        }
    }
}

extern "C" {
extern const float g_healthQuarter;
#include "game_report.h"
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_initFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_initName[] = "AI_Match_Init";
extern const char g_initTypeCondition[] = "unit_type";
extern const char g_initTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_initEntryFile[] = "D:\\Dev\\Projects\\DarkReign\\Ai_match.c";
extern const char g_initFormat[] = "Unit Name '%s' Symbol '%s' strength %4.4f basic %4.4f\n";
}

extern "C" void __fastcall AI_Match_Init() {
    g_reportFile = g_initFile;
    g_reportLine = 274;
    Game_Report(256, g_initName);
    for (int i = 0; i < Units_UnitTypeCount(); ++i) {
        int damage, interval;
        float slope;
        UnitType *type = Units_GetUnitType(i);
        if (!type)
            Game_Assert(279, g_initTypeFile, g_initTypeCondition);
        AIMatch_GetWeaponStats(type, &damage, &interval);
        if (interval > 0)
            slope = static_cast<float>(damage) / interval;
        else
            slope = static_cast<float>(damage);
        g_matchWeights.baseSlopes[i] = slope;
        g_matchWeights.baseOffsets[i] = 0.0f;
        if (g_matchWeights.baseSlopes[i] < 1.0f && (type->flags & 0x00410281)) {
            g_matchWeights.baseSlopes[i] = 0.75f;
            g_matchWeights.baseOffsets[i] = type->maxHealth * g_healthQuarter;
        }
        g_reportFile = g_initEntryFile;
        g_reportLine = 307;
        Game_Report(256, g_initFormat, Units_GetUnitType(i)->name, type->symbol,
                    g_matchWeights.baseSlopes[i], g_matchWeights.baseOffsets[i]);
    }
}

extern "C" const float g_healthQuarter = 0.25f;

extern "C" void __fastcall provisional_src_ai_match_cpp_routine_at_0x5baf0(SquadOwner *team) {
}

extern "C" void __fastcall provisional_src_ai_match_cpp_routine_at_0x5baa0() {
}
