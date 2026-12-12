// LP64 override for src/ap_rebuild_primary.cpp (provisional_sub_35ed0 / Ap_RebuildPrimary).
// Uses canonical LP64 Building / BuildingType (building_full.h), UnitType (unit_type.h),
// and safe memcpy access to building->unknown278 matching port/overrides/ap_shutdown.cpp.
#include <string.h>
#include "building_full.h"
#include "genllist.h"
#include "unit_type.h"
#include "unitinit.h"

struct BuildId {
    Building *building;
    int id;
};

struct BuildTeamIterator {
    alignas(8) unsigned storage[18];
};

struct Node {
    union {
        Node *next;
        BuildId reference;
    };
};
extern Node *free_nodes;

struct ApEntry {
    BuildId primary;
    GenList *buildings;
    int field0c;
    int unknown10[2];
    GenList *other;
};

extern "C" {
extern ApEntry apEntries[][200];
extern int g_apActive, g_viewTeam;
extern unsigned char g_apEnabledFlag;
char enableCond[] = "tinfo.enableap";
char enableFile[] = "D:\\Dev\\Projects\\DarkReign\\ap.c";
char oldCond[] = "oldprimary";
char oldFile[] = "D:\\Dev\\Projects\\DarkReign\\ap.c";
char newCond[] = "newprimary";
char newFile[] = "D:\\Dev\\Projects\\DarkReign\\ap.c";
void Game_Assert(int, const char *, const char *);
void BuildTeamIterator_Start(BuildTeamIterator *, int, int);
Building *BuildTeamIterator_Next(BuildTeamIterator *);
int Build_IsAvailable(Building *);
int BuildQueue_PopNextForBuilding(Building *);
void Orders_QueueConstructUnit(int, int, Building *);
void Ap_AssignPrimaryBuilding(Building *, int, int);
unsigned char Building_CanProduceUnitType(unsigned short, unsigned short, int);
void provisional_sub_6ac30(GenList *);
Node *GLL_GetCurrentReference(GenList *);
void provisional_sub_6ae90(GenList *);
void provisional_sub_6ad60(GenList *);
void GLL_Destroy(GenList *, int);
int BuildId_GetId(BuildId *);
void provisional_sub_64070(BuildId *, Building *);
void provisional_Buildid_064040(BuildId *);
}

static inline Building *findReplacement(Building *old) {
    BuildTeamIterator iterator;
    BuildTeamIterator_Start(&iterator, old->team, 0);
    Building *b;
    while ((b = BuildTeamIterator_Next(&iterator)) != 0) {
        if (b->id == old->id) continue;
        BuildingType *candidateRoot = b->type;
        while (candidateRoot->upgradesFrom)
            candidateRoot = candidateRoot->upgradesFrom;
        BuildingType *oldRoot = old->type;
        while (oldRoot->upgradesFrom)
            oldRoot = oldRoot->upgradesFrom;
        if (candidateRoot != oldRoot) continue;
        if (Build_IsAvailable(b) || b->state == 6)
            return b;
    }
    return 0;
}

static inline void changePrimary(Building *old, Building *next) {
    if (!old) Game_Assert(454, oldFile, oldCond);
    if (!next) Game_Assert(455, newFile, newCond);
    Ap_AssignPrimaryBuilding(next, 0, 1);
    if (next->team == g_viewTeam && !next->unknown28c &&
        Build_IsAvailable(next)) {
        int index = BuildQueue_PopNextForBuilding(next);
        if (index != -1)
            Orders_QueueConstructUnit(g_viewTeam, index, next);
    }
}

static inline void recycle(GenList *list) {
    Node *node = reinterpret_cast<Node *>(provisional_sub_6a7a0(list));
    node->next = free_nodes;
    free_nodes = node;
}

static inline void removeId(GenList *list, int id) {
    if (!list) return;
    provisional_sub_6ac30(list);
    while (!(list->pos > list->count || !list->count)) {
        if (BuildId_GetId(&GLL_GetCurrentReference(list)->reference) == id) {
            recycle(list);
            return;
        }
        provisional_sub_6ae90(list);
    }
}

extern "C" void provisional_sub_35ed0(Building *b) {
    Building *next = 0;
    if (!g_apEnabledFlag) Game_Assert(322, enableFile, enableCond);
    if (!g_apActive || !b || b->team < 0 || b->team >= 9) return;
    if (b->isPrimary) {
        next = findReplacement(b);
        if (next)
            changePrimary(b, next);
    }
    int count = Units_UnitTypeCount();
    int i = 0;
    if (count > 0) do {
        removeId(apEntries[b->team][i].buildings, b->id);
        if (BuildId_GetId(&apEntries[b->team][i].primary) == b->id) {
            GenList *list = apEntries[b->team][i].buildings;
            UnitType *unit = Units_GetUnitType(i);
            if (next && Building_CanProduceUnitType(next->type->prereqId, unit->prereqId, b->team)) {
                provisional_sub_64070(&apEntries[b->team][i].primary, next);
                goto primaryDone;
            }
            if (!list || !list->count) {
                provisional_Buildid_064040(&apEntries[b->team][i].primary);
                goto primaryDone;
            }
            {
                provisional_sub_6ad60(list);
                Node *node = GLL_GetCurrentReference(list);
                apEntries[b->team][i].primary = node->reference;
            }
primaryDone:
            apEntries[b->team][i].field0c = 0;
        }
        removeId(apEntries[b->team][i].other, b->id);
    } while (count > ++i);

    GenList *owned = 0;
    memcpy(&owned, b->unknown278, sizeof(owned));
    if (owned) {
        provisional_sub_6ac30(owned);
        while (!(owned->pos > owned->count || !owned->count)) {
            recycle(owned);
            provisional_sub_6ae90(owned);
        }
        GLL_Destroy(owned, -1);
        owned = 0;
        memcpy(b->unknown278, &owned, sizeof(owned));
    }
}
