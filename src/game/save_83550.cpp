#include "building_id.h"
#include "unit_id.h"

struct SaveUnitLinkPair {
    void *first;
    void *second;
};

struct SaveUnitRecord {
    void *type;
    unsigned char unknown04[0x1c - 0x04];
    BuildId buildId1c;
    unsigned char unknown24[0x54 - 0x24];
    void *trail;
    unsigned char standingOrder58[0x38];
    unsigned char standingOrder90[0x38];
    unsigned char unknownC8[0xf8 - 0xc8];
    void *buildingPackage;
    void *unitTypeFc;
    unsigned char unknown100[0x13c - 0x100];
    void *byteMap13c;
    unsigned char unknown140[0x144 - 0x140];
    void *byteMap144;
    unsigned char unknown148[0x160 - 0x148];
    void *unitListElem160;
    void *unitListElem164;
    BuildId buildId168;
    BuildId buildId170;
    UnitId unitId178;
    UnitId unitId180;
    unsigned char unknown188[0x18c - 0x188];
    unsigned char nextUnitState[0x1a8 - 0x18c];
    void *pathNode1a8;
    void *pathNode1ac;
    unsigned char unknown1b0[0x1e0 - 0x1b0];
    void *pixelArray1e0;
    unsigned char unknown1e4[0x1ec - 0x1e4];
    void *squad;
    unsigned char unknown1f0[0x218 - 0x1f0];
    void *parts;
    void *unit21c;
    void *unit220;
    void *unit224;
    void *unit228;
    void *unit22c;
    void *unit230;
    void *displayElement;
    SaveUnitLinkPair unitPairs238[16];
    unsigned char unknown2b8[0x2d0 - 0x2b8];
    BuildId buildId2d0;
    unsigned char unknown2d8[0x2e8 - 0x2d8];
};

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall SaveGet_StandingOrderInfo(void *standingOrder);
void __fastcall SaveGet_RegisterNextUnitState(void *nextUnitState);
}

static inline void registerBuildId(BuildId *ref) {
    if (g_saveFlags & 2) {
        if (ref->building != reinterpret_cast<Building *>(-1)) {
            if (!ref->building || ref->id != ref->building->id) {
                ref->id = -1;
                ref->building = 0;
            }
        }
    }
    Save_RegisterPointer(&ref->building, ref->building, 0x08);
}

static inline void registerUnitId(UnitId *ref) {
    if (g_saveFlags & 2)
        UnitId_IsValid(ref);
    Save_RegisterPointer(&ref->unit, ref->unit, 0x20);
}

extern "C" void __fastcall provisional_83550(SaveUnitRecord *unit) {
    Save_RegisterPointer(&unit->pathNode1a8, unit->pathNode1a8, 0x2b);
    Save_RegisterPointer(&unit->pathNode1ac, unit->pathNode1ac, 0x2b);

    registerBuildId(&unit->buildId168);
    registerBuildId(&unit->buildId170);
    registerBuildId(&unit->buildId1c);

    registerUnitId(&unit->unitId178);
    registerUnitId(&unit->unitId180);

    Save_RegisterPointer(&unit->unitListElem160, unit->unitListElem160, 0x23);
    Save_RegisterPointer(&unit->unitListElem164, unit->unitListElem164, 0x23);

    SaveGet_StandingOrderInfo(unit->standingOrder58);
    SaveGet_StandingOrderInfo(unit->standingOrder90);
    SaveGet_RegisterNextUnitState(unit->nextUnitState);

    registerBuildId(&unit->buildId2d0);

    for (int i = 0; i < 16; ++i) {
        Save_RegisterPointer(&unit->unitPairs238[i].first, unit->unitPairs238[i].first, 0x20);
        Save_RegisterPointer(&unit->unitPairs238[i].second, unit->unitPairs238[i].second, 0x20);
    }

    Save_RegisterPointer(&unit->trail, unit->trail, 0x1f);
    Save_RegisterPointer(&unit->type, unit->type, 0x24);
    Save_RegisterPointer(&unit->unitTypeFc, unit->unitTypeFc, 0x24);
    Save_RegisterPointer(&unit->buildingPackage, unit->buildingPackage, 0x09);
    Save_RegisterPointer(&unit->unit21c, unit->unit21c, 0x20);
    Save_RegisterPointer(&unit->unit220, unit->unit220, 0x20);
    Save_RegisterPointer(&unit->unit224, unit->unit224, 0x20);
    Save_RegisterPointer(&unit->unit228, unit->unit228, 0x20);
    Save_RegisterPointer(&unit->unit22c, unit->unit22c, 0x20);
    Save_RegisterPointer(&unit->unit230, unit->unit230, 0x20);
    Save_RegisterPointer(&unit->parts, unit->parts, 0x14);
    Save_RegisterPointer(&unit->squad, unit->squad, 0x29);
    Save_RegisterPointer(&unit->pixelArray1e0, unit->pixelArray1e0, 0x2a);
    Save_RegisterPointer(&unit->byteMap13c, unit->byteMap13c, 0x2e);
    Save_RegisterPointer(&unit->byteMap144, unit->byteMap144, 0x2e);
    Save_RegisterPointer(&unit->displayElement, unit->displayElement, 0x0b);
}
