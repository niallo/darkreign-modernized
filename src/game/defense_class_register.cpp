// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include <string.h>
#include "game_error.h"

struct DefenseClass {
    char name[64];
    void *entries;
    short field44;
    short field46;
    short field48;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
extern DefenseClass *g_damageDefenses[];
extern int g_defensiveClasses;
extern const char retail_source_path_001dbc40[];
extern const char defenseTableError[];

int __fastcall provisional_sub_575c0(char *name, int value44, int value46, int value48) {
    if (strlen(name) > 63)
        name[63] = 0;
    int index = 0;
    if (index < g_defensiveClasses) {
        DefenseClass **entry = g_damageDefenses;
        do {
            if (_stricmp(name, (*entry)->name) == 0)
                return index;
            ++entry;
            ++index;
        } while (index < g_defensiveClasses);
    }

    g_damageDefenses[g_defensiveClasses] = (DefenseClass *)Game_Allocate(sizeof(DefenseClass));
    if (!g_damageDefenses[g_defensiveClasses]) {
        g_errorFile = retail_source_path_001dbc40;
        g_errorLine = 116;
        Game_Error(3, defenseTableError);
    }

    strcpy(g_damageDefenses[g_defensiveClasses]->name, name);
    g_damageDefenses[g_defensiveClasses]->field44 = (short)value44;
    g_damageDefenses[g_defensiveClasses]->field46 = (short)value46;
    g_damageDefenses[g_defensiveClasses]->field48 = (short)value48;
    g_damageDefenses[g_defensiveClasses]->entries = 0;
    return g_defensiveClasses++;
}
}
