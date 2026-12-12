#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x9b330..0x9b3e1
// (Tfendcnd.c ID list text writer, formerly @provisional_sub_9b330@12).
#include "genllist_types.h"
#include "retail_strings.h"
#include <stdio.h>

extern "C" {
void __fastcall provisional_sub_6ac30(GenList *gll);
void *__fastcall GLL_GetCurrentReference(GenList *gll);
void __fastcall provisional_sub_6ae90(GenList *gll);

extern const char g_tfendcndIdListInitEmpty[]; // RVA 0x1f368c: ""
extern const char g_tfendcndIdListInitFmt[];   // RVA 0x1f3690: "%*s"
extern const char g_tfendcndIdListWrapEmpty[]; // RVA 0x1f3694: ""
extern const char g_tfendcndIdListWrapFmt[];   // RVA 0x1f3698: "\n%*s"
extern const char g_tfendcndIdListItemFmt[];   // RVA 0x1f36a0: "%4d  "
extern const char g_tfendcndIdListNewline[];   // RVA 0x1f36a8: "\n"

int __fastcall Tfendcnd_WriteIdList(FILE *fp, GenList *list, int indent)
{
    int col = 0;

    if (list && !GLL_Empty(list)) {
        fprintf(fp, DR_STR(g_tfendcndIdListInitFmt, "%*s"), indent, DR_STR(g_tfendcndIdListInitEmpty, ""));
        provisional_sub_6ac30(list);
        while (!GLL_OffRight(list)) {
            if (col > 80) {
                fprintf(fp, DR_STR(g_tfendcndIdListWrapFmt, "\n%*s"), indent, DR_STR(g_tfendcndIdListWrapEmpty, ""));
            }
            fprintf(fp, DR_STR(g_tfendcndIdListItemFmt, "%4d  "), static_cast<int>(reinterpret_cast<dr_iptr>(GLL_GetCurrentReference(list))));
            col += 6;
            provisional_sub_6ae90(list);
        }
        fprintf(fp, DR_STR(g_tfendcndIdListNewline, "\n"));
    }

    return 1;
}
}
