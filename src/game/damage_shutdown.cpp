// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x57870, 0x578be) (78 bytes).
// Source unit: Damage.c.
// Semantic symbol: @Damage_Shutdown@0 (replaces legacy @provisional_sub_57870@0).
// Direct caller: RVA 0xe683 (subsystem shutdown sequence).
//
// Frees each defensive class entry table (if allocated) and defense record via
// Game_FreeSlot, then clears g_offensiveClasses and g_defensiveClasses.

struct DamageTableEntry {
    unsigned short percent;
    unsigned char variation;
    unsigned char chance;
};

struct DamageDefenseDetails {
    char name[64];
    DamageTableEntry *entries;
    unsigned short defaultPercent;
    unsigned short defaultVariation;
    unsigned short defaultChance;
};

extern "C" {
extern int g_offensiveClasses;
extern int g_defensiveClasses;
DamageDefenseDetails *g_damageDefenses[40] = {};

void __fastcall Game_FreeSlot(void *slot);
}

extern "C" void __fastcall Damage_Shutdown() {
    for (int i = 0; i < g_defensiveClasses; ++i) {
        if (g_damageDefenses[i]->entries) {
            Game_FreeSlot(&g_damageDefenses[i]->entries);
            g_damageDefenses[i]->entries = 0;
        }
        Game_FreeSlot(&g_damageDefenses[i]);
    }
    g_offensiveClasses = 0;
    g_defensiveClasses = 0;
}
