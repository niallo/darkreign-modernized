#include <string.h>
#include "game_report.h"
#include "parse_value_lookup.h"

// Provisional field names follow the parser keys. Unobserved storage is opaque.
struct Aip {
    int ground_unit_threat;
    int threat_priority;
    int distance_priority;
    int recon_period;
    int infiltrator_period;
    int powerup_period;
    int defend_buildings_priority;
    int attack_enemy_base_priority;
    int persistence_priority;
    int exploration_priority;
    int scripted_priority;
    int perimeter_priority;
    int resource_priority;
    int danger_priority;
    float danger_diminishment;
    char unknown3c[4];
    double max_matching_force_ratio;
    double min_matching_force_ratio;
    double generic_ground_ratio;
    int min_perimeter_force;
    int max_perimeter_force;
    int max_building_defense_force;
    int min_building_defense_force;
    int min_exploration_force;
    int max_exploration_force;
    int min_resource_force;
    int max_resource_force;
    int relaxation_cycles;
    float relaxation_coefficient;
    int tactical_ai;
    int recompute_strategy_period;
    int strategyComplement;
    void *constructionProgram;
    void *tableA;
    void *tableB;
    int repair_buildings;
    char unknown9c[4];
    float force_match_multiplier[200];
    float building_match_multiplier[200];
    int building_match_build_pos[200];
    void *matchUpType[200];
    float matchUpAmount[200];
    unsigned int matchUpUnknown[200];
    char filename[0x1490 - 0x1360];
};

extern "C" {
extern char g_tacticsWorkingDirectory[];
void *__fastcall Game_Allocate(unsigned int);
void *__fastcall Game_AllocateZeroed(unsigned int, unsigned int);
char loadFile[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char parsedFile[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char missingFile[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char loading[] = "loading aip";
char parsed[] = "AIP file parsed";
char missing[] = "AIP file '%s' not found\n";
void *__fastcall ParseIt_Create();
void __fastcall ParseIt_AddSearchPath(void *, const char *);
int __fastcall ParseIt_ParseFile(const char *, void *);
void __fastcall ParseIt_Destroy(void *);
void __fastcall Aip_LoadUnitConstructionProgram(void *, Aip *);
void __fastcall provisional_sub_11fd0(void *, Aip *);
void __fastcall provisional_sub_121b0(void *, Aip *);
void __fastcall provisional_sub_123d0(void *, Aip *);
char key_ground_unit_threat[] = "ground_unit_threat";
char key_threat_priority[] = "threat_priority";
char key_distance_priority[] = "distance_priority";
char key_defend_buildings_priority[] = "defend_buildings_priority";
char key_perimeter_priority[] = "perimeter_priority";
char key_persistence_priority[] = "persistence_priority";
char key_exploration_priority[] = "exploration_priority";
char key_scripted_priority[] = "scripted_priority";
char key_resource_priority[] = "resource_priority";
char key_danger_priority[] = "danger_priority";
char key_danger_diminishment[] = "danger_diminishment";
char key_danger_diminishment_int[] = "danger_diminishment";
char key_attack_enemy_base_priority[] = "attack_enemy_base_priority";
char key_relaxation_cycles[] = "relaxation_cycles";
char key_relaxation_coefficient[] = "relaxation_coefficient";
char key_tactical_ai[] = "tactical_ai";
char key_recon_period[] = "recon_period";
char key_infiltrator_period[] = "infiltrator_period";
char key_powerup_period[] = "powerup_period";
char key_max_matching_force_ratio[] = "max_matching_force_ratio";
char key_min_matching_force_ratio[] = "min_matching_force_ratio";
char key_generic_ground_ratio[] = "generic_ground_ratio";
char key_max_building_defense_force[] = "max_building_defense_force";
char key_min_building_defense_force[] = "min_building_defense_force";
char key_max_exploration_force[] = "max_exploration_force";
char key_min_exploration_force[] = "min_exploration_force";
char key_max_perimeter_force[] = "max_perimeter_force";
char key_min_perimeter_force[] = "min_perimeter_force";
char key_max_resource_force[] = "max_resource_force";
char key_min_resource_force[] = "min_resource_force";
char key_recompute_strategy_period[] = "recompute_strategy_period";
char key_repair_buildings[] = "repair_buildings";
}

extern "C" Aip *__fastcall provisional_sub_12610(const char *path)
{
    int index;
    g_reportFile = loadFile;
    g_reportLine = 639;
    Game_Report(512, loading);
    void *parser = ParseIt_Create();
    ParseIt_AddSearchPath(parser, g_tacticsWorkingDirectory);
    ParseIt_AddSearchPath(parser, ".\\dark\\aip\\");
    int error = ParseIt_ParseFile(path, parser);
    g_reportFile = parsedFile;
    g_reportLine = 652;
    Game_Report(512, parsed);
    if (error == 10) {
        g_reportFile = missingFile;
        g_reportLine = 659;
        Game_Report(512, missing, path);
        return 0;
    }

    Aip *aip = (Aip *)Game_Allocate(sizeof(Aip));
    memset(aip, 0, sizeof(Aip));
    aip->tableA = Game_AllocateZeroed(32, 4);
    aip->tableB = Game_AllocateZeroed(32, 4);
    // The retail callers supply a path with a backslash.
    index = strlen(path) - 1;
    while (path[index] != '\\')
        --index;
    strcpy(aip->filename, path + index + 1);

    aip->ground_unit_threat = ParseIt_GetInt(parser, key_ground_unit_threat, &error);
    aip->threat_priority = ParseIt_GetInt(parser, key_threat_priority, &error);
    aip->distance_priority = ParseIt_GetInt(parser, key_distance_priority, &error);
    aip->defend_buildings_priority = ParseIt_GetInt(parser, key_defend_buildings_priority, &error);
    aip->perimeter_priority = ParseIt_GetInt(parser, key_perimeter_priority, &error);
    aip->persistence_priority = ParseIt_GetInt(parser, key_persistence_priority, &error);
    aip->exploration_priority = ParseIt_GetInt(parser, key_exploration_priority, &error);
    aip->scripted_priority = ParseIt_GetInt(parser, key_scripted_priority, &error);
    aip->resource_priority = ParseIt_GetInt(parser, key_resource_priority, &error);
    aip->danger_priority = ParseIt_GetInt(parser, key_danger_priority, &error);
    aip->danger_diminishment = ParseIt_GetFloat(parser, key_danger_diminishment, &error);
    if (error) {
        aip->danger_diminishment = ParseIt_GetInt(parser, key_danger_diminishment_int, &error);
        if (error) aip->danger_diminishment = 1.0f;
    }
    aip->attack_enemy_base_priority = ParseIt_GetInt(parser, key_attack_enemy_base_priority, &error);
    aip->relaxation_cycles = ParseIt_GetInt(parser, key_relaxation_cycles, &error);
    aip->relaxation_coefficient = ParseIt_GetFloat(parser, key_relaxation_coefficient, &error);
    aip->tactical_ai = ParseIt_GetInt(parser, key_tactical_ai, &error);
    if (error) aip->tactical_ai = 0;
    aip->recon_period = ParseIt_GetInt(parser, key_recon_period, &error);
    if (error) aip->recon_period = 150;
    aip->infiltrator_period = ParseIt_GetInt(parser, key_infiltrator_period, &error);
    if (error) aip->infiltrator_period = 100;
    aip->powerup_period = ParseIt_GetInt(parser, key_powerup_period, &error);
    if (error) aip->powerup_period = 150;
    aip->max_matching_force_ratio = ParseIt_GetDouble(parser, key_max_matching_force_ratio, &error);
    aip->min_matching_force_ratio = ParseIt_GetDouble(parser, key_min_matching_force_ratio, &error);
    aip->generic_ground_ratio = ParseIt_GetDouble(parser, key_generic_ground_ratio, &error);
    aip->max_building_defense_force = ParseIt_GetInt(parser, key_max_building_defense_force, &error);
    aip->min_building_defense_force = ParseIt_GetInt(parser, key_min_building_defense_force, &error);
    aip->max_exploration_force = ParseIt_GetInt(parser, key_max_exploration_force, &error);
    aip->min_exploration_force = ParseIt_GetInt(parser, key_min_exploration_force, &error);
    aip->max_perimeter_force = ParseIt_GetInt(parser, key_max_perimeter_force, &error);
    aip->min_perimeter_force = ParseIt_GetInt(parser, key_min_perimeter_force, &error);
    aip->max_resource_force = ParseIt_GetInt(parser, key_max_resource_force, &error);
    aip->min_resource_force = ParseIt_GetInt(parser, key_min_resource_force, &error);
    aip->recompute_strategy_period = ParseIt_GetInt(parser, key_recompute_strategy_period, &error);
    aip->strategyComplement = -1 - aip->recompute_strategy_period;
    aip->repair_buildings = ParseIt_GetInt(parser, key_repair_buildings, &error);
    if (error) aip->repair_buildings = 1;
    Aip_LoadUnitConstructionProgram(parser, aip);
    provisional_sub_11fd0(parser, aip);
    provisional_sub_121b0(parser, aip);
    provisional_sub_123d0(parser, aip);
    ParseIt_Destroy(parser);
    return aip;
}

// Appended to the pinned Aip translation unit by replay.py.
#include <stdio.h>

extern "C" {
int __fastcall ParseIt_GetArrayCount(void *, const char *, int *);
char *__fastcall ParseIt_LookupIndexedString(void *, const char *, int *, char *);
float __fastcall ParseIt_LookupIndexedFloat(void *, const char *, int *);
int __fastcall ParseIt_LookupIndexedInt(void *, const char *, int *);
unsigned short __fastcall Prereq_FindTypeId(const char *);
int __fastcall Prereq_GetBuildingTypeId(int);
void __fastcall Game_Assert(int, const char *, const char *);

extern int g_tacticsPostInitFlag;
extern int accountErrorExpansion, accountErrorBase;

char buildingMatchingFile424[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char buildingMatchingFile440[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char buildingMatchingFile464[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char buildingMatchingFile484[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char buildingMatchingFile491[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char buildingMatchingFile492[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";

char loadingBuildingMatchings[] = "Loading Building Matchings";
char buildingMatchingsKey[] = "My_Building_Matchings";
char buildingMatchingsCount[] = "Building Matchings Count: %d.";
char buildingMatchingUnitNameKey[] = "My_Building_Matchings[%d].unit_name";
char buildingMatchingMultiplierKey[] = "My_Building_Matchings[%d].multiplier";
char buildingMatchingBuildPosKey[] = "My_Building_Matchings[%d].build_pos";
char unknownBuildingMatchingType[] = "UNKNOWN UNIT OR BUILDING TYPE '%s' ADDED TO BUILDING_MATCHING\n";
char buildingMatchingMultiplierReport[] = "Multiplier of %f for %s, building %d (prereq id %d)";
char buildingMatchingLowerBound[] = "building_id>=0";
char buildingMatchingUpperBound[] = "building_id<BUILD_MAXTYPES";
}

extern "C" void __fastcall provisional_sub_121b0(void *parser, Aip *aip)
{
    char key[256], name[80];
    int status;
    int index;

    g_reportFile = buildingMatchingFile424;
    g_reportLine = 424;
    Game_Report(512, loadingBuildingMatchings);

    for (index = 0; index < 200; ++index) {
        aip->building_match_multiplier[index] = 1.0f;
        aip->building_match_build_pos[index] = 0;
    }

    int count = ParseIt_GetArrayCount(parser, buildingMatchingsKey, &status);
    g_reportFile = buildingMatchingFile440;
    g_reportLine = 440;
    Game_Report(512, buildingMatchingsCount, count);

    for (index = 0; index < count; ++index) {
        sprintf(key, buildingMatchingUnitNameKey, index);
        ParseIt_LookupIndexedString(parser, key, &status, name);
        sprintf(key, buildingMatchingMultiplierKey, index);
        float multiplier = ParseIt_LookupIndexedFloat(parser, key, &status);
        sprintf(key, buildingMatchingBuildPosKey, index);
        int buildPos = ParseIt_LookupIndexedInt(parser, key, &status);
        int prereqId = Prereq_FindTypeId(name);
        if (prereqId == 0) {
            g_reportFile = buildingMatchingFile464;
            g_reportLine = 464;
            Game_Report(1, unknownBuildingMatchingType, name);
            if (g_tacticsPostInitFlag)
                accountErrorExpansion = 1;
            else
                accountErrorBase = 1;
            continue;
        }

        int buildingId = Prereq_GetBuildingTypeId(prereqId);
        g_reportFile = buildingMatchingFile484;
        g_reportLine = 484;
        Game_Report(512, buildingMatchingMultiplierReport, multiplier, name, buildingId, prereqId);

        // VC4.2 preserves the retail store before the two reporting checks.
        // Valid registry entries must supply an in-range building ID.
        aip->building_match_multiplier[buildingId] = multiplier;
        if (buildingId < 0)
            Game_Assert(491, buildingMatchingFile491, buildingMatchingLowerBound);
        if (buildingId >= 200)
            Game_Assert(492, buildingMatchingFile492, buildingMatchingUpperBound);
        aip->building_match_build_pos[buildingId] = buildPos;
    }
}

extern "C" {
int __fastcall Prereq_GetUnitTypeId(int prereqId);
char forceFile327[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char forceFile342[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char forceFile362[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char forceFile382[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char forceFile386[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char forceFile387[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char forceLoading[] = "Loading Force Matchings";
char forceKey[] = "My_Matchings";
char forceCount[] = "Force Matchings Count: %d.";
char forceNameKey[] = "My_Matchings[%d].unit_name";
char forceMultiplierKey[] = "My_Matchings[%d].multiplier";
char forceUnknown[] = "UNKNOWN UNIT OR BUILDING TYPE '%s' ADDED TO FORCE_MATCHING\n";
char forceReport[] = "Multiplier of %f for %s, unit %d (prereq id %d)";
char forceLower[] = "unit_id>=0";
char forceUpper[] = "unit_id<UNITTYPE_MAXTYPES";
}

extern "C" void __fastcall provisional_sub_11fd0(void *parser, Aip *aip)
{
    char key[256], name[80];
    int status;
    int index;
    g_reportFile = forceFile327;
    g_reportLine = 327;
    Game_Report(512, forceLoading);

    for (index = 0; index < 200; ++index)
        aip->force_match_multiplier[index] = 1.0f;

    int count = ParseIt_GetArrayCount(parser, forceKey, &status);
    g_reportFile = forceFile342;
    g_reportLine = 342;
    Game_Report(512, forceCount, count);
    for (index = 0; index < count; ++index) {
        sprintf(key, forceNameKey, index);
        ParseIt_LookupIndexedString(parser, key, &status, name);
        sprintf(key, forceMultiplierKey, index);
        float multiplier = ParseIt_LookupIndexedFloat(parser, key, &status);
        int prereqId = Prereq_FindTypeId(name);
        if (prereqId == 0) {
            g_reportFile = forceFile362;
            g_reportLine = 362;
            Game_Report(1, forceUnknown, name);
            if (g_tacticsPostInitFlag)
                accountErrorExpansion = 1;
            else
                accountErrorBase = 1;
            continue;
        }
        int unitId = Prereq_GetUnitTypeId(prereqId);
        g_reportFile = forceFile382;
        g_reportLine = 382;
        Game_Report(512, forceReport, multiplier, name, unitId, prereqId);
        if (unitId < 0)
            Game_Assert(386, forceFile386, forceLower);
        if (unitId >= 200)
            Game_Assert(387, forceFile387, forceUpper);
        aip->force_match_multiplier[unitId] = multiplier;
    }
}

// Bounded recovery: original function name unknown. Aip.c attribution only.
// The observed +0x8c field is opaque in the existing layout.
extern "C" {
char aipDeleteCondition[] = "the_AIP";
char aipDeleteAssertFile[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char aipDeleteFile884[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char aipDeleteReport[] = "AIP_Delete: Deleting aip's construction program\n";
char aipDeleteFile888[] = "D:\\Dev\\Projects\\DarkReign\\Aip.c";
char aipDeleteDone[] = "    Done\n";
void __fastcall Aibuild_FreeConstructionProgram(void *);
void __fastcall Game_FreeSlot(void *);
}

extern "C" void __fastcall provisional_sub_12a80(Aip *aip)
{
    if (!aip)
        Game_Assert(881, aipDeleteAssertFile, aipDeleteCondition);
    g_reportFile = aipDeleteFile884;
    g_reportLine = 884;
    Game_Report(256, aipDeleteReport);
    Aibuild_FreeConstructionProgram(aip->constructionProgram);
    Game_FreeSlot(&aip->tableA);
    Game_FreeSlot(&aip->tableB);
    g_reportFile = aipDeleteFile888;
    g_reportLine = 888;
    Game_Report(256, aipDeleteDone);
    Game_FreeSlot(&aip);
}
