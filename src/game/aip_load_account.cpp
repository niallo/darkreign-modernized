#include <stdio.h>
#include "game_report.h"

struct Aip;
struct Account;

extern "C" {
extern int g_tacticsPostInitFlag, accountErrorExpansion, accountErrorBase;
int __fastcall ParseIt_GetArrayCount(void *, const char *, int *);
int __fastcall ParseIt_LookupIndexedInt(void *, const char *, int *);
char *__fastcall ParseIt_LookupIndexedString(void *, const char *, int *, char *);
Account *__fastcall provisional_sub_4fb30(int);
void __fastcall provisional_sub_4fc50(Account *, int, int, int, int);
unsigned short __fastcall Prereq_FindTypeId(const char *);
void __fastcall provisional_sub_4fd70(Account *, int, int, int, int);
extern const char file81[];
extern const char loadingAccount[];
extern const char file89[];
extern const char invalidAccount[];
extern const char priorityKey[];
extern const char buildTypeKey[];
extern const char file134[];
extern const char levelCountMessage[];
extern const char file148[];
extern const char levelMessage[];
extern const char itemKey[];
extern const char amountKey[];
extern const char file167[];
extern const char nodeMessage[];
extern const char file175[];
extern const char unknownItem[];
}

extern "C" Account *__fastcall provisional_sub_11ac0(void *parser, Aip *, const char *name)
{
    int counts[512], priorities[512], buildTypes[512];
    char key[256], item[80];
    int error, node;
    int levels = 0;
    int previous = -1;

    g_reportFile = file81;
    g_reportLine = 81;
    Game_Report(512, loadingAccount);
    int entries = ParseIt_GetArrayCount(parser, name, &error);
    if (error) {
        g_reportFile = file89;
        g_reportLine = 89;
        Game_Report(1, invalidAccount, name);
    }
    for (node = 0; node < entries; ++node) {
        sprintf(key, priorityKey, name, node);
        int priority = ParseIt_LookupIndexedInt(parser, key, &error);
        if (priority != previous) {
            priorities[levels] = priority;
            previous = priority;
            ++levels;
            counts[levels - 1] = 1;
            sprintf(key, buildTypeKey, name, node);
            buildTypes[levels - 1] = ParseIt_LookupIndexedInt(parser, key, &error);
        } else {
            ++counts[levels - 1];
        }
    }

    g_reportFile = file134;
    g_reportLine = 134;
    Game_Report(512, levelCountMessage, levels);
    Account *account = provisional_sub_4fb30(levels);
    int entry = 0;
    for (int level = 0; level < levels; ++level) {
        g_reportFile = file148;
        g_reportLine = 148;
        Game_Report(256, levelMessage, level, priorities[level], counts[level], buildTypes[level]);
        provisional_sub_4fc50(account, level, priorities[level], counts[level], buildTypes[level]);
        for (node = 0; node < counts[level]; ++node, ++entry) {
            sprintf(key, itemKey, name, entry);
            ParseIt_LookupIndexedString(parser, key, &error, item);
            sprintf(key, amountKey, name, entry);
            int amount = ParseIt_LookupIndexedInt(parser, key, &error);
            g_reportFile = file167;
            g_reportLine = 167;
            Game_Report(512, nodeMessage, item, priorities[level], buildTypes[level], amount);
            int id = Prereq_FindTypeId(item);
            if (!id) {
                g_reportFile = file175;
                g_reportLine = 175;
                Game_Report(1, unknownItem, item, name);
                if (g_tacticsPostInitFlag)
                    accountErrorExpansion = 1;
                else
                    accountErrorBase = 1;
                id = 1;
            }
            provisional_sub_4fd70(account, level, node, id, amount);
        }
    }
    return account;
}
