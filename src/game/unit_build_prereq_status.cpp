// Target: GOG 2.1.0.46 DKREIGN.EXE [0xac6d0, 0xac7ad) (221 bytes).
// Queue symbol: @Unit_GetBuildPrereqStatus@8.

// Provisional factory-unit view covering observed build-queue fields at +0x11c/+0x120.
struct UnitBuildQueueView {
    unsigned char unknown00[0x11c];
    int buildQueueCount;                  // +0x11c
    unsigned short buildQueuePrereqIds[4]; // +0x120
};

extern "C" {
unsigned char __fastcall Prereq_IsUnitType(unsigned short prereqId);
unsigned short *__fastcall Prereq_GetForType(unsigned short prereqId);
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team);
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team);

extern int g_viewTeam; // RVA 0x34d664
}

extern "C" int __fastcall Unit_GetBuildPrereqStatus(unsigned short prereqId,
                                                    UnitBuildQueueView *unit) {
    int index;
    int inQueue = 0;

    for (index = 0; unit && index < unit->buildQueueCount && !inQueue; index++) {
        inQueue = (unit->buildQueuePrereqIds[index] == prereqId);
    }

    if (Prereq_IsUnitType(prereqId) && !inQueue) {
        unsigned short *prereqList = Prereq_GetForType(prereqId);
        while (*prereqList) {
            for (index = 0; unit && index < unit->buildQueueCount && !inQueue; index++) {
                inQueue = (unit->buildQueuePrereqIds[index] == *prereqList);
            }
            prereqList++;
        }
    }

    if (inQueue) {
        return 0;
    }

    if (Prereq_IsAvailable(prereqId, g_viewTeam)) {
        return 2;
    }

    return Prereq_CanBuild(prereqId, g_viewTeam) ? 3 : 1;
}
