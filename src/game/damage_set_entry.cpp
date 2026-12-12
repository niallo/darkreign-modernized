#include "game_report.h"

struct DamageTableEntry {
    unsigned short percent;
    unsigned char variation;
    unsigned char chance;
};

struct DamageDefenseDetails {
    char name[64];
    DamageTableEntry *entries;
    unsigned short defaultPercent, defaultVariation, defaultChance;
};

extern "C" {
extern int g_offensiveClasses, g_defensiveClasses;
extern DamageDefenseDetails *g_damageDefenses[];
extern const char g_offenseIndexCondition[], g_defenseIndexCondition[], g_noDefenseEntries[];
extern const char retail_source_path_001dbda4[], retail_source_path_001dbde4[];
extern const char retail_source_path_001dbe08[];
void __fastcall Game_Assert(int, const char *, const char *);
unsigned __fastcall Random_NextLevelSeeded(unsigned);
}

#include "game_error.h"

extern "C" {
extern int g_damageOffenseIndex[];
extern const char g_damageDefenseRange[], g_damageOffenseRange[], g_damageDefenseAllocation[];
extern const char retail_source_path_001dbcf0[], retail_source_path_001dbd34[], retail_source_path_001dbd58[];
void *__fastcall Game_Allocate(unsigned);
}

extern "C" void __fastcall Damage_SetEntry(int defense, int offense, int percent,
                                           int variation, int chance)
{
    if (defense < 0 || defense > g_defensiveClasses)
        Game_Assert(164, retail_source_path_001dbcf0, g_damageDefenseRange);
    if (offense < 0 || offense > 260)
        Game_Assert(165, retail_source_path_001dbd34, g_damageOffenseRange);
    int index = g_damageOffenseIndex[offense];
    if (index == -1)
        return;
    DamageTableEntry *entry;
    if (!g_damageDefenses[defense]->entries) {
        g_damageDefenses[defense]->entries = (DamageTableEntry *)Game_Allocate(260 * sizeof(DamageTableEntry));
        if (!g_damageDefenses[defense]->entries) {
            g_errorFile = retail_source_path_001dbd58;
            g_errorLine = 172;
            Game_Error(3, g_damageDefenseAllocation);
        }
        entry = g_damageDefenses[defense]->entries;
        for (int i = 0; i < 260; ++i, ++entry) {
            entry->percent = g_damageDefenses[defense]->defaultPercent;
            entry->variation = (unsigned char)g_damageDefenses[defense]->defaultVariation;
            entry->chance = (unsigned char)g_damageDefenses[defense]->defaultChance;
        }
    }
    entry = g_damageDefenses[defense]->entries;
    entry[index].percent = (unsigned short)percent;
    entry[index].variation = (unsigned char)variation;
    entry[index].chance = (unsigned char)chance;
}

