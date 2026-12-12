#include "dr_types.h"
// Clean-room recovery of 5 functions from GOG 2.1.0.46 DKREIGN.EXE under vc42-squad:
// - 0xb2790 (101 B): IgiZone_RefreshSlider
// - 0xc3180 (105 B): Prereq_GetBuildingType
// - 0xc31f0 (105 B): Prereq_GetUnitType
// - 0xc36c0 ( 94 B): Building_FindDefinitionByName (queue provenance: @tfmap_helper_14@4)
// - 0xc4700 ( 94 B): Mp_FindDefinition

#include "igizone.h"
#include "retail_strings.h"
#include <string.h>

struct PrereqEquivalentNode {
    unsigned short id;
    unsigned short pad02;
    PrereqEquivalentNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    void *type;
    unsigned char side;
    unsigned char unknown09[3];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    PrereqEquivalentNode *equivalents;
    int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char enabled[9];
    unsigned char available[9];
};

struct BuildingDefEntry {
    unsigned char unknown00[176];
    char name[816 - 176];
};

DR_I386_SIZE_CHECK(DR_PrereqRecordSizeCheck, sizeof(PrereqRecord) == 0x64);
DR_I386_SIZE_CHECK(DR_BuildingDefSizeCheck, sizeof(BuildingDefEntry) == 0x2cc);

extern "C" {
extern int g_prereqRecordCount;                    // RVA 0x317a74
extern PrereqRecord *g_prereqRecords;              // RVA 0x317a78
extern const char g_prereqValidIdCondition[];      // RVA 0x1fa818 ("PREREQ_IsValid(id)")
extern const char g_prereqValidIdFile[];           // RVA 0x1fa82c ("D:\\Dev\\Projects\\DarkReign\\Prereq.c")
extern const char g_prereqValidUnitIdCondition[];  // RVA 0x1fa850 ("PREREQ_IsValid (id)")
extern const char g_prereqValidUnitIdFile[];       // RVA 0x1fa864 ("D:\\Dev\\Projects\\DarkReign\\Prereq.c")
extern const char g_prereqBuildingCondition[];     // RVA 0x1fa888 ("PREREQ_IsBuilding (id)")
extern const char g_prereqBuildingFile[];          // RVA 0x1fa8a0 ("D:\\Dev\\Projects\\DarkReign\\Prereq.c")
extern const char g_prereqUnitCondition[];         // RVA 0x1fa8c4 ("PREREQ_IsUnit (id)")
extern const char g_prereqUnitFile[];              // RVA 0x1fa8d8 ("D:\\Dev\\Projects\\DarkReign\\Prereq.c")

extern int g_gridBuildingTypeCount;                // RVA 0x31791c
extern BuildingDefEntry *g_gridBuildingTypes;      // RVA 0x31793c

void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

// RVA 0xb2790 (101 B): @IgiZone_RefreshSlider@4
extern "C" void __fastcall IgiZone_RefreshSlider(int zd) {
    if (zones[zd].slider.trackWidth != 0) {
        zones[zd].slider.value = (unsigned short)(
            ((int)zones[zd].slider.maxValue * (int)zones[zd].slider.thumbPos) /
            (int)zones[zd].slider.trackWidth);
    } else {
        zones[zd].slider.value = 0;
    }

    if (zones[zd].slider.callback != 0) {
        zones[zd].slider.callback(zones[zd].slider.value);
    }
}

// RVA 0xc3180 (105 B): @Prereq_GetBuildingType@4
extern "C" void *__fastcall Prereq_GetBuildingType(unsigned short id) {
    if (id < 1 || (int)id >= g_prereqRecordCount) {
        DR_ASSERT_FILE_AT(
            1346,
            g_prereqValidIdFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqValidIdCondition, "PREREQ_IsValid(id)");
    }
    if (g_prereqRecords[id].kind != 1) {
        DR_ASSERT_FILE_AT(
            1389,
            g_prereqBuildingFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqBuildingCondition, "PREREQ_IsBuilding (id)");
    }
    return g_prereqRecords[id].type;
}

// RVA 0xc31f0 (105 B): @Prereq_GetUnitType@4
extern "C" void *__fastcall Prereq_GetUnitType(unsigned short id) {
    if (id < 1 || (int)id >= g_prereqRecordCount) {
        DR_ASSERT_FILE_AT(
            1361,
            g_prereqValidUnitIdFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqValidUnitIdCondition, "PREREQ_IsValid (id)");
    }
    if (g_prereqRecords[id].kind != 0) {
        DR_ASSERT_FILE_AT(
            1403,
            g_prereqUnitFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c",
            g_prereqUnitCondition, "PREREQ_IsUnit (id)");
    }
    return g_prereqRecords[id].type;
}

// RVA 0xc36c0 (94 B): @Building_FindDefinitionByName@4 (tfmap_helper_14)
extern "C" BuildingDefEntry *__fastcall Building_FindDefinitionByName(const char *name) {
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (_stricmp(name, g_gridBuildingTypes[i].name) == 0) {
            return &g_gridBuildingTypes[i];
        }
    }
    return 0;
}

// RVA 0xc4700 (94 B): @Mp_FindDefinition@4
extern "C" BuildingDefEntry *__fastcall Mp_FindDefinition(const char *name) {
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (_stricmp(g_gridBuildingTypes[i].name, name) == 0) {
            return &g_gridBuildingTypes[i];
        }
    }
    return 0;
}
