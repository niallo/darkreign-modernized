#include "genllist_types.h"
#include "building_id.h"
#include <stdio.h>
#include <string.h>

// Partial views of the types accessed by provisional_sub_37730 (RVA 0x37730).
struct BuildTeamIterator {
    unsigned storage[16];
};

struct ApBuildingType {
    unsigned char unknown00[0xc8];
    char name[1];
};

struct ApBuilding {
    ApBuildingType *buildingType;
    unsigned char unknown04[0x48];
    int id;
    int player;
    int order;
    unsigned char unknown58[0x108 - 0x58];
    int isPrimary;
    unsigned char unknown10c[0x278 - 0x10c];
    GenList *references;
    int apCapacity;
    int isSource;
    int userSetPrimary;
};

struct ApUnitType {
    int id;
    unsigned char unknown04[0x40];
    char name[1];
};

struct ApRefNode {
    union {
        ApRefNode *next;
        BuildId reference;
    };
};

struct ApEntry {
    BuildId building;
    GenList *upflist;
    int usersetprimary;
    int allpaused;
    int primarypaused;
    GenList *pausedlist;
};

extern "C" {
extern char g_tacticsWorkingDirectory[];
extern int g_viewTeam;
extern ApEntry apEntries[][200];

void __fastcall Path_JoinParts(char *destination, const char *root, const char *first, const char *second, const char *name, const char *extension);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
ApBuilding *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
int __fastcall Build_IsAvailable(ApBuilding *building);
int __fastcall buildingRate(ApBuilding *building);
void __fastcall provisional_sub_6ac30(GenList *list);
ApRefNode *__fastcall GLL_GetCurrentReference(GenList *list);
int __fastcall BuildId_GetId(BuildId *ref);
void __fastcall provisional_sub_6ae90(GenList *list);
int __fastcall Units_UnitTypeCount();
ApUnitType *__fastcall Units_GetUnitType(int index);
}

extern "C" void __fastcall provisional_sub_37730() {
    char path[256];
    BuildTeamIterator iter;
    char buf[256];
    FILE *fp;
    ApBuilding *building;
    int i;

    Path_JoinParts(path, g_tacticsWorkingDirectory, "", "", "ap", ".log");
    fp = fopen(path, "wt");
    if (!fp)
        return;

    fprintf(fp, "AP Building list\n");
    fprintf(fp, "================\n\n");

    BuildTeamIterator_Start(&iter, g_viewTeam, 0);
    while ((building = BuildTeamIterator_Next(&iter)) != NULL) {
        fprintf(fp, "Building [%5d] %s\n", building->id, building->buildingType->name);
        fprintf(
            fp,
            "  status         : %s\n",
            building->isPrimary ? "(primary) " : (building->isSource ? "(source) " : "(slave) "),
            Build_IsAvailable(building) ? "(avail) " : "(busy) ");
        fprintf(
            fp,
            "  usersetprimary : %s\n",
            (building->isPrimary && building->userSetPrimary) ? "yes" : "no");
        fprintf(fp, "  order          : %d\n", building->order);
        fprintf(fp, "  efficiency     : %d %%\n", buildingRate(building));

        if (!building->references) {
            strcpy(buf, "<empty>");
        } else {
            memset(buf, 0, sizeof(buf));
            GenList *list = building->references;
            provisional_sub_6ac30(list);
            while (!GLL_OffRight(list)) {
                ApRefNode *node = GLL_GetCurrentReference(list);
                sprintf(buf + strlen(buf), "%d ", BuildId_GetId(&node->reference));
                provisional_sub_6ae90(list);
            }
        }
        fprintf(fp, "  src list       : %s\n", buf);
        fprintf(fp, "  AP capacity    : %d\n", building->apCapacity);
        fprintf(fp, "----------------------------------------------------\n");
    }

    fprintf(fp, "AP Unittype info\n");
    fprintf(fp, "================\n\n");

    for (i = 0; i < Units_UnitTypeCount(); i++) {
        ApUnitType *unitType = Units_GetUnitType(i);
        fprintf(fp, "Unit type [%s]\n", unitType->name);
        fprintf(fp, "  primary maker  : %d\n", BuildId_GetId(&apEntries[g_viewTeam][unitType->id].building));
        fprintf(fp, "  usersetprimary : %s\n", apEntries[g_viewTeam][unitType->id].usersetprimary ? "yes" : "no");

        memset(buf, 0, sizeof(buf));
        GenList *upflist = apEntries[g_viewTeam][unitType->id].upflist;
        if (upflist) {
            provisional_sub_6ac30(upflist);
            while (!GLL_OffRight(upflist)) {
                ApRefNode *node = GLL_GetCurrentReference(upflist);
                sprintf(buf + strlen(buf), "%d ", BuildId_GetId(&node->reference));
                provisional_sub_6ae90(upflist);
            }
        }
        fprintf(fp, "  upflist        : %s\n", buf);

        fprintf(fp, "  allpaused      : %s\n", apEntries[g_viewTeam][unitType->id].allpaused ? "yes" : "no");
        fprintf(fp, "  primarypaused  : %s\n", apEntries[g_viewTeam][unitType->id].primarypaused ? "yes" : "no");

        memset(buf, 0, sizeof(buf));
        GenList *pausedlist = apEntries[g_viewTeam][unitType->id].pausedlist;
        if (pausedlist) {
            provisional_sub_6ac30(pausedlist);
            while (!GLL_OffRight(pausedlist)) {
                ApRefNode *node = GLL_GetCurrentReference(pausedlist);
                sprintf(buf + strlen(buf), "%d ", BuildId_GetId(&node->reference));
                provisional_sub_6ae90(pausedlist);
            }
        }
        fprintf(fp, "  pausedlist     : %s\n", buf);
        fprintf(fp, "----------------------------------------------------\n");
    }

    fclose(fp);
}
