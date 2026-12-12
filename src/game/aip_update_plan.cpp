// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x11dd0, 0x11fc4) (500 bytes).
// Aip.c routine that loads the transport type and unit construction program
// (UCP) accounts, budgets, and max reserves into an Aip structure.
// Provisional queue symbol: @provisional_sub_11dd0@8.
// Original function name and Aip fields outside the observed offsets remain provisional.
#include <stdio.h>
#include "game_report.h"
#include "retail_strings.h"

struct AibuildAccount;

struct AipPlanView {
    unsigned char unknown00[0x8c];
    AibuildAccount **constructionProgram;
    int *accountBudgets;
    int *accountMaxReserves;
    int repairBuildings;
    int transportTypeId;
};

extern "C" {
char *__fastcall ParseIt_LookupString(void *parser, const char *key, int *error, char *out);
unsigned short __fastcall Prereq_FindTypeId(const char *name);
AibuildAccount **__fastcall provisional_Aibuild_04f8a0(void);
int __fastcall ParseIt_GetArrayCount(void *parser, const char *key, int *error);
char *__fastcall ParseIt_LookupIndexedString(void *parser, const char *key, int *error, char *out);
int __fastcall ParseIt_LookupIndexedInt(void *parser, const char *key, int *error);
AibuildAccount *__fastcall provisional_sub_11ac0(void *parser, AipPlanView *aip, const char *name);
void __fastcall provisional_sub_4f9f0(AibuildAccount **program, int accountIndex, AibuildAccount *account);

extern const char g_aipTransportKey[];
extern const char g_aipLoadUcpFile[];
extern const char g_aipLoadingUcpMessage[];
extern const char g_aipUcpKey[];
extern const char g_aipAccountCountFile[];
extern const char g_aipAccountCountFormat[];
extern const char g_aipAccountNameFormat[];
extern const char g_aipAccountBudgetFormat[];
extern const char g_aipAccountMaxReserveFormat[];
extern const char g_aipLoadAccountFile[];
extern const char g_aipLoadAccountFormat[];
}

extern "C" void __fastcall Aip_LoadUnitConstructionProgram(void *parser, AipPlanView *aip)
{
    char key[256];
    char name[80];
    int accountCount;
    int budget;
    int maxReserve;
    int error;
    int i;

    name[0] = '\0';
    ParseIt_LookupString(parser, DR_STR(g_aipTransportKey, "transport"), &error, name);
    aip->transportTypeId = Prereq_FindTypeId(name);

    aip->constructionProgram = provisional_Aibuild_04f8a0();
    g_reportFile = DR_STR(g_aipLoadUcpFile, "D:\\Dev\\Projects\\DarkReign\\Aip.c");
    g_reportLine = 242;
    Game_Report(512, DR_STR(g_aipLoadingUcpMessage, "Loading UCP"));

    for (i = 0; i < 32; ++i) {
        aip->accountBudgets[i] = 0;
        aip->accountMaxReserves[i] = 0;
    }

    accountCount = ParseIt_GetArrayCount(parser, DR_STR(g_aipUcpKey, "unit_construction_program"), &error);
    g_reportFile = DR_STR(g_aipAccountCountFile, "D:\\Dev\\Projects\\DarkReign\\Aip.c");
    g_reportLine = 257;
    Game_Report(512, DR_STR(g_aipAccountCountFormat, "Account Count: %d."), accountCount);

    for (i = 0; i < accountCount; ++i) {
        sprintf(key, DR_STR(g_aipAccountNameFormat, "unit_construction_program[%d].account_name"), i);
        ParseIt_LookupIndexedString(parser, key, &error, name);

        sprintf(key, DR_STR(g_aipAccountBudgetFormat, "unit_construction_program[%d].budget"), i);
        budget = ParseIt_LookupIndexedInt(parser, key, &error);
        if (budget < 0 || error)
            budget = 0;

        sprintf(key, DR_STR(g_aipAccountMaxReserveFormat, "unit_construction_program[%d].max_reserve"), i);
        maxReserve = ParseIt_LookupIndexedInt(parser, key, &error);
        if (maxReserve < 0 || error)
            maxReserve = 0;

        g_reportFile = DR_STR(g_aipLoadAccountFile, "D:\\Dev\\Projects\\DarkReign\\Aip.c");
        g_reportLine = 280;
        Game_Report(512, DR_STR(g_aipLoadAccountFormat, "Loading account %s with a budget of %d max reserve %d."), name, budget, maxReserve);

        AibuildAccount *account = provisional_sub_11ac0(parser, aip, name);
        provisional_sub_4f9f0(aip->constructionProgram, i, account);
        if (i != 0) {
            aip->accountBudgets[i] = budget;
            aip->accountMaxReserves[i] = maxReserve;
        }
    }
}
