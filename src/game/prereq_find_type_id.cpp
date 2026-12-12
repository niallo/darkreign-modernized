// LP64 override for src/prereq_find_type_id.cpp (Prereq_FindTypeId).
// Uses canonical BuildingType (building_full.h) and 128B LP64 PrereqRecord matching prereq_init.cpp.

#include <string.h>
#include "building_full.h"
#include "unit_type.h"

struct PrereqRecord {
    unsigned char kind;
    unsigned char unknown01[3];
    union {
        UnitType *unitType;
        BuildingType *buildingType;
    };
    unsigned char unknown08[128 - 16];
};
static_assert(sizeof(PrereqRecord) == 128, "PrereqRecord size");

extern "C" {
extern int g_prereqRecordCount;         // RVA 0x317a74
extern PrereqRecord *g_prereqRecords;   // RVA 0x317a78
}

extern "C" unsigned short __fastcall Prereq_FindTypeId(const char *name) {
    int i;
    int cmpResult = 1;

    for (i = 1; i < g_prereqRecordCount; i++) {
        switch (g_prereqRecords[i].kind) {
        case 0:
            cmpResult = strncmp(name, g_prereqRecords[i].unitType->name, 64);
            break;
        case 1:
            cmpResult = strncmp(name, g_prereqRecords[i].buildingType->name, 64);
            break;
        default:
            cmpResult = 1;
            break;
        }
        if (cmpResult == 0)
            return (unsigned short)i;
    }
    return 0;
}
