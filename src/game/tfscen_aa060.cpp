#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0xaa060, 0xaa1af) (335 bytes).
// Source unit: Tfscen.c (queue symbol: sub_aa060).
// Semantic name: Tfscen_WriteScenario (descriptive name; original spelling unproven).
//
// Opens g_scenarioDescriptorPath for writing and serializes the scenario header,
// terrain type, tech level, team/unit/building declarations, overlay instances,
// regions, and AI special forces. Returns 1 on success and 0 if opening fails or
// if any of the team/unit/building writers return 0 (matching retail, the stream
// is not closed on those early-return error paths).

#include <stddef.h>
#include <stdio.h>

#include "file_io.h"
#include "overlay_type.h"
#include "retail_strings.h"

struct Overlay {
    int id;
    unsigned unknown04[18];
    int typeIndex;
    unsigned unknown50;
    int x;
    int y;
    unsigned unknown5c[10];
    Overlay *next;
};

DR_I386_SIZE_CHECK(TfscenOverlayIdOffset, offsetof(Overlay, id) == 0x00);
DR_I386_SIZE_CHECK(TfscenOverlayTypeOffset, offsetof(Overlay, typeIndex) == 0x4c);
DR_I386_SIZE_CHECK(TfscenOverlayXOffset, offsetof(Overlay, x) == 0x54);
DR_I386_SIZE_CHECK(TfscenOverlayYOffset, offsetof(Overlay, y) == 0x58);
DR_I386_SIZE_CHECK(TfscenOverlayNextOffset, offsetof(Overlay, next) == 0x84);
DR_I386_SIZE_CHECK(TfscenOverlayTypeSize, sizeof(OverlayType) == 0x180);
DR_I386_SIZE_CHECK(TfscenOverlayTypeNameOffset, offsetof(OverlayType, name) == 0x104);

typedef int (__fastcall *RegionForEachCallback)(void *region, void *userArg);

extern "C" {
// Bound globals in config/bindings.json:
extern char g_scenarioDescriptorPath[];     // RVA 0x34e920
extern char terrainName[];                  // RVA 0x34ec2c
extern int slot_34f284;                     // RVA 0x34f284 (scenario tech level)
extern Overlay *statsEntryHead;             // RVA 0x1e8158 (overlay list head)
extern OverlayType g_overlayTypes[];        // RVA 0x319260 (+0x104 name -> 0x319364)

// Claimed callees in config/claims.json:
int __fastcall Tfscen_WriteTeamInformation(FILE *stream);   // RVA 0xaa240
int __fastcall Tfscen_WriteUnitDeclarations(FILE *stream);  // RVA 0xaa470
int __fastcall Regions_ForEach(RegionForEachCallback callback, void *userArg); // RVA 0x56100

// Unbound callees (proposed bindings):
int __fastcall Tfscen_WriteBuildingDeclarations(FILE *stream); // RVA 0xaa6b0
int __fastcall Tfscen_WriteRegionCallback(void *region, void *userArg); // RVA 0xaa830
void __fastcall Ai_WriteSpecialForces(FILE *stream);           // RVA 0x8abf0

// Unbound retail .data strings (proposed bindings):
extern const char g_tfscenWriteMode[];               // RVA 0x1f7f94 ("w")
extern const char g_tfscenScenarioHeaderFormat[];    // RVA 0x1f7f98 ("; SCENARIO %s\n")
extern const char g_tfscenBuildDate[];               // RVA 0x1f7fa8 ("Jun 29 1998")
extern const char g_tfscenBuildTime[];               // RVA 0x1f7fb4 ("10:11:14")
extern const char g_tfscenBuiltAtFormat[];           // RVA 0x1f7fc0 ("; Built at %s, on %s")
extern const char g_tfscenSetVersionKeyword[];       // RVA 0x1f7fd8 ("SetVersion")
extern const char g_tfscenVersionFormat[];           // RVA 0x1f7fe4 (";\n%s(%d)\n;\n")
extern const char g_tfscenTerrainSectionHeader[];    // RVA 0x1f7ff0 (";\n; *** The Terrain type\n;\n")
extern const char g_tfscenSetDefaultTerrainKeyword[];// RVA 0x1f800c ("SetDefaultTerrain")
extern const char g_tfscenStringCommandFormat[];     // RVA 0x1f8020 ("%s(%s)\n")
extern const char g_tfscenTechLevelSectionHeader[];  // RVA 0x1f8028 (";\n; *** Tech-level\n;\n")
extern const char g_tfscenSetTechLevelKeyword[];     // RVA 0x1f8040 ("SetTechLevel")
extern const char g_tfscenIntCommandFormat[];        // RVA 0x1f8050 ("%s(%d)\n")
extern const char g_tfscenThingSectionHeader[];      // RVA 0x1f8380 (";\n; *** Thing (overlay) Declarations\n;\n")
extern const char g_tfscenOverlaysSubheader[];       // RVA 0x1f83a8 (";\n; Overlays\n;\n")
extern const char g_tfscenAddThingAtKeyword[];       // RVA 0x1f83b8 ("AddThingAt")
extern const char g_tfscenAddThingAtFormat[];        // RVA 0x1f83c4 ("%s(%d %s %d %d)\n")
}

extern "C" int __fastcall Tfscen_WriteScenario() {
    FILE *stream = Game_FOpen(
        g_scenarioDescriptorPath,
        DR_STR(g_tfscenWriteMode, "w"));
    if (!stream)
        return 0;

    fprintf(
        stream,
        DR_STR(g_tfscenScenarioHeaderFormat, "; SCENARIO %s\n"),
        g_scenarioDescriptorPath);
    fprintf(
        stream,
        DR_STR(g_tfscenBuiltAtFormat, "; Built at %s, on %s"),
        DR_STR(g_tfscenBuildTime, "10:11:14"),
        DR_STR(g_tfscenBuildDate, "Jun 29 1998"));
    fprintf(
        stream,
        DR_STR(g_tfscenVersionFormat, ";\n%s(%d)\n;\n"),
        DR_STR(g_tfscenSetVersionKeyword, "SetVersion"),
        2);

    fprintf(
        stream,
        DR_STR(g_tfscenTerrainSectionHeader, ";\n; *** The Terrain type\n;\n"));
    fprintf(
        stream,
        DR_STR(g_tfscenStringCommandFormat, "%s(%s)\n"),
        DR_STR(g_tfscenSetDefaultTerrainKeyword, "SetDefaultTerrain"),
        terrainName);

    fprintf(
        stream,
        DR_STR(g_tfscenTechLevelSectionHeader, ";\n; *** Tech-level\n;\n"));
    fprintf(
        stream,
        DR_STR(g_tfscenIntCommandFormat, "%s(%d)\n"),
        DR_STR(g_tfscenSetTechLevelKeyword, "SetTechLevel"),
        slot_34f284);

    if (!Tfscen_WriteTeamInformation(stream) ||
        !Tfscen_WriteUnitDeclarations(stream) ||
        !Tfscen_WriteBuildingDeclarations(stream))
        return 0;

    fprintf(
        stream,
        DR_STR(g_tfscenThingSectionHeader, ";\n; *** Thing (overlay) Declarations\n;\n"));
    fprintf(
        stream,
        DR_STR(g_tfscenOverlaysSubheader, ";\n; Overlays\n;\n"));

    for (Overlay *overlay = statsEntryHead; overlay; overlay = overlay->next) {
        if (overlay->typeIndex != -1) {
            fprintf(
                stream,
                DR_STR(g_tfscenAddThingAtFormat, "%s(%d %s %d %d)\n"),
                DR_STR(g_tfscenAddThingAtKeyword, "AddThingAt"),
                overlay->id,
                g_overlayTypes[overlay->typeIndex].name,
                overlay->x,
                overlay->y);
        }
    }

    Regions_ForEach(Tfscen_WriteRegionCallback, stream);
    Ai_WriteSpecialForces(stream);
    fclose(stream);
    return 1;
}
