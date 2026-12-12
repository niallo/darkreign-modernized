#include "unit_part.h"
#include "sortdisp.h"

// GOG 2.1.0.46, RVA 0x68350. Names are provisional. The retail caller
// walks UnitPart::next before recycling each part. No original TU claim.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
extern const char partRecycleCondition603[];
extern const char retail_source_path_001e42d4[];
extern const char partRecycleCondition229[];
extern const char retail_source_path_001e3e78[];
extern UnitPart *g_freePart;
}

extern "C" void __fastcall provisional_sub_68350(UnitPart *part) {
    if (!part)
        Game_Assert(603, retail_source_path_001e42d4, partRecycleCondition603);
    if (part->display) {
        SortDisplay_RemoveAndFree(part->display);
        part->display = 0;
    }
    if (!part)
        Game_Assert(229, retail_source_path_001e3e78, partRecycleCondition229);
    UnitPart *head = g_freePart;
    part->id = -1;
    part->next = head;
    g_freePart = part;
}
