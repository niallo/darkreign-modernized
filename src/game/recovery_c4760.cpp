// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xc4760, 0xc479f) (63 bytes).
// Queue provisional symbol: provisional_sub_c4760 (D:\Dev\Projects\DarkReign\Build.c, line 1146).
// Clamps a building's health to [0, b->type->maxHealth], invalidates the cached
// health delta (-1), and stores the new health.

#include "retail_strings.h"

struct BuildTypeInfo {
    unsigned char pad00[0x178];
    int maxHealth;
};

struct BuildInstance {
    BuildTypeInfo *type;
    unsigned char pad04[0x64];
    int health;            // +0x68
    int cachedHealthDelta; // +0x6c
};

extern "C" {
extern const char g_buildSetHealthAssertFile[]; // RVA 0x1fade8: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildSetHealthAssertCond[]; // RVA 0x1fade4: "b"
void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
}

extern "C" void __fastcall Build_SetClampedHealth(BuildInstance *b, int health)
{
    if (!b) {
        DR_ASSERT_AT(1146, g_buildSetHealthAssertFile, g_buildSetHealthAssertCond, "b");
    }
    if (b->type->maxHealth < health) {
        health = b->type->maxHealth;
    }
    if (health < 0) {
        health = 0;
    }
    b->cachedHealthDelta = -1;
    b->health = health;
}
