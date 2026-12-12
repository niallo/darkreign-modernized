#include "region_stats.h"
#include "unit_type.h"
#include "retail_strings.h"
#include "game_report.h"
#include <stdio.h>
#include <stdarg.h>

// GOG 2.1.0.46 decoded DKREIGN.EXE. Local partial views retain unknown
// storage; field names describe only the operations demonstrated by retail.
struct PendingCollection {
    unsigned char unknownPrefix[0x2f0];
    int enabled, count, complete;
};
struct WordTriple { unsigned first, second, third; };
struct TripleOwner {
    unsigned char unknownPrefix[0x84];
    WordTriple value;
};
struct TextRecord {
    char key[0x58];
    char resolvedText[0x100];
};
struct AllocatedRecord {
    unsigned char unknownPrefix[0x20];
    AllocatedRecord *next;
};
struct IntrusiveLink { IntrusiveLink *previous, *next; };
struct IntrusiveChain { IntrusiveLink *head, *tail; };
struct PointerRecord { void *value; unsigned firstState, secondState; };

extern "C" {
extern void *mpSlots[200][6];
extern volatile unsigned g_reportCategoryMask;
extern char retail_report_wrapper_formatting_interval_002352b8[];
extern const char retail_source_path_001e18d8[];
extern const char *g_reportFile;
extern int g_reportLine;
int __fastcall provisional_sub_40dd0(const char *, char *, int, int);
void __fastcall Game_FreeSlot(void *);

// RVA 0x4b5c0; queue provenance provisional_sub_4b5c0.
void __fastcall PendingCollection_Reset(PendingCollection *collection) {
    collection->enabled = 1;
    collection->count = 0;
    collection->complete = 0;
}
// RVA 0x512b0; queue provenance provisional_sub_512b0.
void __fastcall TripleOwner_CopyValue(TripleOwner *owner, WordTriple *output) {
    *output = owner->value;
}
// RVA 0x55610; queue provenance provisional_sub_55610.
void *__fastcall Mp_GetUnitEquivalent(UnitType *type, int slot) {
    return mpSlots[type->index][slot];
}
// RVA 0x5ad80; queue provenance provisional_sub_5ad80.
// Behavioral tier under vc42-squad: indexed absolute operands become one
// record pointer, and INC/ADD memory operations become load/add/store pairs.
// This is ordinary nonvolatile engine state. Signed comparisons and update
// order are retained. Integer overflow relies on the pinned VC4.2 emitted
// 32-bit wrapping arithmetic; other compilers require separate verification.
void __fastcall RegionStats_AddCell(int row, int column, int index) {
    RegionStats *stats = &g_regionStats[index];
    ++stats->cellCount;
    if (stats->minColumn > column) stats->minColumn = column;
    if (stats->maxColumn < column) stats->maxColumn = column;
    if (stats->minRow > row) stats->minRow = row;
    if (stats->maxRow < row) stats->maxRow = row;
    stats->rowSum += row;
    stats->columnSum += column;
}
// RVA 0x61b50; Tlog.c line 37; queue provenance provisional_sub_61b50.
void __cdecl Tlog_Report(const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    vsprintf(retail_report_wrapper_formatting_interval_002352b8, format, arguments);
    va_end(arguments);
    g_reportFile = DR_STR(retail_source_path_001e18d8, "D:\\Dev\\Projects\\DarkReign\\Tlog.c");
    g_reportLine = 37;
    Game_Report(64, retail_report_wrapper_formatting_interval_002352b8);
}
// RVA 0x621b0 / 0x621d0. Return width is AL, as at retail SETNE.
// Queue provenance provisional_sub_621b0 / provisional_sub_621d0.
// Behavioral tier: TEST's register operands are exchanged; flags, two volatile
// reads, final store and AL result are identical. No encoding trials needed.
unsigned char __fastcall Game_DisableReportCategories(unsigned categories) {
    unsigned char wasEnabled = (categories & g_reportCategoryMask) != 0;
    g_reportCategoryMask &= ~categories;
    return wasEnabled;
}
unsigned char __fastcall Game_EnableReportCategories(unsigned categories) {
    unsigned char wasEnabled = (categories & g_reportCategoryMask) != 0;
    g_reportCategoryMask |= categories;
    return wasEnabled;
}
// RVA 0x62b20; queue provenance provisional_sub_62b20.
void __fastcall TextRecord_Resolve(TextRecord *record) {
    provisional_sub_40dd0(record->key, record->resolvedText, 256, 1);
}
// RVA 0x644d0; queue provenance provisional_sub_644d0.
// The caller's head slot is deliberately left unchanged by retail.
void __fastcall AllocatedRecord_FreeChain(AllocatedRecord **head) {
    AllocatedRecord *record = *head;
    while (record) {
        AllocatedRecord *next = record->next;
        Game_FreeSlot(&record);
        record = next;
    }
}
// RVA 0x64670; payload starts immediately after the two link pointers.
// Queue provenance provisional_sub_64670.
void __fastcall IntrusiveChain_Append(void *payload, IntrusiveChain *chain) {
    if (payload && chain) {
        IntrusiveLink *link = (IntrusiveLink *)payload - 1;
        if (!chain->head) chain->head = link;
        if (chain->tail) chain->tail->next = link;
        link->previous = chain->tail;
        link->next = 0;
        chain->tail = link;
    }
}
// RVA 0x64990; queue provenance provisional_sub_64990.
void *__fastcall IntrusiveChain_GetNeighbor(int direction, void *payload) {
    if (payload) {
        IntrusiveLink *link = (IntrusiveLink *)payload - 1;
        link = direction == 1 ? link->next : link->previous;
        payload = link ? link + 1 : 0;
    }
    return payload;
}
// RVA 0x64b40; queue provenance provisional_sub_64b40.
PointerRecord *__fastcall PointerRecord_Init(void *value, PointerRecord *record) {
    if (record && value) {
        record->value = value;
        record->firstState = 0;
        record->secondState = 0;
    }
    return record;
}
}
