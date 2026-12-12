// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xaa1b0, 0xaa23a) (138 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfscen.c.
// Former queue symbol: provisional_sub_aa1b0.
// Writes the scenario file header, version, default terrain, and tech level.

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
// Existing retail .data bindings in config/bindings.json (0x34e920, 0x34ec2c, 0x34f284).
extern char g_scenarioDescriptorPath[];
extern char terrainName[];
extern int slot_34f284;

// Existing retail .data string bindings in config/bindings.json (0x1f7f98..0x1f8050).
extern const char g_tfscenScenarioHeaderFormat[];
extern const char g_tfscenBuildDate[];
extern const char g_tfscenBuildTime[];
extern const char g_tfscenBuiltAtFormat[];
extern const char g_tfscenSetVersionKeyword[];
extern const char g_tfscenVersionFormat[];
extern const char g_tfscenTerrainSectionHeader[];
extern const char g_tfscenSetDefaultTerrainKeyword[];
extern const char g_tfscenStringCommandFormat[];
extern const char g_tfscenTechLevelSectionHeader[];
extern const char g_tfscenSetTechLevelKeyword[];
extern const char g_tfscenIntCommandFormat[];

int __fastcall Tfscen_WriteHeader(FILE *fp)
{
    fprintf(
        fp,
        DR_STR(g_tfscenScenarioHeaderFormat, "; SCENARIO %s\n"),
        g_scenarioDescriptorPath);
    fprintf(
        fp,
        DR_STR(g_tfscenBuiltAtFormat, "; Built at %s, on %s"),
        DR_STR(g_tfscenBuildTime, "10:11:14"),
        DR_STR(g_tfscenBuildDate, "Jun 29 1998"));
    fprintf(
        fp,
        DR_STR(g_tfscenVersionFormat, ";\n%s(%d)\n;\n"),
        DR_STR(g_tfscenSetVersionKeyword, "SetVersion"),
        2);
    fprintf(
        fp,
        DR_STR(g_tfscenTerrainSectionHeader, ";\n; *** The Terrain type\n;\n"));
    fprintf(
        fp,
        DR_STR(g_tfscenStringCommandFormat, "%s(%s)\n"),
        DR_STR(g_tfscenSetDefaultTerrainKeyword, "SetDefaultTerrain"),
        terrainName);
    fprintf(
        fp,
        DR_STR(g_tfscenTechLevelSectionHeader, ";\n; *** Tech-level\n;\n"));
    fprintf(
        fp,
        DR_STR(g_tfscenIntCommandFormat, "%s(%d)\n"),
        DR_STR(g_tfscenSetTechLevelKeyword, "SetTechLevel"),
        slot_34f284);
    return 1;
}
}
