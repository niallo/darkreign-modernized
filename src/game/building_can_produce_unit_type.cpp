// LP64 override for src/building_can_produce_unit_type.cpp (Building_CanProduceUnitType).
// Uses canonical LP64 PrereqRecord layout matching prereq_init.cpp.

struct PrereqAliasNode {
    unsigned short id;
    unsigned short pad;
    PrereqAliasNode *next;
};

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    void *typePtr;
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
extern int g_prereqRecordCount;
extern PrereqRecord *g_prereqRecords;

unsigned char __fastcall Building_CanProduceUnitType(
    unsigned short buildingTypeId, unsigned short unitTypeId, int team) {
    (void)team;
    if (!g_prereqRecords || unitTypeId < 1 || (int)unitTypeId >= g_prereqRecordCount)
        return 0;
    unsigned short *req = g_prereqRecords[unitTypeId].producerPrereqs;
    if (!req)
        return 0;
    while (*req != 0) {
        unsigned short r = *req;
        unsigned char match = 0;
        if (buildingTypeId == r) {
            match = 1;
        } else {
            PrereqAliasNode *node = g_prereqRecords[r].equivalents;
            while (node) {
                if (node->id == buildingTypeId) {
                    match = 1;
                    break;
                }
                node = node->next;
            }
        }
        if (match)
            return 1;
        ++req;
    }
    return 0;
}
}
