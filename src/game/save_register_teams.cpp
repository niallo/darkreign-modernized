#include "save.h"
#include "unit_id.h"

// Retail function at RVA 0x845f0..0x84969 (889 bytes), provisional_sub_845f0 / @f_845f0@0.
// Save.c team-state block and pointer registrar for all 9 teams.

struct SaveWaypoint {
    unsigned char pad00[0x10];
    SaveWaypoint *next;
    SaveWaypoint *prev;
};

struct SaveTrail {
    SaveWaypoint *head;
    SaveWaypoint *tail;
};

struct SavePathNode {
    SavePathNode *next;
    SavePathNode *prev;
    unsigned char pad08[0x20];
};

struct SaveUnitPart {
    unsigned char pad00[0xb8];
    SaveUnitPart *next;
    unsigned char padBC[0x04];
};

struct SaveUnitListElem {
    UnitId unitId;
    SaveUnitListElem *next;
};

struct SaveUnit {
    unsigned char pad00[0x54];
    SaveTrail *trail;
    unsigned char pad58[0xa0];
    void *buildingPackage;
    unsigned char padFC[0x64];
    SaveUnitListElem *unitList;
    unsigned char pad164[0x44];
    SavePathNode *pathHead;
    unsigned char pad1AC[0x6c];
    SaveUnitPart *parts;
    SaveUnit *next;
    unsigned char pad220[0xc8];
};

struct SaveApgNode {
    SaveApgNode *next;
    SaveApgNode *prev;
    void *buildId;
};

struct SaveApgHeader {
    SaveApgNode *first;
    unsigned char pad04[0x10];
};

struct SaveBuilding {
    unsigned char pad00[0x11c];
    SaveUnitListElem *unitList;
    unsigned char pad120[0x3c];
    SaveBuilding *next;
    unsigned char pad160[0x118];
    SaveApgHeader *apgList;
    unsigned char pad27C[0x0c];
    void *buildQueue;
    unsigned char pad28C[0x04];
};

struct SaveTeamData {
    unsigned char pad00[0xe0];
    SaveUnit *dyingUnits;
    SaveUnit *unitLists[5];
    SaveBuilding *buildings;
    unsigned char padFC[0x04];
    SaveUnitListElem *teamUnits;
#ifdef DR_PORT_LP64
    unsigned char pad104[312 - 296];
    SaveTrail trails[30];
    unsigned char pad210[904 - 792];
#else
    unsigned char pad104[0x1c];
    SaveTrail trails[30];
    unsigned char pad210[0x64];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(SaveTeamData) == 904, "SaveTeamData LP64 stride");
#endif

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_saveFlags;
extern unsigned short **g_teamVisibleTiles[9];
extern SaveTeamData g_teamData[9];

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// Existing Save.c pointer-registration helpers bound in config/bindings.json / config/claims.json.
void __fastcall SaveGet_BuildId(void *buildId);
void __fastcall Save_RegisterApGllHeader(SaveApgHeader *apgHeader);
void __fastcall Save_RegisterApGllNode(SaveApgNode *apgNode);
void __fastcall Save_RegisterUnitId(UnitId *unitId);
void __fastcall Save_RegisterPathNode(SavePathNode *pathNode);
void __fastcall SaveGet_RegisterBuilding(SaveBuilding *building);
void __fastcall SaveGet_RegisterPart(SaveUnitPart *part);
void __fastcall provisional_83550(SaveUnit *unit);
void __fastcall Save_RegisterTrail(SaveTrail *trail);
void __fastcall Save_RegisterTeamDataPointers(SaveTeamData *team);

// Unbound Save.c list/sub-object registration helpers (RVAs 0x83d10, 0x83d50, 0x83d90, 0x83de0, 0x842e0).
void __fastcall Save_RegisterWaypointList(SaveWaypoint *head);
void __fastcall Save_RegisterPathNodeList(SavePathNode *head);
void __fastcall Save_RegisterUnitList(SaveUnitListElem *head);
void __fastcall Save_RegisterBuildingPackage(void *buildingPackage);
void __fastcall Save_RegisterBuildingQueue(void *buildQueue);
}

extern "C" void __fastcall Save_RegisterTeams() {
    SaveTeamData *team = g_teamData;
    unsigned short ***visTiles = g_teamVisibleTiles;
    SaveUnit *unit;
    SaveUnitPart *part;
    SavePathNode *pathNode;
    SaveTrail *trail;
    SaveBuilding *building;
    SaveUnitListElem *elem;
    SaveWaypoint *wp;

    do {
        Save_RegisterBlock(1, visTiles[0][0], 0x00, (g_mapHeight * g_mapWidth + 1) * sizeof(unsigned short));
        Save_RegisterBlock(1, visTiles[9][0], 0x00, (g_mapHeight * g_mapWidth + 1) * sizeof(unsigned short));

        Save_RegisterTeamDataPointers(team);
        Save_RegisterBlock(1, team, 0x28, sizeof(SaveTeamData));

        for (int moveType = 0; moveType < 5; ++moveType) {
            for (unit = team->unitLists[moveType]; unit != 0; unit = unit->next) {
                provisional_83550(unit);

                for (part = unit->parts; part != 0; part = part->next) {
                    SaveGet_RegisterPart(part);
                    Save_RegisterBlock(0, part, 0x14, sizeof(SaveUnitPart));
                }

                for (pathNode = unit->pathHead; pathNode != 0; pathNode = pathNode->next) {
                    Save_RegisterPathNode(pathNode);
                    Save_RegisterBlock(0, pathNode, 0x2b, sizeof(SavePathNode));
                }

                trail = unit->trail;
                Save_RegisterTrail(trail);
                Save_RegisterBlock(0, trail, 0x1f, sizeof(SaveTrail));
                Save_RegisterWaypointList(trail->head);

                Save_RegisterUnitList(unit->unitList);
                Save_RegisterBuildingPackage(unit->buildingPackage);
                Save_RegisterBlock(0, unit, 0x20, sizeof(SaveUnit));
            }
        }

        for (unit = team->dyingUnits; unit != 0; unit = unit->next) {
            provisional_83550(unit);

            for (part = unit->parts; part != 0; part = part->next) {
                SaveGet_RegisterPart(part);
                Save_RegisterBlock(0, part, 0x14, sizeof(SaveUnitPart));
            }

            Save_RegisterPathNodeList(unit->pathHead);

            trail = unit->trail;
            Save_RegisterTrail(trail);
            Save_RegisterBlock(0, trail, 0x1f, sizeof(SaveTrail));
            Save_RegisterWaypointList(trail->head);

            Save_RegisterUnitList(unit->unitList);
            Save_RegisterBuildingPackage(unit->buildingPackage);
            Save_RegisterBlock(0, unit, 0x20, sizeof(SaveUnit));
        }

        for (building = team->buildings; building != 0; building = building->next) {
            SaveGet_RegisterBuilding(building);

            SaveApgHeader *apgHeader = building->apgList;
            if (apgHeader != 0) {
                Save_RegisterApGllHeader(apgHeader);
                Save_RegisterBlock(0, apgHeader, 0x37, sizeof(SaveApgHeader));

                for (SaveApgNode *apgNode = apgHeader->first; apgNode != 0; apgNode = apgNode->next) {
                    Save_RegisterApGllNode(apgNode);
                    Save_RegisterBlock(0, apgNode, 0x38, sizeof(SaveApgNode));

                    void *buildId = apgNode->buildId;
                    SaveGet_BuildId(buildId);
                    Save_RegisterBlock(0, buildId, 0x07, 0x08);
                }
            }

            Save_RegisterBuildingQueue(building->buildQueue);

            for (elem = building->unitList; elem != 0; elem = elem->next) {
                Save_RegisterUnitId(&elem->unitId);
                Save_RegisterPointer(&elem->next, elem->next, 0x23);
                Save_RegisterBlock(0, elem, 0x23, sizeof(SaveUnitListElem));
            }

            Save_RegisterBlock(0, building, 0x08, sizeof(SaveBuilding));
        }

        for (elem = team->teamUnits; elem != 0; elem = elem->next) {
            if (g_saveFlags & 2)
                UnitId_IsValid(&elem->unitId);
            Save_RegisterPointer(&elem->unitId.unit, elem->unitId.unit, 0x20);
            Save_RegisterPointer(&elem->next, elem->next, 0x23);
            Save_RegisterBlock(0, elem, 0x23, sizeof(SaveUnitListElem));
        }

        for (int trailIndex = 0; trailIndex < 30; ++trailIndex) {
            for (wp = team->trails[trailIndex].head; wp != 0; wp = wp->next) {
                Save_RegisterPointer(&wp->next, wp->next, 0x26);
                Save_RegisterPointer(&wp->prev, wp->prev, 0x26);
                Save_RegisterBlock(0, wp, 0x26, sizeof(SaveWaypoint));
            }
        }

        ++team;
        ++visTiles;
    } while (visTiles < &g_teamVisibleTiles[9]);
}
