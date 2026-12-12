// GOG 2.1.0.46 DKREIGN.EXE decoded [0x74250, 0x746ee) (1182 bytes).
// Unitinit.c routine Units_ResolveUnitTypes (queue symbol provisional_sub_74250).
// Post-load pass over g_unitTypes[0..g_unitTypeCount-1]:
//  1. Computes weapon capability flags (self-destruct, healing, indirect fire)
//     from each unit type's PartType list.
//  2. Resolves phase effect definition via Mp_FindDefinition when flagged.
//  3. Links decoy unit types bidirectionally and validates decoy constraints.
//  4. Resolves morph/secondary/tertiary target unit type references when flagged.
//  5. Resolves building source/destination Mp definitions for each entry.

#include <string.h>
#include "retail_strings.h"
#include "unit_type.h"

struct MpDefinition;

namespace {

struct UnitTypeFlagsBits {
    unsigned int hasMorphTarget : 1;        // bit 0  (0x00000001)
    unsigned int unknownBits1to12 : 12;     // bits 1..12
    unsigned int hasSecondaryTarget : 1;    // bit 13 (0x00002000)
    unsigned int unknownBit14 : 1;          // bit 14
    unsigned int hasTertiaryTarget : 1;     // bit 15 (0x00008000)
    unsigned int unknownBits16to24 : 9;     // bits 16..24
    unsigned int hasSelfDestructWeapon : 1; // bit 25 (0x02000000)
    unsigned int hasHealingWeapon : 1;      // bit 26 (0x04000000)
    unsigned int hasIndirectFireWeapon : 1; // bit 27 (0x08000000)
    unsigned int unknownBit28 : 1;          // bit 28
    unsigned int hasPhaseInfo : 1;          // bit 29 (0x20000000)
    unsigned int unknownBits30to31 : 2;     // bits 30..31
};

struct BuildingSrcDstEntry {
    char srcName[64];
    char dstName[64];
    unsigned char reserved80[12];
};

struct UnitTypeResolveView {
    int index;                                // 0
    char name[64];                            // 4
    char symbol[64];                          // 68
    unsigned char unknown84[452 - 132];       // -> 452
    int buildingSrcDstCount;                  // 452
    BuildingSrcDstEntry buildingSrcDst[20];   // 456 (20 * 140 = 2800 -> 3256)
    unsigned char unknown244[3316 - 3256];    // -> 3316
    UnitTypeFlagsBits flags;                  // 3316
    unsigned char unknownce8[3512 - 3320];    // -> 3512
    int decoyMode;                            // 3512
    char decoyTargetName[64];                 // 3516..3579
    unsigned char padDecoy[4];                // 3580..3583
    UnitTypeResolveView *decoyLink;           // 3584
    unsigned char unknownde0[3616 - 3592];    // -> 3616
    char morphTargetName[64];                 // 3616..3679
    UnitTypeResolveView *morphTargetType;     // 3680
    unsigned char unknowne44[3700 - 3688];    // -> 3700
    char secondaryTargetName[64];             // 3700..3763
    unsigned char padSec[4];                  // 3764..3767
    UnitTypeResolveView *secondaryTargetType; // 3768
    char tertiaryTargetName[64];              // 3776..3839 (wait: tfunit has 3772!)
    UnitTypeResolveView *tertiaryTargetType;  // 3840
    unsigned char unknownee0[3888 - 3848];    // -> 3888
    char phaseEffectName[64];                 // 3888..3951
    MpDefinition *phaseEffect;                // 3952
    unsigned char unknownf54[4032 - 3960];    // -> 4032
    UnitPartInfo partinfo;                    // 4032
    unsigned char unknownfa0[4104 - 4064];    // -> 4104
};

} // namespace

extern "C" {

extern int g_unitTypeCount;        // RVA 0x1e6ec0
extern UnitType g_unitTypes[200];  // RVA 0x244f28

extern const char *g_reportFile;   // RVA 0x327608
extern int g_reportLine;           // RVA 0x32772c
extern const char *g_errorFile;    // RVA 0x318ac4
extern int g_errorLine;            // RVA 0x318ac8

int __fastcall PartType_HasSelfDestructWeapon(PartType *partType); // RVA 0x67610
int __fastcall PartType_HasHealingWeapon(PartType *partType);      // RVA 0x67640
int __fastcall PartType_HasIndirectFireWeapon(PartType *partType); // RVA 0x68740
MpDefinition *__fastcall Mp_FindDefinition(const char *name);      // RVA 0xc4700
void __cdecl Game_Report(int level, const char *fmt, ...);         // RVA 0x61c90
void __cdecl Game_Error(int level, const char *fmt, ...);          // RVA 0x809b0

// Externally bound Unitinit.c strings (RVAs 0x1e7ec0..0x1e80d8).
extern const char g_unitResolvePhaseFile[];        // RVA 0x1e7ec0: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolvePhaseFmt[];         // RVA 0x1e7ee8: "'%s' undefined (used in phase info for '%s')"
extern const char g_unitResolveDecoyUndefFile[];   // RVA 0x1e7f18: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolveDecoyUndefFmt[];    // RVA 0x1e7f40: "Unit Type %s has not been defined"
extern const char g_unitResolveDecoyDupFile[];     // RVA 0x1e7f64: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolveDecoyDupFmt[];      // RVA 0x1e7f8c: "Unit Type %s already has a decoy"
extern const char g_unitResolveDecoyNestedFile[];  // RVA 0x1e7fb0: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolveDecoyNestedFmt[];   // RVA 0x1e7fd8: "Unit Type %s is a decoy.  Can't have a decoy of a decoy"
extern const char g_unitResolveMorphFile[];        // RVA 0x1e8010: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolveMorphFmt[];         // RVA 0x1e8038: "The Unit Type '%s' has not been defined"
extern const char g_unitResolveSecondaryFile[];    // RVA 0x1e8060: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolveSecondaryFmt[];     // RVA 0x1e8088: "The Unit Type '%s' has not been defined"
extern const char g_unitResolveTertiaryFile[];     // RVA 0x1e80b0: "D:\\Dev\\Projects\\DarkReign\\Unitinit.c"
extern const char g_unitResolveTertiaryFmt[];      // RVA 0x1e80d8: "The Unit Type '%s' has not been defined"

} // extern "C"

static inline int unitTypeHasSelfDestruct(UnitTypeResolveView *ut) {
    for (int j = 0; j < ut->partinfo.count; j++) {
        if (PartType_HasSelfDestructWeapon(ut->partinfo.types[j]))
            return 1;
    }
    return 0;
}

static inline int unitTypeHasHealing(UnitTypeResolveView *ut) {
    for (int j = 0; j < ut->partinfo.count; j++) {
        if (PartType_HasHealingWeapon(ut->partinfo.types[j]))
            return 1;
    }
    return 0;
}

static inline int unitTypeHasIndirectFire(UnitTypeResolveView *ut) {
    for (int j = 0; j < ut->partinfo.count; j++) {
        if (PartType_HasIndirectFireWeapon(ut->partinfo.types[j]))
            return 1;
    }
    return 0;
}

static inline UnitTypeResolveView *findUnitTypeByName(const char *name) {
    int i = 0;
    if (g_unitTypeCount > 0) {
        do {
            if (_stricmp(name, g_unitTypes[i].name) == 0)
                return reinterpret_cast<UnitTypeResolveView *>(&g_unitTypes[i]);
        } while (++i < g_unitTypeCount);
    }
    return 0;
}

extern "C" {
struct DrLp64SrcDstPair {
    void *srcDef;
    void *dstDef;
    int resource;
};
DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];
}

extern "C" void __fastcall Units_ResolveUnitTypes(void) {
    for (int i = 0; i < g_unitTypeCount; i++) {
        UnitTypeResolveView *ut = reinterpret_cast<UnitTypeResolveView *>(&g_unitTypes[i]);

        ut->flags.hasSelfDestructWeapon = unitTypeHasSelfDestruct(ut);
        ut->flags.hasHealingWeapon = unitTypeHasHealing(ut);
        ut->flags.hasIndirectFireWeapon = unitTypeHasIndirectFire(ut);

        if (ut->flags.hasPhaseInfo) {
            ut->phaseEffect = Mp_FindDefinition(ut->phaseEffectName);
            if (!ut->phaseEffect) {
                g_reportFile = DR_STR(g_unitResolvePhaseFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_reportLine = 1495;
                Game_Report(1, DR_STR(g_unitResolvePhaseFmt, "'%s' undefined (used in phase info for '%s')"),
                            ut->phaseEffectName, ut->name);
            }
        }

        if (ut->decoyMode == 1) {
            UnitTypeResolveView *target = findUnitTypeByName(ut->decoyTargetName);
            if (!target) {
                g_errorFile = DR_STR(g_unitResolveDecoyUndefFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_errorLine = 1505;
                Game_Error(4, DR_STR(g_unitResolveDecoyUndefFmt, "Unit Type %s has not been defined"),
                           ut->decoyTargetName);
            }
            if (target->decoyMode == 2) {
                g_errorFile = DR_STR(g_unitResolveDecoyDupFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_errorLine = 1509;
                Game_Error(4, DR_STR(g_unitResolveDecoyDupFmt, "Unit Type %s already has a decoy"),
                           ut->decoyTargetName);
            }
            if (target->decoyMode == 1) {
                g_errorFile = DR_STR(g_unitResolveDecoyNestedFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_errorLine = 1513;
                Game_Error(4, DR_STR(g_unitResolveDecoyNestedFmt, "Unit Type %s is a decoy.  Can't have a decoy of a decoy"),
                           ut->decoyTargetName);
            }
            ut->decoyLink = target;
            target->decoyMode = 2;
            target->decoyLink = ut;
        }

        if (ut->flags.hasMorphTarget) {
            ut->morphTargetType = findUnitTypeByName(ut->morphTargetName);
            if (!ut->morphTargetType) {
                g_errorFile = DR_STR(g_unitResolveMorphFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_errorLine = 1525;
                Game_Error(4, DR_STR(g_unitResolveMorphFmt, "The Unit Type '%s' has not been defined"),
                           ut->morphTargetName);
            }
        }

        // tfunit_91030 writes veteranName (tertiaryTargetName) at LP64 offset 3772, which
        // overlaps the upper 4 bytes of 8-byte secondaryTargetType (3768..3775). Snapshot
        // the string before writing secondaryTargetType so CanVeteran resolves cleanly.
        char tertiaryNameBuf[64] = {};
        if (ut->flags.hasTertiaryTarget) {
            const char *rawTertiary = reinterpret_cast<const char *>(ut) + 3772;
            memcpy(tertiaryNameBuf, rawTertiary, sizeof(tertiaryNameBuf) - 1);
            tertiaryNameBuf[sizeof(tertiaryNameBuf) - 1] = '\0';
        }

        if (ut->flags.hasSecondaryTarget) {
            ut->secondaryTargetType = findUnitTypeByName(ut->secondaryTargetName);
            if (!ut->secondaryTargetType) {
                g_errorFile = DR_STR(g_unitResolveSecondaryFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_errorLine = 1532;
                Game_Error(4, DR_STR(g_unitResolveSecondaryFmt, "The Unit Type '%s' has not been defined"),
                           ut->secondaryTargetName);
            }
        }

        if (ut->flags.hasTertiaryTarget) {
            ut->tertiaryTargetType = findUnitTypeByName(tertiaryNameBuf);
            if (!ut->tertiaryTargetType) {
                g_errorFile = DR_STR(g_unitResolveTertiaryFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
                g_errorLine = 1539;
                Game_Error(4, DR_STR(g_unitResolveTertiaryFmt, "The Unit Type '%s' has not been defined"),
                           tertiaryNameBuf);
            }
        }

        for (int j = 0; j < ut->buildingSrcDstCount && j < 20; j++) {
            MpDefinition *srcDef = Mp_FindDefinition(ut->buildingSrcDst[j].srcName);
            MpDefinition *dstDef = Mp_FindDefinition(ut->buildingSrcDst[j].dstName);
            if (ut->index >= 0 && ut->index < 256) {
                g_drLp64UnitSrcDst[ut->index][j].srcDef = srcDef;
                g_drLp64UnitSrcDst[ut->index][j].dstDef = dstDef;
                g_drLp64UnitSrcDst[ut->index][j].resource =
                    *reinterpret_cast<const int *>(ut->buildingSrcDst[j].reserved80 + 8);
            }
        }
    }
}
