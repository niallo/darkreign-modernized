// LP64 override for src/recovery_4c6d6b8e_batch7.cpp.
// Fixes Build_AddProgress to use canonical LP64 g_teamData[team] instead of
// detached 32-bit g_buildTeamResourceMetrics / g_slotListHeads.

#include <string.h>
#include "building_full.h"
#include "game_error.h"
#include "retail_strings.h"
#include "team_data.h"

struct Slist;
struct BuildProgress { int current, total, percent; };

static inline BuildProgress &teamProgress(int team, int category) {
    return reinterpret_cast<BuildProgress *>(g_teamData[team].unknown90 + 4)[category];
}

static inline Building *teamBuildingHead(int team) {
    Building *b = 0;
    memcpy(&b, g_teamData[team].unknownE0 + 48, sizeof(b));
    return b;
}

extern "C" {
extern int g_singleByteText;
extern Slist *g_igiChatTargetListBox, *g_igiCommListBox, *g_igiSaveListBox, *g_igiTrailListBox;
extern Slist *g_igiBuildListBoxes[4];
void __fastcall Slist_Destroy(Slist *list);
extern const char g_buildAllocErrorFile[], g_buildAllocErrorName[];
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_buildGetStateAssertCond[], g_buildGetStateAssertFile[];
int __fastcall BuildQueue_PopNextForBuilding(Building *building);
void __fastcall Orders_QueueConstructUnit(int team, int type, Building *building);
extern char g_saveDirectory[];
extern const char g_multiLogExtension[], g_multiLogName[], g_multiLogStem[], g_multiLogSubdir[];
extern const char g_multiSaveExtension[], g_multiSaveName[], g_multiSaveStem[], g_multiSaveSubdir[];
void __fastcall Path_JoinParts(char *output, const char *root, const char *subdir, const char *name, const char *stem, const char *extension);
void __fastcall Save_EnableLog(const char *path);
int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int flags);
}

extern "C" void __fastcall IgiList_DestroyAll() {
    if (!g_singleByteText) Slist_Destroy(g_igiChatTargetListBox);
    Slist_Destroy(g_igiCommListBox);
    Slist_Destroy(g_igiSaveListBox);
    Slist_Destroy(g_igiTrailListBox);
    Slist_Destroy(g_igiBuildListBoxes[3]);
    Slist_Destroy(g_igiBuildListBoxes[2]);
    Slist_Destroy(g_igiBuildListBoxes[1]);
    Slist_Destroy(g_igiBuildListBoxes[0]);
}

extern "C" void __fastcall WordList_RemoveDuplicates(unsigned short *words) {
    unsigned short *scan = words + 1;
    while (*words) {
        while (*scan) {
            if (*words == *scan) {
                unsigned short *shift = scan;
                if (*shift) do { *shift = shift[1]; ++shift; } while (*shift);
            } else ++scan;
        }
        scan = words + 2;
        ++words;
    }
}

extern "C" Building *__fastcall Build_AllocateInstance() {
    Building *building = g_buildingFreeList;
    if (building) {
        g_buildingFreeList = building->nextGlobal;
        memset(building, 0, sizeof(Building));
        return building;
    }
    building = (Building *)Game_AllocateZeroed(1, sizeof(Building));
    if (!building) {
        g_errorFile = DR_STR(g_buildAllocErrorFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 419;
        Game_Error(3, DR_STR(g_buildAllocErrorName, "building"));
    }
    ++g_buildingAllocatedCount;
    return building;
}

extern "C" void __fastcall Build_AddProgress(int team, int category, int amount) {
    BuildProgress *progress = &teamProgress(team, category);
    int current = progress->current + amount;
    progress->current = current;
    int total = progress->total;
    if (total) {
        if (total > current) progress->percent = current * 100 / total;
        else progress->percent = 100;
    } else progress->percent = 0;
    Building *building = teamBuildingHead(team);
    while (building) {
        building->healthDirty = -1;
        building = building->nextTeam;
    }
}

extern "C" void __fastcall Build_StartNextQueuedUnit(Building *building) {
    if (building->team != g_viewTeam || building->unknown28c) return;
    if (!(unsigned long)building)
        DR_ASSERT_AT(518, g_buildGetStateAssertFile, g_buildGetStateAssertCond, "b");
    if (building->state) return;
    int type = BuildQueue_PopNextForBuilding(building);
    if (type != -1) Orders_QueueConstructUnit(g_viewTeam, type, building);
}

extern "C" void __fastcall Build_GetFootprintCenter(Building *building, int *x, int *y) {
    *x = building->tileX + building->type->width / 2;
    *y = building->tileY + building->type->height / 2;
}

extern "C" void __fastcall Multiplayer_WriteInitialSave() {
    char path[260];
    Path_JoinParts(path, g_saveDirectory, DR_STR(g_multiLogSubdir, ""), DR_STR(g_multiLogStem, ""), DR_STR(g_multiLogName, "SAVE.LOG"), DR_STR(g_multiLogExtension, ""));
    Save_EnableLog(path);
    Path_JoinParts(path, g_saveDirectory, DR_STR(g_multiSaveSubdir, ""), DR_STR(g_multiSaveStem, ""), DR_STR(g_multiSaveName, "MULTI.SAV"), DR_STR(g_multiSaveExtension, ""));
    provisional_Save_c_routine_at_0x8f6b0(path, 0);
}
