#include <string.h>
#include "retail_strings.h"
#include "aibuild_plan.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE. Semantic names are descriptive,
// not recovered original names. All entry points use the observed fastcall ABI.
// RVA 0x3f280; queue provenance provisional_sub_3f280.
extern "C" void __fastcall File_CopyBasename(const char *path, char *output) {
    int index = strlen(path) - 2;
    while (index) {
        if (path[index] == '\\') {
            strcpy(output, path + index + 1);
            return;
        }
        --index;
    }
    strcpy(output, path);
}
// RVA 0x3f2f0; queue provenance provisional_sub_3f2f0.
extern "C" void __fastcall File_CopyDirectory(const char *path, char *output) {
    strcpy(output, path);
    int index = strlen(output) - 2;
    while (index) {
        if (output[index] == '\\') {
            output[index + 1] = 0;
            return;
        }
        --index;
    }
    output[0] = 0;
}
// RVA 0x3f980; queue provenance provisional_sub_3f980. Unsigned comparisons.
extern "C" void __fastcall Sort_UnsignedShell(unsigned int *values, int count) {
    for (int gap = count / 2; gap > 0; gap /= 2) {
        for (int index = gap; index < count; ++index) {
            for (int previous = index - gap; previous >= 0; previous -= gap) {
                if (values[previous + gap] >= values[previous]) break;
                unsigned int saved = values[previous];
                values[previous] = values[previous + gap];
                values[previous + gap] = saved;
            }
        }
    }
}
// Same minimal shared layout used by src/mlstring_close.cpp; no owner header exists.
struct MlstringEntry;
struct MlstringTable {
    int tag;
    int count;
    unsigned char *storage;
    MlstringEntry *entries;
    MlstringTable *next;
};
extern "C" {
extern MlstringTable *g_mlstringTables;
void __fastcall Game_FreeSlot(void *slot);
extern const char *g_reportFile;
extern int g_reportLine;
extern char retail_source_path_001d5588[];
extern char g_vectorDirSameTile[];
void __cdecl Game_Report(int category, const char *format, ...);
int __fastcall Units_UnitTypeCount();
extern int g_gridBuildingTypeCount;
}
extern "C" char retail_source_path_001d7590[];
extern "C" char retail_source_path_001d75d0[];
extern "C" char g_aibuildConstructionHeading[];
extern "C" char g_aibuildConstructionEntry[];
// RVA 0x40ca0; queue provenance provisional_sub_40ca0.
extern "C" void __fastcall Mlstring_DestroyTable(MlstringTable *table) {
    MlstringTable *current = g_mlstringTables;
    MlstringTable *previous = 0;
    while (current && current != table) {
        previous = current;
        current = current->next;
    }
    if (previous) previous->next = table->next;
    else g_mlstringTables = table->next;
    if (table->storage) Game_FreeSlot(&table->storage);
    if (table->entries) Game_FreeSlot(&table->entries);
    Game_FreeSlot(&table);
}
// RVA 0x41020; queue provenance provisional_sub_41020.
extern "C" int __fastcall Unitmove_GetVectorDirection(int x, int y, int targetX, int targetY) {
    if (targetX == x && targetY == y) {
        g_reportFile = DR_STR(retail_source_path_001d5588, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c");
        g_reportLine = 91;
        Game_Report(1, DR_STR(g_vectorDirSameTile, "GetVectorDir %d,%d -> %d,%d invalid coz its the same tile"), x, y, targetX, targetY);
        return 0;
    }
    if (targetX == x) return targetY > y ? 6 : 2;
    if (targetY == y) return targetX > x ? 0 : 4;
    if (targetX > x) return targetY > y ? 7 : 1;
    return targetY > y ? 5 : 3;
}
// RVA 0x4a620; queue provenance provisional_sub_4a620.
extern "C" void __fastcall Aibuild_ReportConstruction(AibuildTeam *team) {
    g_reportFile = DR_STR(retail_source_path_001d7590, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 635;
    Game_Report(256, DR_STR(g_aibuildConstructionHeading, "Under Construction List\n"));
    for (int type = 0; type < Units_UnitTypeCount() + g_gridBuildingTypeCount + 1; ++type) {
        g_reportLine = 637;
        g_reportFile = DR_STR(retail_source_path_001d75d0, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        Game_Report(256, DR_STR(g_aibuildConstructionEntry, "   Type #%2d, Nr %d\n"), type, g_aibuildConstructionCounts[team->id][type]);
    }
}
