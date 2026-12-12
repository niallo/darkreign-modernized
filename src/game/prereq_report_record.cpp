#include "retail_strings.h"

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    void *typeData;
    unsigned char side;
    unsigned char unknown09[3];
    unsigned short *prereqs;
    unsigned int prereqCount;
    unsigned short *makers;
    unsigned int makerCount;
    unsigned int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canMake[9];
    unsigned char canPlan[9];
    unsigned char unknown5b[0x64 - 0x5b];
};

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern PrereqRecord *g_prereqRecords;
extern int g_viewTeam;
extern const char g_prereqReportRecordFile[];
extern const char g_prereqReportRecordFormat[];
void __cdecl Game_Report(int flags, const char *format, ...);
}

// Retail RVA 0xc0ff0 (189 bytes), queue symbol provisional_sub_c0ff0.
// Source path in retail: D:\Dev\Projects\DarkReign\Prereq.c, line 78.
extern "C" void __fastcall Prereq_ReportRecord(unsigned short id) {
    g_reportFile = DR_STR(g_prereqReportRecordFile, "D:\\Dev\\Projects\\DarkReign\\Prereq.c");
    g_reportLine = 78;
    PrereqRecord *rec = &g_prereqRecords[id];
    Game_Report(
        0x1000,
        DR_STR(
            g_prereqReportRecordFormat,
            "TYPE: %d #: %d SIDE: %d PREQ: %d MAKE: %d PLAN: %d REQS: %d %d %d %d MAKERS: %d %d %d %d "
        ),
        id,
        g_prereqRecords[id].unitCount[g_viewTeam],
        rec->side,
        rec->hasPrereqs[g_viewTeam],
        rec->canMake[g_viewTeam],
        rec->canPlan[g_viewTeam],
        rec->prereqs[0],
        rec->prereqs[1],
        rec->prereqs[2],
        rec->prereqs[3],
        rec->makers[0],
        rec->makers[1],
        rec->makers[2],
        rec->makers[3]
    );
}
