// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8b850..0x8b8d9 (137 bytes), Ai.c.
// Existing config/bindings.json symbol: @Save_RegisterTeamMapGridSortList@4.
// Registers a TeamMapGridSortListHeader (tag 0x72, 12 bytes), its pointer array
// (tag 0x01, capacity * 4 bytes), and each active TeamMapGridSortEntry (tag 0x73,
// 16 bytes) for save-game serialization.

#include "retail_strings.h"
#include "save.h"
#include "team_map_grid_sort_list.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);          // RVA 0x28740
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);            // RVA 0x8e250
// Semantic names for existing placeholder bindings @provisional_80d50@4 and @provisional_80d60@4:
void __fastcall Save_RegisterTeamMapGridSortListArray(TeamMapGridSortListHeader *list);  // RVA 0x80d50
void __fastcall Save_RegisterTeamMapGridSortEntry(TeamMapGridSortEntry *entry);          // RVA 0x80d60

extern const char g_aiSortListEntryAssertExpr[]; // RVA 0x1ed668 ("the_sortlist->list[i]")
extern const char g_aiSortListAssertFile[];      // RVA 0x1ed680 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
}

extern "C" void __fastcall Save_RegisterTeamMapGridSortList(TeamMapGridSortListHeader *the_sortlist)
{
    int i;
    if (the_sortlist != 0) {
        Save_RegisterTeamMapGridSortListArray(the_sortlist);
        Save_RegisterBlock(0, the_sortlist, 0x72, sizeof(TeamMapGridSortListHeader));
        Save_RegisterBlock(0, the_sortlist->list, 0x01,
                           the_sortlist->capacity * sizeof(TeamMapGridSortEntry *));
        for (i = 0; i < the_sortlist->count; ++i) {
            if (!the_sortlist->list[i]) {
                DR_ASSERT_FILE_AT(2810,
                                  g_aiSortListAssertFile,
                                  "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                                  g_aiSortListEntryAssertExpr,
                                  "the_sortlist->list[i]");
            }
            Save_RegisterPointer(&the_sortlist->list[i], the_sortlist->list[i], 0x73);
            Save_RegisterTeamMapGridSortEntry(the_sortlist->list[i]);
            Save_RegisterBlock(0, the_sortlist->list[i], 0x73, sizeof(TeamMapGridSortEntry));
        }
    }
}
