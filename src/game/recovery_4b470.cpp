#include "linklist.h"
#include "game_report.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x4b470, formerly provisional_sub_4b470.
// Aibuild.c diagnostic helper. Only the accessed resource-record prefix is
// modeled here; AiResourceSite describes a different, 16-byte-prefix record.
struct AiBuildResourceEntry {
    int x;
    int y;
    int id;
};

extern "C" {
extern LinkList g_resourceLists[2];
extern const char retail_source_path_001d7cb8[];
extern const char retail_source_path_001d7cf4[];
extern const char g_dumpResourceFormat[];
extern const char g_resourceEntryFormat[];
void *__fastcall Resource_FindById(int id);
}

static inline AiBuildResourceEntry *AiBuild_GetLiveResource(int list, int index)
{
    AiBuildResourceEntry *entry =
        (AiBuildResourceEntry *)List_At(&g_resourceLists[list], index);
    if (entry && !Resource_FindById(entry->id))
        entry = 0;
    return entry;
}

extern "C" void __fastcall AiBuild_DumpResourceList(int list)
{
    g_reportFile = DR_STR(retail_source_path_001d7cb8,
                         "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 1577;
    Game_Report(256, DR_STR(g_dumpResourceFormat, "Dumping resource %d\n"), list);
    int index = 0;
    AiBuildResourceEntry *entry = AiBuild_GetLiveResource(list, index);
    while (entry) {
        g_reportFile = DR_STR(retail_source_path_001d7cf4,
                             "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 1582;
        Game_Report(256, DR_STR(g_resourceEntryFormat, "   #%d (%d, %d) id %d\n"),
                    index, entry->x, entry->y, entry->id);
        entry = AiBuild_GetLiveResource(list, ++index);
    }
}
