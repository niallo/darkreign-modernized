// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// RVA 0x3ec80 (280 bytes, [0x3ec80, 0x3ed98)), queue symbol: provisional_sub_3ec80
// Profile: vc42-squad

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "retail_strings.h"

extern "C" {
extern char g_utilsMonthNames[12][12];
extern char g_utilsWeekdayNames[7][12];
extern char g_utilsOrdinalThTeen[];
extern char g_utilsOrdinalThEleven[];
extern char g_utilsOrdinalSt[];
extern char g_utilsOrdinalThTwelve[];
extern char g_utilsOrdinalNd[];
extern char g_utilsOrdinalThThirteen[];
extern char g_utilsOrdinalRd[];
extern char g_utilsOrdinalThDefault[];
extern char g_utilsDateFmtWithWeekday[];
extern char g_utilsDateFmtNoWeekday[];
}

extern "C" int __fastcall Utils_FormatDate(int day, int month, int year, char *outBuf, int includeWeekday) {
    struct tm dateInfo;
    char suffix[12];

    dateInfo.tm_sec = 0;
    dateInfo.tm_min = 0;
    dateInfo.tm_hour = 0;
    dateInfo.tm_mday = day;
    dateInfo.tm_mon = month - 1;
    dateInfo.tm_year = year - 1900;
    dateInfo.tm_isdst = -1;
    mktime(&dateInfo);

    if (day == 11 || day == 12) {
        memcpy(suffix, DR_STR(g_utilsOrdinalThTeen, "th"), 3);
    } else {
        switch (day % 10) {
        case 1:
            if (day == 11) {
                memcpy(suffix, DR_STR(g_utilsOrdinalThEleven, "th"), 3);
            } else {
                memcpy(suffix, DR_STR(g_utilsOrdinalSt, "st"), 3);
            }
            break;
        case 2:
            if (day == 12) {
                memcpy(suffix, DR_STR(g_utilsOrdinalThTwelve, "th"), 3);
            } else {
                memcpy(suffix, DR_STR(g_utilsOrdinalNd, "nd"), 3);
            }
            break;
        case 3:
            if (day == 13) {
                memcpy(suffix, DR_STR(g_utilsOrdinalThThirteen, "th"), 3);
            } else {
                memcpy(suffix, DR_STR(g_utilsOrdinalRd, "rd"), 3);
            }
            break;
        default:
            memcpy(suffix, DR_STR(g_utilsOrdinalThDefault, "th"), 3);
            break;
        }
    }

    if (includeWeekday) {
        sprintf(outBuf,
                DR_STR(g_utilsDateFmtWithWeekday, "%s the %d%s of %s, %d"),
                g_utilsWeekdayNames[dateInfo.tm_wday],
                day,
                suffix,
                g_utilsMonthNames[month - 1],
                year);
    } else {
        sprintf(outBuf,
                DR_STR(g_utilsDateFmtNoWeekday, "%d%s of %s, %d"),
                day,
                suffix,
                g_utilsMonthNames[month - 1],
                year);
    }

    return 0;
}
