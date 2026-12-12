#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

extern "C" {
extern char g_utilsFuzzyQuarterTo[14];    // retail RVA 0x1d473c
extern char g_utilsFuzzyJustBefore[13];   // retail RVA 0x1d474c
extern char g_utilsFuzzyMinutesTo[15];    // retail RVA 0x1d475c
extern char g_utilsFuzzyExactly[9];       // retail RVA 0x1d476c
extern char g_utilsFuzzyJustPast[11];     // retail RVA 0x1d4778
extern char g_utilsFuzzyQuarterPast[16];  // retail RVA 0x1d4784
extern char g_utilsFuzzyHalfPast[11];     // retail RVA 0x1d4794
extern char g_utilsFuzzyMinutesPast[17];  // retail RVA 0x1d47a0
extern char g_utilsFuzzyMidnight[10];     // retail RVA 0x1d47b4
extern char g_utilsFuzzyMidday[8];        // retail RVA 0x1d47c0
extern char g_utilsFuzzyHourClock[12];    // retail RVA 0x1d47c8
extern char g_utilsFuzzyHour[4];          // retail RVA 0x1d47d4
extern char g_utilsFuzzyJoin[5];          // retail RVA 0x1d47d8
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3fa60, 0x3fc7f) (543 B).
// Queue provenance: provisional_sub_3fa60. Fastcall ECX hour, EDX minute; RET 8.
// Invalid inputs set status but still format; signed hour/minute arithmetic is
// intentionally retained under the pinned VC4.2 profile. Tail includes switch tables.
extern "C" int __fastcall Utils_FormatFuzzyTime(int hour, int minute, char *destination, int includeOclock) {
    char minuteText[32];
    char hourText[32];
    int status = 0;
    if (hour < 0 || hour > 23) status = -1;
    if (minute < 0 || minute > 59) status = -1;
    if (minute > 30) {
        ++hour;
        if (hour > 23) hour = 0;
        switch (minute) {
        case 45: memcpy(minuteText, DR_STR(g_utilsFuzzyQuarterTo, " a quarter to"), 14); break;
        case 59: memcpy(minuteText, DR_STR(g_utilsFuzzyJustBefore, " just before"), 13); break;
        default: sprintf(minuteText, DR_STR(g_utilsFuzzyMinutesTo, " %d minutes to"), 60 - minute); break;
        }
    } else {
        switch (minute) {
        case 0: memcpy(minuteText, DR_STR(g_utilsFuzzyExactly, " exactly"), 9); break;
        case 1: memcpy(minuteText, DR_STR(g_utilsFuzzyJustPast, " just past"), 11); break;
        case 15: memcpy(minuteText, DR_STR(g_utilsFuzzyQuarterPast, " a quarter past"), 16); break;
        case 30: memcpy(minuteText, DR_STR(g_utilsFuzzyHalfPast, " half past"), 11); break;
        default: sprintf(minuteText, DR_STR(g_utilsFuzzyMinutesPast, " %d minutes past"), minute); break;
        }
    }
    switch (hour) {
    case 0:
        memcpy(hourText, DR_STR(g_utilsFuzzyMidnight, " midnight"), 10);
        break;
    case 12:
        memcpy(hourText, DR_STR(g_utilsFuzzyMidday, " midday"), 8);
        break;
    default:
        if (hour > 12) hour -= 12;
        if (includeOclock) sprintf(hourText, DR_STR(g_utilsFuzzyHourClock, " %d o'clock"), hour);
        else sprintf(hourText, DR_STR(g_utilsFuzzyHour, " %d"), hour);
        break;
    }
    sprintf(destination, DR_STR(g_utilsFuzzyJoin, "%s%s"), minuteText, hourText);
    return status;
}
