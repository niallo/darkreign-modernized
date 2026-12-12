// LP64 override for src/build_init_definitions.cpp (RVA 0x32110).
// Uses canonical BuildingType from building_full.h.

#include "building_full.h"

struct IgiStdBtnStyle {
    unsigned char width;      // +0x00
    unsigned char height;     // +0x01
    unsigned short srcX;      // +0x02
    unsigned char textLeft;   // +0x04
    unsigned char textTop;    // +0x05
    unsigned char textRight;  // +0x06
    unsigned char reserved07; // +0x07
};

extern "C" {
extern int g_gridBuildingTypeCount;               // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;         // RVA 0x31793c
IgiStdBtnStyle selectorTable[3] = {};           // RVA 0x346a20
extern unsigned char g_igiModePanelDirty;         // RVA 0x346f90
extern unsigned char g_igiBackdropDirty;          // RVA 0x346f91
extern int g_igiPowerGaugeScaleStep;              // RVA 0x346f94
extern int g_igiWaterTooltipAmount;               // RVA 0x346f98
extern int g_igiPowerGaugePeakLevel;              // RVA 0x346f9c
extern int g_igiPowerGaugePeakLimit;              // RVA 0x346fa0
extern unsigned char g_igiScrolledThisTick;       // RVA 0x346fa4
extern int g_igiProgressBarFrame;                 // RVA 0x346fa8
}

static inline int MaxInt(int a, int b) {
    return a > b ? a : b;
}

extern "C" void __fastcall Igi_InitDisplayState() {
    g_igiModePanelDirty = 1;
    g_igiBackdropDirty = 1;
    g_igiScrolledThisTick = 0;
    g_igiProgressBarFrame = 0;

    selectorTable[0].width = 71;
    selectorTable[0].height = 22;
    selectorTable[0].srcX = 0;
    selectorTable[0].textLeft = 7;
    selectorTable[0].textTop = 5;
    selectorTable[0].textRight = 63;

    selectorTable[1].width = 103;
    selectorTable[1].height = 22;
    selectorTable[1].srcX = 284;
    selectorTable[1].textLeft = 9;
    selectorTable[1].textTop = 5;
    selectorTable[1].textRight = 96;

    selectorTable[2].width = 153;
    selectorTable[2].height = 22;
    selectorTable[2].srcX = 696;
    selectorTable[2].textLeft = 11;
    selectorTable[2].textTop = 5;
    selectorTable[2].textRight = 145;

    g_igiPowerGaugeScaleStep = 0;
    g_igiWaterTooltipAmount = 0;
    g_igiPowerGaugePeakLevel = 0;
    g_igiPowerGaugePeakLimit = 0;

    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        g_igiPowerGaugeScaleStep = MaxInt(g_gridBuildingTypes[i].resources[1].initialAmount, g_igiPowerGaugeScaleStep);
        g_igiWaterTooltipAmount = MaxInt(g_gridBuildingTypes[i].resources[0].unknown08[2], g_igiWaterTooltipAmount);
    }
    if (g_igiPowerGaugeScaleStep <= 0) {
        g_igiPowerGaugeScaleStep = 10;
    }
}
