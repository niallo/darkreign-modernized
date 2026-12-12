// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9aa50, 0x9aadf) (143 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 1185).
// Former queue symbol: provisional_sub_9aa50.
// Parses a region condition entry: reads (regionId, requiredCount), resolves the region,
// reads the linked integer list, and computes the count delta.

#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

struct GllList {
    void *head;
    void *tail;
    void *current;
    int count;
};

struct TfendcndRegionCondition {
    int kind;
    int regionId;
    void *region;
    GllList *idList;
    int requiredCount;
    int countDelta;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerPair(TextReader *reader, int *outFirst, int *outSecond);
int __fastcall Tfparse_ReadLinkedIntegers(TextReader *reader, GllList *list);
void *__fastcall Region_FindById(int regionId);
GllList *__fastcall GLL_Create(void);

// Existing retail .data string binding in config/bindings.json (0x1f33b0).
extern const char retail_source_path_001f33b0[];
// Proposed binding for retail .data string at RVA 0x1f33d8.
extern const char g_tfendcndRegionNotExistError[];

int __fastcall Tfendcnd_ParseRegionCondition(TextReader *reader, TfendcndRegionCondition *condition)
{
    int ok;

    if (!Tfparse_ReadIntegerPair(reader, &condition->regionId, &condition->requiredCount)) {
        return 0;
    }

    condition->region = Region_FindById(condition->regionId);
    if (!condition->region) {
        g_reportFile = DR_STR(retail_source_path_001f33b0, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_reportLine = 1185;
        Game_Report(
            1,
            DR_STR(g_tfendcndRegionNotExistError, "Region %d does not exist"),
            condition->regionId);
        return 0;
    }

    condition->idList = GLL_Create();
    ok = Tfparse_ReadLinkedIntegers(reader, condition->idList);
    if (ok) {
        if (condition->requiredCount != 0) {
            condition->countDelta = condition->idList->count - condition->requiredCount;
        } else {
            condition->countDelta = 0;
        }
    }

    return ok;
}
}
