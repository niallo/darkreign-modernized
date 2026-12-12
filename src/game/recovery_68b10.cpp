// Retail RVA 0x68b10 (122 B), symbol @UnitPart_FireAtTarget@8.
// From D:\Dev\Projects\DarkReign\Parts.c (lines 1599, 1616).
// Dispatches immediate firing at a target for a unit part based on its primary mode.

#include "retail_strings.h"

struct UnitPart {
    int reserved0[2];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_0[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_4[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix4_8[4];
#endif
    int primaryState;
    int reserved1[8];


    int secondaryState;
};

extern "C" {

extern const char retail_source_path_001e4a48[];
extern const char retail_source_path_001e4a6c[];
extern const char g_partsFireAssertExpr[];
extern const char g_partsFireUnhandledCase[];
extern const char *g_reportFile;
extern int g_reportLine;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __cdecl Game_Report(int level, const char *fmt, ...);
void __fastcall UnitPart_PrepareFiringState(int *stateSlot, UnitPart *part, void *target, int fireNow);

void __fastcall UnitPart_FireAtTarget(UnitPart *part, void *target)
{
    if (!part) {
        DR_ASSERT_AT(1599, retail_source_path_001e4a48, g_partsFireAssertExpr, "p");
    }

    switch (part->primaryState) {
    case 0:
    case 4:
        UnitPart_PrepareFiringState(&part->primaryState, part, target, 1);
        part->secondaryState = 0;
        break;
    case 1:
    case 2:
    case 3:
        UnitPart_PrepareFiringState(&part->secondaryState, part, target, 1);
        break;
    default:
        g_reportFile = DR_STR(retail_source_path_001e4a6c, "D:\\Dev\\Projects\\DarkReign\\Parts.c");
        g_reportLine = 1616;
        Game_Report(1, DR_STR(g_partsFireUnhandledCase, "Unhandled case"));
        break;
    }
}

}
