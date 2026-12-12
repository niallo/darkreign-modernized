// LP64 override for src/recovery_c2330.cpp (Prereq_GetSlotValue / Prereq_SubC2330, RVA 0xc2330).
// Matches canonical LP64 PrereqRecord (128 B, unitCount[9] at +56) in port/overrides/prereq.cpp.

struct BuildingType;
struct PrereqAliasNode;

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    BuildingType *building;
    unsigned char side;
    unsigned char unknown09[3];
    unsigned short *requiredPrereqs;
    unsigned short *directPrereqs;
    unsigned short *producerPrereqs;
    PrereqAliasNode *equivalents;
    unsigned int unitCount[9];
    unsigned char hasPrereqs[9];
    unsigned char canBuild[9];
    unsigned char enabled[9];
    unsigned char available[9];
};

extern "C" {
extern PrereqRecord *g_prereqRecords;

int __fastcall Prereq_GetSlotValue(unsigned short typeId, unsigned char slotIndex) {
    return static_cast<int>(g_prereqRecords[typeId].unitCount[slotIndex]);
}
}
