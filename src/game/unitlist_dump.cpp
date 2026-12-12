// GOG 2.1.0.46 DKREIGN.EXE RVA 0x54170, 218 retail bytes ([0x54170, 0x5424a)).
// Source unit: Unitlist.c (immediately following UnitList_Equals at RVA 0x54120).
// Queue symbol: provisional_sub_54170 -> @UnitList_Dump@4.

#include "game_report.h"
#include "retail_strings.h"
#include "unit_id_handle.h"
#include "unitlist_layout.h"

struct UnitTypeView {
    unsigned char pad00[0x44];
    char name[1];
};

struct UnitDumpView {
    UnitTypeView *type;            // 0x00
    int id;                        // 0x04
    unsigned char pad08[0xd8];     // 0x08..0xdf
    int hitPoints;                 // 0xe0
    unsigned char padE4[0x48];     // 0xe4..0x12b
    int cellX;                     // 0x12c
    int cellY;                     // 0x130
};

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" {
int __fastcall UnitId_IsValid(const UnitId *uid);
int __fastcall provisional_Shared_simulation_tick_getter_071b80(void);

extern const char retail_source_path_001d9f20[];
extern const char retail_source_path_001d9f64[];
extern const char retail_source_path_001d9fb0[];

extern const char g_unitListDumpNullPtrFmt[];
extern const char g_unitListDumpInvalidIdFmt[];
extern const char g_unitListDumpEntryFmt[];
}

extern "C" void __fastcall UnitList_Dump(const UnitList *list) {
    int index = 0;
    UnitListNode *node = list->head;

    while (node != 0) {
        if (node->id.unit == 0) {
            g_reportLine = 430;
            g_reportFile = DR_STR(retail_source_path_001d9f20, "D:\\Dev\\Projects\\DarkReign\\Unitlist.c");
            Game_Report(
                4,
                DR_STR(g_unitListDumpNullPtrFmt, "%4d: Id [%4d] NULL UnitPtr\n"),
                index,
                node->id.id);
        } else if (!UnitId_IsValid(&node->id)) {
            g_reportFile = DR_STR(retail_source_path_001d9f64, "D:\\Dev\\Projects\\DarkReign\\Unitlist.c");
            g_reportLine = 436;
            const UnitDumpView *unit = (const UnitDumpView *)node->id.unit;
            Game_Report(
                4,
                DR_STR(g_unitListDumpInvalidIdFmt, "%4d: Id [%4d] Invalid ID ptr != %d\n"),
                index,
                node->id.id,
                unit->id);
        } else {
            const UnitDumpView *unit = (const UnitDumpView *)node->id.unit;
            g_reportFile = DR_STR(retail_source_path_001d9fb0, "D:\\Dev\\Projects\\DarkReign\\Unitlist.c");
            g_reportLine = 452;
            Game_Report(
                4,
                DR_STR(g_unitListDumpEntryFmt, "%4d: UC (%8d) Id [%4d]: @ %4d,%4d (%4dhp) %s\n"),
                index,
                provisional_Shared_simulation_tick_getter_071b80(),
                unit->id,
                unit->cellX,
                unit->cellY,
                unit->hitPoints,
                unit->type->name);
        }

        index++;
        node = node->next;
    }
}
