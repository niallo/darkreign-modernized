#include "dr_types.h"
#include "building_id.h"
#include "genllist_types.h"

// The pool uses the first word as a link while a building reference is free.
struct Node {
    union {
        Node *next;
        BuildId reference;
    };
};

Node *free_nodes = 0;

extern "C" {
GenList *__fastcall GLL_Create();
void __fastcall provisional_sub_6ac30(GenList *);
Node *__fastcall GLL_GetCurrentReference(GenList *);
int __fastcall BuildId_GetId(BuildId *);
void __fastcall provisional_sub_6ae90(GenList *);
void __fastcall provisional_sub_64070(BuildId *, Building *);
void __fastcall provisional_sub_6ad60(GenList *);
int __fastcall GLL_Insert(GenList *, dr_iptr);
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_Assert(int, const char *, const char *);

char apBuildingCond[] = "b";
char apListCond[] = "*listptr";
char apBuildingFile[] = "D:\\Dev\\Projects\\DarkReign\\ap.c";
char apListFile[] = "D:\\Dev\\Projects\\DarkReign\\ap.c";
}

static inline Node *allocateApNode() {
    if (!free_nodes)
        return static_cast<Node *>(Game_Allocate(sizeof(Node)));
    Node *node = free_nodes;
    free_nodes = free_nodes->next;
    return node;
}

extern "C" int __fastcall Ap_AddBuilding(GenList **listptr, Building *building) {
    if (!building)
        Game_Assert(1172, apBuildingFile, apBuildingCond);
    if (!*listptr) {
        *listptr = GLL_Create();
        if (!*listptr)
            Game_Assert(1178, apListFile, apListCond);
    }
    provisional_sub_6ac30(*listptr);
    while (!((*listptr)->pos > (*listptr)->count || (*listptr)->count == 0)) {
        Node *current = GLL_GetCurrentReference(*listptr);
        if (BuildId_GetId(&current->reference) == building->id)
            return 0;
        provisional_sub_6ae90(*listptr);
    }

    Node *node = allocateApNode();
    provisional_sub_64070(&node->reference, building);
    provisional_sub_6ad60(*listptr);
    GLL_Insert(*listptr, reinterpret_cast<dr_iptr>(node));
    return 1;
}


// Partial views of the fields accessed by the AP building-list routines.
struct ApBuilding {
    unsigned char unknown00[0x40];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_64_0[64];
#endif
    int *type;
    unsigned char unknown44[8];

    int id;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int player;
    unsigned char unknown54[0x278 - 0x54];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_632_2[108];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_632_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_632_4[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_632_5[8];
#endif
    GenList *references;
    int state27c;
    int state280;
};

struct ApEntry {
    BuildId building;
    GenList *upflist;
#ifdef DR_PORT_LP64
    unsigned char unknown0c[24];
#else
    unsigned char unknown0c[16];
#endif
};

extern "C" {
extern ApEntry apEntries[][200];
extern unsigned char g_apEnabledFlag;
extern int g_apActive;
Node *__fastcall provisional_sub_6a7a0(GenList *);
extern char apEnabledCondition[], apOnlineCondition[], apUpfListCondition[];
extern char retail_source_path_001d2840[], retail_source_path_001d286c[];
extern char retail_source_path_001d2894[];

}

static inline void removeReference(ApBuilding *building, ApBuilding *other) {
    int id = building->id;
    GenList *list = other->references;
    if (!list)
        return;
    provisional_sub_6ac30(list);
    while (!(list->pos > list->count || list->count == 0)) {
        Node *node = GLL_GetCurrentReference(list);
        if (BuildId_GetId(&node->reference) == id) {
            node = provisional_sub_6a7a0(list);
            node->next = free_nodes;
            free_nodes = node;
            break;
        }
        provisional_sub_6ae90(list);
    }
}

extern "C" void __fastcall Ap_RemoveBuildingReferences(ApBuilding *building, int *type) {
    if (!g_apEnabledFlag)
        Game_Assert(658, retail_source_path_001d2840, apEnabledCondition);
    if (!g_apActive)
        Game_Assert(659, retail_source_path_001d286c, apOnlineCondition);
    GenList *list = apEntries[building->player][*type].upflist;
    if (!list)
        Game_Assert(668, retail_source_path_001d2894, apUpfListCondition);

    provisional_sub_6ac30(list);
    while (!(list->pos > list->count || list->count == 0)) {
        Node *node = GLL_GetCurrentReference(list);
        if (BuildId_GetId(&node->reference) != building->id) {
            ApBuilding *other = reinterpret_cast<ApBuilding *>(BuildId_Get(&node->reference));
            removeReference(building, other);
        }
        provisional_sub_6ae90(list);
    }
    building->state27c = 0;
    building->state280 = 0;
}
extern "C" {
extern char apRateEnabled[], apRateOnline[], apRateList[];
extern char retail_source_path_001d28c4[], retail_source_path_001d28f0[];
extern char retail_source_path_001d2918[];
int __fastcall buildingRate(ApBuilding *);
int __fastcall Build_IsAvailable(ApBuilding *);
}

extern "C" int __fastcall Ap_BuildingRate(ApBuilding *building) {
    ApBuilding *other;
    GenList *list;
    int total = 0;
    if (!g_apEnabledFlag)
        Game_Assert(1046, retail_source_path_001d28c4, apRateEnabled);
    if (!g_apActive)
        Game_Assert(1047, retail_source_path_001d28f0, apRateOnline);
    list = apEntries[building->player][*building->type].upflist;
    if (!list)
        Game_Assert(1054, retail_source_path_001d2918, apRateList);

    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        Node *node = GLL_GetCurrentReference(list);
        other = reinterpret_cast<ApBuilding *>(BuildId_Get(&node->reference));
        if (other->id == building->id) {
            total += buildingRate(other);
        } else if (Build_IsAvailable(other) && !other->state280) {
            int rate = buildingRate(other);
            int count = !other->references ? 0 : other->references->count;
            if (count > 1)
                rate /= count;
            total += rate;
        }
        provisional_sub_6ae90(list);
    }
    building->state27c = total;
    return total;
}

// Independently recovered GOG 2.1.0.46 RVA [0x36670,0x36745).
// Descriptive name only: the original external identity is unknown.
// Keep the already recovered AP functions above as full-TU controls.
extern "C" {
extern char apAddEnabled[], apAddOnline[], apAddList[];
extern char retail_source_path_001d27bc[], retail_source_path_001d27e8[];
extern char retail_source_path_001d2810[];
}

extern "C" void __fastcall Ap_AddBuildingReferences(ApBuilding *building, int *type) {
    if (!g_apEnabledFlag)
        Game_Assert(604, retail_source_path_001d27bc, apAddEnabled);
    if (!g_apActive)
        Game_Assert(605, retail_source_path_001d27e8, apAddOnline);
    GenList *list = apEntries[building->player][*type].upflist;
    if (!list)
        Game_Assert(614, retail_source_path_001d2810, apAddList);
    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        Node *node = GLL_GetCurrentReference(list);
        if (BuildId_GetId(&node->reference) != building->id) {
            ApBuilding *other = reinterpret_cast<ApBuilding *>(BuildId_Get(&node->reference));
            Ap_AddBuilding(&other->references, reinterpret_cast<Building *>(building));
        }
        provisional_sub_6ae90(list);
    }
    building->state280 = 1;
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x37600; original identity unknown.
// Caller ECX is player index and EDX is entry index; no stack arguments.
extern "C" int __fastcall provisional_sub_64100(BuildId *);
extern "C" Building *__fastcall BuildId_Get(BuildId *);
extern "C" Building *__fastcall provisional_sub_37600(int player, int entry) {
    BuildId *reference = &apEntries[player][entry].building;
    if (provisional_sub_64100(reference))
        return BuildId_Get(reference);
    return 0;
}
