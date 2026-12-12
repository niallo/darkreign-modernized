// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0xc3410..0xc35df (463 bytes).
// Provisional symbol: provisional_sub_c3410.
// Source unit: D:\Dev\Projects\DarkReign\Build.c (assert at line 233).
// Initializes a BuildingType record (stride 0x2cc) to its default values.

#include "retail_strings.h"
#include <string.h>

struct BuildEffects;
struct Effects;
struct UnitType;
struct HealthExplosion;

struct BuildingResourceEntry {
    int amount;
    int minimum;
    int maximum;
    int saleAmount;
    int saleMinimum;
    int reservedSlotValue;
    int supplyResource;
    int supplyAmount;
};

struct BuildingModifierGroup {
    unsigned char rates[4];
    int offsetValue;
    int scalePercent;
};

struct BuildingSubState {
    int slot0;
    int slot1;
    int slot2;
    int slot3;
};

struct BuildingType {
    unsigned int headerTag;                 // 0
    BuildEffects *buildEffects;             // 8
    Effects *effects;                       // 16
    char mainImage[13];                     // 24
    char damagedImage[13];                  // 37
    char imageSlot2[13];                    // 50
    char imageSlot3[13];                    // 63
    void *sprites[4];                       // 80..111
    int primaryIndices[5];                  // 112..131
    void *reservedSlot64;                   // 136
    int secondaryIndices[8];                // 144..175
    char name[64];                          // 176..239
    char description[64];                   // 240..303
    unsigned char activeUnits[64];          // 304..367
    void *associatedUnit;                   // 368
    int vulnerability;                      // 376
    int buildMetricA;                       // 380
    int buildMetricB;                       // 384
    int healthMetricA;                      // 388
    int healthMetricB;                      // 392
    int powerMetric;                        // 396
    int defaultMode;                        // 400
    int defaultRange;                       // 404
    int packTime;                           // 408
    int unpackTime;                         // 412
    UnitType *transportType;                // 416
    int footprintWidth;                     // 424
    int footprintHeight;                    // 428
    int reservedMetrics[5];                 // 432..451
    BuildingResourceEntry resources[5];     // 452..611
    int reservedAfterResources;             // 612
    unsigned int lowFlags228 : 24;          // 616
    unsigned int highNibbleA : 4;
    unsigned int highNibbleB : 4;
    unsigned int lowNibbleA : 4;            // 620
    unsigned int lowNibbleB : 4;
    unsigned int upperFlags22c : 24;
    int typeIndex;                          // 624
    unsigned char extraFlags[0x28];         // 628..667
    BuildingModifierGroup primaryMods;      // 668..679
    BuildingModifierGroup secondaryMods;    // 680..691
    int reservedAfterMods;                  // 692
    int extraCounter;                       // 696
    unsigned int lowFlags27c : 15;          // 700
    unsigned int clearedByteField : 8;
    unsigned int upperFlags27c : 9;
    int reservedPreLinks[5];                // 704..723
    BuildingType *decoy;                    // 728
    BuildingType *original;                 // 736
    BuildingType *upgradesFrom;             // 744
    BuildingType *upgrade;                  // 752
    HealthExplosion *healthExplosions;      // 760
    BuildingSubState subState;              // 768..783
    void *reservedAfterSubState;            // 784
    void *tailZeroA;                        // 792
    void *tailZeroB;                        // 800
    int tailSentinelA;                      // 808
    int tailSentinelB;                      // 812
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Sound_ResetState(BuildingSubState *state);

extern char retail_source_path_001fa9c4[];  // RVA 0x1fa9c4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern char g_buildInitAssertCond[];        // RVA 0x1fa9c0: "bt"
extern char g_buildDefaultMainImage[5];     // RVA 0x1fa9e8: "NONE"
extern char g_buildDefaultDamagedImage[5];  // RVA 0x1fa9f0: "NONE"
extern char g_buildDefaultImageSlot2[1];    // RVA 0x1fa9f8: ""
extern char g_buildDefaultImageSlot3[1];    // RVA 0x1fa9fc: ""
}

extern "C" void __fastcall Build_InitBuildingType(BuildingType *bt) {
    int i;

    if (!bt) {
        DR_ASSERT_AT(233, retail_source_path_001fa9c4, g_buildInitAssertCond, "bt");
    }

    bt->effects = 0;
    bt->buildEffects = 0;
    memcpy(bt->mainImage, DR_STR(g_buildDefaultMainImage, "NONE"), 5);
    memcpy(bt->damagedImage, DR_STR(g_buildDefaultDamagedImage, "NONE"), 5);
    memcpy(bt->imageSlot2, DR_STR(g_buildDefaultImageSlot2, ""), 1);
    memcpy(bt->imageSlot3, DR_STR(g_buildDefaultImageSlot3, ""), 1);

    bt->name[0] = '\0';
    bt->description[0] = '\0';
    bt->buildMetricA = 0;
    bt->buildMetricB = 0;

    bt->lowNibbleA = 0xf;
    bt->lowNibbleB = 0xf;
    bt->clearedByteField = 0;
    bt->highNibbleA = 0xf;

    bt->powerMetric = 0;
    bt->defaultMode = 3;
    bt->highNibbleB = 0xf;
    bt->upgradesFrom = 0;
    bt->upgrade = 0;
    bt->footprintHeight = 6;
    bt->footprintWidth = 6;
    bt->decoy = 0;
    bt->original = 0;
    bt->defaultRange = 200;

    Sound_ResetState(&bt->subState);

    bt->tailZeroA = 0;
    bt->tailZeroB = 0;

    bt->primaryMods.rates[0] = 100;
    bt->primaryMods.rates[1] = 100;
    bt->primaryMods.rates[2] = 100;
    bt->primaryMods.rates[3] = 100;
    bt->primaryMods.offsetValue = 0;
    bt->primaryMods.scalePercent = 100;

    bt->secondaryMods.rates[0] = 100;
    bt->secondaryMods.rates[1] = 100;
    bt->secondaryMods.rates[2] = 100;
    bt->secondaryMods.rates[3] = 100;
    bt->secondaryMods.offsetValue = 0;
    bt->secondaryMods.scalePercent = 100;

    bt->extraCounter = 0;

    for (i = 0; i < 5; ++i) {
        bt->resources[i].minimum = 0;
        bt->resources[i].amount = 0;
        bt->resources[i].maximum = 0;
        bt->resources[i].saleAmount = 0;
        bt->resources[i].saleMinimum = 0;
        bt->resources[i].reservedSlotValue = 0;
        bt->resources[i].supplyResource = -1;
        bt->resources[i].supplyAmount = 0;
    }

    bt->tailSentinelA = -1;
    bt->tailSentinelB = -1;

    for (i = 0; i < 5; ++i) {
        bt->primaryIndices[i] = -1;
    }

    bt->transportType = 0;

    for (i = 0; i < 8; ++i) {
        bt->secondaryIndices[i] = -1;
    }
}
