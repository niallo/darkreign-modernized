#include <stdio.h>
#include "game_report.h"
#include "unitinit.h"

// Provisional field layout for Aip (consistent with src/aip.cpp, total size 0x1490).
// Offsets 0xa00..0x135f are the three 200-entry match-up arrays initialized and updated
// by provisional_sub_123d0.
struct Aip {
    char unknown00[0xa10];
    UnitType *matchUpType[200];
    float matchUpAmount[200];
    unsigned int matchUpUnknown[200];
    char filename[0x1490 - 0x1360];
};

extern "C" {
int __fastcall ParseIt_GetArrayCount(void *, const char *, int *);
char *__fastcall ParseIt_LookupIndexedString(void *, const char *, int *, char *);
float __fastcall ParseIt_LookupIndexedFloat(void *, const char *, int *);
unsigned short __fastcall Prereq_FindTypeId(const char *);
int __fastcall Prereq_GetUnitTypeId(int);
void __fastcall Game_Assert(int, const char *, const char *);

extern int g_tacticsPostInitFlag;
extern int accountErrorExpansion;
extern int accountErrorBase;

extern char aipMatchLoadingFile[];
extern char aipMatchLoading[];
extern char aipMatchListKey[];
extern char aipMatchCountFile[];
extern char aipMatchCount[];
extern char aipMatchUnitKey[];
extern char aipMatchTargetKey[];
extern char aipMatchAmountKey[];
extern char aipMatchLowerCondition[];
extern char aipMatchLowerFile[];
extern char aipMatchUpperCondition[];
extern char aipMatchUpperFile[];
extern char aipMatchUnknownFile[];
extern char aipMatchUnknown[];
}

extern "C" void __fastcall provisional_sub_123d0(void *parser, Aip *aip)
{
    int status;
    float amount;
    char unitName[80];
    char targetName[80];
    char key[256];

    g_reportFile = aipMatchLoadingFile;
    g_reportLine = 531;
    Game_Report(512, aipMatchLoading);

    for (int i = 0; i < 200; ++i) {
        aip->matchUpType[i] = 0;
        aip->matchUpAmount[i] = 0.0f;
        aip->matchUpUnknown[i] = 0;
    }

    int count = ParseIt_GetArrayCount(parser, aipMatchListKey, &status);
    g_reportFile = aipMatchCountFile;
    g_reportLine = 553;
    Game_Report(512, aipMatchCount, count);

    for (int entry = 0; entry < count; ++entry) {
        sprintf(key, aipMatchUnitKey, entry);
        ParseIt_LookupIndexedString(parser, key, &status, unitName);
        sprintf(key, aipMatchTargetKey, entry);
        ParseIt_LookupIndexedString(parser, key, &status, targetName);
        sprintf(key, aipMatchAmountKey, entry);
        amount = ParseIt_LookupIndexedFloat(parser, key, &status);

        int unitId = Prereq_FindTypeId(unitName);
        int targetId = Prereq_FindTypeId(targetName);

        if (!targetId || (g_tacticsPostInitFlag && !unitId)) {
            g_reportFile = aipMatchUnknownFile;
            g_reportLine = 581;
            Game_Report(1, aipMatchUnknown, targetId ? unitName : targetName);
            if (g_tacticsPostInitFlag)
                accountErrorExpansion = 1;
            else
                accountErrorBase = 1;
        } else if (unitId && targetId) {
            unitId = Prereq_GetUnitTypeId(unitId);
            targetId = Prereq_GetUnitTypeId(targetId);
            aip->matchUpType[unitId] = Units_GetUnitType(targetId);
            if (unitId < 0)
                Game_Assert(606, aipMatchLowerFile, aipMatchLowerCondition);
            if (unitId >= 200)
                Game_Assert(607, aipMatchUpperFile, aipMatchUpperCondition);
            aip->matchUpAmount[unitId] = amount;
        }
    }
}
