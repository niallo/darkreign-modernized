// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xc3c20, 0xc3c64) (68 bytes).
// Queue symbol: provisional_sub_c3c20 (Build.c).
// Classifies a building's current health into 0 (high), 1 (medium), or 2 (low).

struct BuildingType {
    unsigned char pad00[0x178];
    int maxHealth;
};

struct Building {
    BuildingType *type;
    unsigned char pad04[0x64];
    int health;
};

extern "C" {
extern int g_healthLevelLow;    // RVA 0x34f298
extern int g_healthLevelMedium; // RVA 0x34f29c
}

extern "C" int __fastcall Build_GetHealthLevel(const Building *building)
{
    int health = building->health;
    int maxHealth = building->type->maxHealth;

    if (maxHealth <= 0) {
        return 0;
    }
    if ((maxHealth * g_healthLevelMedium) / 100 < health) {
        return 0;
    }
    return ((maxHealth * g_healthLevelLow) / 100 >= health) ? 2 : 1;
}
