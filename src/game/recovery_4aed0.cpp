struct ResourceListBucket {
#ifdef DR_PORT_LP64
    unsigned char raw[40];
#else
    unsigned char raw[20];
#endif
};

struct ResourceTeamSlot {
    int assigned;
    int reserved1;
    int reserved2;
};

struct ResourceEntry {
    int field00;
    int field04;
    int resourceId;
    int field0c;
    ResourceTeamSlot teamSlots[1];
};

extern "C" {
extern ResourceListBucket g_resourceLists[];
ResourceEntry *__fastcall List_At(ResourceListBucket *list, int index);
int __fastcall Resource_FindById(int resourceId);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x4aed0, 0x4af30), size 96 B.
// Queue symbol: provisional_sub_4aed0.
extern "C" int __fastcall AIBuild_CountAssignedResources(int teamIndex, int listIndex) {
    int count = 0;
    ResourceListBucket *list = &g_resourceLists[listIndex];
    int index = 0;
    ResourceEntry *entry;

    do {
        entry = List_At(list, index);
        if (entry != 0) {
            if (!Resource_FindById(entry->resourceId)) {
                entry = 0;
            }
        }
        if (entry != 0) {
            if (entry->teamSlots[teamIndex].assigned != 0) {
                count++;
            }
        }
        index++;
    } while (entry != 0);

    return count;
}
