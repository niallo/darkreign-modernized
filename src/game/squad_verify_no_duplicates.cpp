#include "game_report.h"
#include "linklist.h"

// Retail RVA 0x3420 (185 B, provisional_sub_3420, profile vc42-squad).
extern "C" int __fastcall SquadList_VerifyNoDuplicates(
    LinkList *list, const char *callerFile, int callerLine) {
    int i;
    int j;
    int clean;

    for (i = 0; i < list->count; ++i) {
        List_At(list, i);
    }

    do {
        clean = 1;
        for (i = 0; clean && i < list->count; ++i) {
            for (j = i + 1; clean && j < list->count; ++j) {
                void *first = List_At(list, i);
                if (first == List_At(list, j)) {
                    g_reportFile = callerFile;
                    g_reportLine = callerLine;
                    Game_Report(
                        1,
                        "(Caller)    Squad list contains duplicate squads - Fixing");
                    List_RemoveFirst(list, first);
                    clean = 0;
                }
            }
        }
    } while (!clean);

    return 1;
}
