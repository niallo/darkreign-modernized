// Port LP64 override for src/recovery_0fc4a46c_batch2.cpp.
// Uses canonical LP64 BuildingType (building_full.h: primaryOverlayImage @ 80, etc.)
// and canonical Building::unitList + SquadMember (unit.h).
#include "retail_strings.h"
#include "building_full.h"
#include "unit.h"

struct AiBuildTeam {
    int teamId;
    unsigned char pad04[0x284];
    unsigned char unassignedCCList[8];
    int unassignedCCCount;
};

struct AiTeamFsm {
    void *slots[3];
    int count;
};

extern "C" {
void __fastcall Textfile_ReloadSprite(void *sprite);
void *__fastcall List_At(void *list, int index);
void __fastcall Game_FreeSlot(void **slot);
void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall provisional_ListInsert(void *list, SquadMember *u, int id, int type);
void __cdecl Game_Report(int flags, const char *fmt, ...);
void __fastcall Unit_RemoveFromTile(SquadMember *u);

extern int g_gridReloadProgressContext;
extern int g_gridBuildingTypeCount;
extern BuildingType *g_gridBuildingTypes;

extern const char retail_source_path_001d760c[];
extern const char g_aibuildUnassignedCCTeamFmt[];
extern const char retail_source_path_001d764c[];
extern const char g_aibuildUnassignedCCItemFmt[];
extern const char *g_reportFile;
extern int g_reportLine;

extern int g_aiFsmInitialized;
extern const char retail_source_path_001ed5b0[];
extern AiTeamFsm g_aiTeamFsms[9];

extern const char retail_source_path_001fb484[];
extern const char retail_source_path_001fb4ac[];

extern const char g_aiFsmInitializedAssert[];
extern const char g_buildAddHeldUnitBholdAssert[];
extern const char g_buildAddHeldUnitUnitAssert[];

void __fastcall Grid_ReloadBuildingSprites(void (__fastcall *progressCallback)(void *)) {
    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        Textfile_ReloadSprite(reinterpret_cast<void *>(g_gridBuildingTypes[i].secondaryOverlayImage));
        Textfile_ReloadSprite(reinterpret_cast<void *>(g_gridBuildingTypes[i].primaryOverlayImage));
        Textfile_ReloadSprite(reinterpret_cast<void *>(g_gridBuildingTypes[i].destroyedOverlayImage));
        if (g_gridBuildingTypes[i].extraOverlayImage != 0) {
            Textfile_ReloadSprite(reinterpret_cast<void *>(g_gridBuildingTypes[i].extraOverlayImage));
        }
        if (progressCallback != 0) {
            progressCallback(&g_gridReloadProgressContext);
        }
    }
}

void __fastcall Aibuild_ReportUnassignedCCs(AiBuildTeam *team) {
    int count = team->unassignedCCCount;
    g_reportFile = DR_STR(retail_source_path_001d760c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 677;
    Game_Report(0x100, DR_STR(g_aibuildUnassignedCCTeamFmt, "Unassigned CC's Team %d\n"), team->teamId);
    for (int i = 0; i < count; ++i) {
        void *item = List_At(&team->unassignedCCList, i);
        g_reportFile = DR_STR(retail_source_path_001d764c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 681;
        Game_Report(0x100, DR_STR(g_aibuildUnassignedCCItemFmt, "  Unassigned #%d %08x\n"), i, item);
    }
}

void __fastcall Ai_ResetTeamFsms(void) {
    if (!g_aiFsmInitialized) {
        DR_ASSERT_FILE_AT(
            2692,
            retail_source_path_001ed5b0, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiFsmInitializedAssert, "fsm_initialised");
    }
    for (int i = 0; i < 9; ++i) {
        g_aiTeamFsms[i].count = 0;
        for (int j = 0; j < 3; ++j) {
            if (g_aiTeamFsms[i].slots[j] != 0) {
                Game_FreeSlot(&g_aiTeamFsms[i].slots[j]);
                g_aiTeamFsms[i].slots[j] = 0;
            }
        }
    }
}

void __fastcall Build_AddHeldUnit(Building *bhold, SquadMember *u) {
    if (!bhold) {
        DR_ASSERT_FILE_AT(
            4092,
            retail_source_path_001fb484, "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildAddHeldUnitBholdAssert, "bhold");
    }
    if (!u) {
        DR_ASSERT_FILE_AT(
            4093,
            retail_source_path_001fb4ac, "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildAddHeldUnitUnitAssert, "u");
    }
    if (u->flags & 2) {
        Unit_RemoveFromTile(u);
        Build_UpdateAnimation(bhold, 7, 2);
    }
    provisional_ListInsert(&bhold->unitList, u, u->id, u->teamIndex);
}
} // extern "C"
