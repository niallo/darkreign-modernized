// LP64 override for src/mp_team_settings.cpp:
// 1. Accesses g_teamData[i].value24C / value250 directly (TeamData is larger on LP64
//    because globalTrailPtrs[60] holds 64-bit pointers, shifting value24C past 0x24c).
// 2. Iterates mpSlots[0..199] by count rather than comparing against &mpEnd across
//    separate global variables.

#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_type.h"
#include <string.h>

struct UnitDefinition;
struct TeamStartEntry {
    UnitDefinition *definition;
    int count;
};

extern "C" {
extern unsigned char teamsConfigured, g_mpUseThreeRigs;
extern int g_tacticsUsePrimarySession;
extern int startListIndex[9];
LinkList *startLists[6] = {};
extern const char retail_source_path_001da178[];
int __fastcall NetSession_IsActive();
void __fastcall Unit_SpawnAtRandomTile(int team, UnitDefinition *definition);

extern int mpPending;
extern void *mpSlots[200][6];
extern const char retail_source_path_001da1cc[];
extern const char mpMissingType[];
extern const char *g_errorFile;
extern int g_errorLine;
UnitType *__fastcall Units_FindUnitType(const char *);
void __fastcall Game_FreeSlot(void *);
void __cdecl Game_Error(int, const char *, ...);

void __fastcall provisional_sub_55330()
{
    if (!teamsConfigured)
        return;
    g_reportFile = DR_STR(retail_source_path_001da178, "D:\\Dev\\Projects\\DarkReign\\Mp.c");
    g_reportLine = 358;
    Game_Report(4, "MP_Teams - Using %s", g_mpUseThreeRigs ? "3 rigs" : "default units");
    if (!g_mpUseThreeRigs)
        return;
    for (int i = 0; i < 9; ++i) {
        if ((NetSession_IsActive() || g_tacticsUsePrimarySession) && !g_teamData[i].type)
            continue;
        if (startListIndex[i] == -1 || g_teamData[i].value24C <= 0 ||
            !g_teamData[i].value250 || !startLists[startListIndex[i]])
            continue;
        for (int j = 0; j < startLists[startListIndex[i]]->count; ++j) {
            TeamStartEntry *entry = static_cast<TeamStartEntry *>(List_At(startLists[startListIndex[i]], j));
            for (int k = 0; k < entry->count; ++k)
                Unit_SpawnAtRandomTile(i, entry->definition);
        }
    }
}

void __fastcall provisional_mp_55550() {
    if (mpPending == 1) {
        for (int i = 0; i < 200; ++i) {
            void **row = mpSlots[i];
            UnitType *sorted[6];
            memset(sorted, 0, sizeof(sorted));
            for (int j = 0; j < 6; ++j) {
                if (row[j]) {
                    UnitType *type = Units_FindUnitType(static_cast<const char *>(row[j]));
                    if (!type) {
                        g_errorFile = DR_STR(retail_source_path_001da1cc, "D:\\Dev\\Projects\\DarkReign\\Mp.c");
                        g_errorLine = 516;
                        Game_Error(4, DR_STR(mpMissingType, "Unable to find unit type '%s'"), row[j]);
                    }
                    unsigned char sideSlot = type->unknownfa0[0];
                    if (sideSlot < 6) {
                        sorted[sideSlot] = type;
                    }
                    Game_FreeSlot(&row[j]);
                }
            }
            memcpy(row, sorted, sizeof(sorted));
        }
    }
    mpPending = 0;
}
}
