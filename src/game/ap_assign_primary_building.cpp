// LP64 override for src/ap_assign_primary_building.cpp (Ap_AssignPrimaryBuilding).
// Uses canonical LP64 Building / BuildingType (building_full.h) and UnitType (unit_type.h).
#include "building_full.h"
#include "genllist_types.h"
#include "unit_type.h"
#include "retail_strings.h"

struct BuildId {
    Building *building;
    int id;
};
extern "C" Building *__fastcall BuildId_Get(BuildId *);

struct ApPrimaryEntry {
    BuildId primary;
    GenList *buildings;
    int userSetPrimary;
    int allPaused;
    int primaryPaused;
    GenList *pausedBuildings;
};

struct ApNode { ApNode *next; BuildId reference; };

extern "C" {
extern ApPrimaryEntry g_apEntries[][200];
extern unsigned char g_apEnabledFlag;
extern int g_apActive;
extern ApNode *g_apFreeNodes;
extern const char g_apEnableAssertCond[];
extern const char g_apEnableAssertFile[];
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall provisional_sub_64100(BuildId *);
int __fastcall BuildId_GetId(BuildId *);
void __fastcall provisional_sub_64070(BuildId *, Building *);
void __fastcall provisional_sub_6ac30(GenList *);
ApNode *__fastcall GLL_GetCurrentReference(GenList *);
ApNode *__fastcall provisional_sub_6a7a0(GenList *);
void __fastcall provisional_sub_6ae90(GenList *);
int __fastcall Ap_AddBuilding(GenList **, Building *);
int __fastcall Units_UnitTypeCount();
UnitType *__fastcall Units_GetUnitType(int);
unsigned char __fastcall Building_CanProduceUnitType(unsigned short buildingTypeId, unsigned short unitTypeId, int team);
void __fastcall IgiDisp_RefreshPrimaryBuilding(int team, int unitType);
void __fastcall BuildQueue_ReconcileBuilding(Building *building);

static inline void removeBuildingId(GenList *list, int id) {
    if (!list) return;
    provisional_sub_6ac30(list);
    while (!(list->pos > list->count || !list->count)) {
        if (BuildId_GetId((BuildId *)GLL_GetCurrentReference(list)) == id) {
            ApNode *node = provisional_sub_6a7a0(list);
            node->next = g_apFreeNodes;
            g_apFreeNodes = node;
            return;
        }
        provisional_sub_6ae90(list);
    }
}

void __fastcall Ap_AssignPrimaryBuilding(Building *b, int value, int force) {
    int changed = 0;
    if (!g_apEnabledFlag)
        Game_Assert(482, DR_STR(g_apEnableAssertFile, "D:\\Dev\\Projects\\DarkReign\\ap.c"),
                    DR_STR(g_apEnableAssertCond, "tinfo.enableap"));
    if (!g_apActive || !b || !b->type) return;

    int count = Units_UnitTypeCount();
    for (int i = 0; i < count; ++i) {
        UnitType *type = Units_GetUnitType(i);
        BuildId *ref = &g_apEntries[b->team][i].primary;
        Building *old = provisional_sub_64100(ref) ? BuildId_Get(ref) : 0;
        if (old && !g_apEntries[b->team][i].allPaused)
            removeBuildingId(g_apEntries[b->team][i].pausedBuildings, old->id);

        if (Building_CanProduceUnitType(b->type->prereqId, type->prereqId, b->team)) {
            if (!value && !force) {
                int &field = g_apEntries[b->team][i].userSetPrimary;
                if (!field) {
                    b->isPrimary = 0;
                    field = 0;
                    provisional_sub_64070(&g_apEntries[b->team][i].primary, b);
                    changed = 1;
                }
            } else {
                if (old && old != b) old->isPrimary = 0;
                b->isPrimary = value;
                g_apEntries[b->team][i].userSetPrimary = value;
                provisional_sub_64070(&g_apEntries[b->team][i].primary, b);
                changed = 1;
            }
        }
        if (g_apEntries[b->team][i].primaryPaused)
            Ap_AddBuilding(&g_apEntries[b->team][i].pausedBuildings, b);
    }
    if (changed) {
        IgiDisp_RefreshPrimaryBuilding(b->team, b->type->prereqId);
        b->isPrimary = value;
        BuildQueue_ReconcileBuilding(b);
    }
}
}
