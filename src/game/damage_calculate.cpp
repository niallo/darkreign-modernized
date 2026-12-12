#include "game_report.h"

struct DamageEntry {
    unsigned short percent;
    unsigned char variation;
    unsigned char chance;
};

struct DamageDefense {
    char name[64];
    DamageEntry *entries;
};

extern "C" {
extern int g_offensiveClasses, g_defensiveClasses;
extern DamageDefense *g_damageDefenses[];
extern const char g_offenseIndexCondition[], g_defenseIndexCondition[], g_noDefenseEntries[];
extern const char retail_source_path_001dbda4[], retail_source_path_001dbde4[];
extern const char retail_source_path_001dbe08[];
void __fastcall Game_Assert(int, const char *, const char *);
unsigned __fastcall Random_NextLevelSeeded(unsigned);
}

static inline void checkIndex(int valid, int line, const char *file, const char *condition)
{
    if (valid)
        return;
    Game_Assert(line, file, condition);
}

extern "C" int __fastcall Damage_Calculate(int offense, int defense, int baseDamage,
                                            int scale, int radius, int distance, int *fullDamage)
{
    checkIndex(offense < g_offensiveClasses, 250, retail_source_path_001dbda4, g_offenseIndexCondition);
    checkIndex(defense < g_defensiveClasses, 251, retail_source_path_001dbde4, g_defenseIndexCondition);

    if (distance > radius) {
        *fullDamage = 0;
        return 0;
    }
    DamageDefense *type = g_damageDefenses[defense];
    if (!type->entries) {
        g_reportFile = retail_source_path_001dbe08;
        g_reportLine = 265;
        Game_Report(1, g_noDefenseEntries, defense, type->name);
        return baseDamage;
    }

    DamageEntry *entry = &type->entries[offense];
    if (entry->chance) {
        *fullDamage = Random_NextLevelSeeded(100) < entry->chance;
        if (*fullDamage)
            return baseDamage;
    } else {
        *fullDamage = 0;
    }
    int variation = entry->variation
        ? (int)Random_NextLevelSeeded(2 * entry->variation) - entry->variation : 0;
    int attenuation;
    if (!radius)
        attenuation = distance == 0 ? 100 : 0;
    else if (distance < radius)
        attenuation = 100 * (radius * radius - distance * distance) / (radius * radius);
    else
        return 0;
    return ((entry->percent + variation) * scale * attenuation / 100 / 100)
           * baseDamage / 100;
}
