/*
 * Recovery of 0x36630 (64 B, [0x36630, 0x36670))
 * Legacy queue symbol: @f_36630@4
 */

struct BuildQueueBuilding {
    unsigned char pad0[0x50];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[72];
#endif
    int ownerTeam;
    unsigned char pad1[0x238 + sizeof(void *) - sizeof(int)];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_652_1[108];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_652_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_652_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_652_4[8];
#endif
    unsigned char isBusy;
};

extern "C" {
    extern int g_viewTeam;
    int __fastcall Build_IsAvailable(BuildQueueBuilding *building);
    int __fastcall BuildQueue_PopNextForBuilding(BuildQueueBuilding *building);
    void __fastcall Orders_QueueConstructUnit(int team, int unitType, BuildQueueBuilding *building);
}

extern "C" void __fastcall BuildQueue_StartNextConstructOrder(BuildQueueBuilding *building) {
    if (building->ownerTeam != g_viewTeam) {
        return;
    }
    if (building->isBusy != 0) {
        return;
    }
    if (!Build_IsAvailable(building)) {
        return;
    }
    int unitType = BuildQueue_PopNextForBuilding(building);
    if (unitType != -1) {
        Orders_QueueConstructUnit(g_viewTeam, unitType, building);
    }
}
