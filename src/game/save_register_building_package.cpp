// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x83de0, 0x83fc3) (483 bytes)
// Provisional symbol: provisional_sub_83de0
// Semantic symbol: Save_RegisterBuildingPackage (@Save_RegisterBuildingPackage@4)
// Save.c recursive registration for a BUILDINGPACKAGE (tag 0x09) and its linked
// list of UNIT (tag 0x20) records, along with each unit's PART (0x14),
// PATHNODE (0x2b), TRAIL (0x1f) / WAYPOINT (0x26), UNITLISTELEM (0x23), and
// nested BUILDINGPACKAGE (0x09) subtrees.

#include "save.h"
#include "unit_id.h"

struct SaveBuildingPackage;

struct SaveUnitPartRecord {
    void *type;
    unsigned char unknown04[0x08 - 0x04];
    unsigned char primaryStateInfo[0x24];
    unsigned char secondaryStateInfo[0x24];
    void *sprite;
    unsigned char unknown54[0x64 - 0x54];
    void *displayElement;
    unsigned char unknown68[0xa8 - 0x68];
    unsigned char explosionId[0x08];
    unsigned char unknownB0[0xb4 - 0xb0];
    void *ownerUnit;
    SaveUnitPartRecord *next;
    SaveUnitPartRecord *prev;
};

struct SavePathNodeRecord {
    SavePathNodeRecord *next;
    SavePathNodeRecord *prev;
    unsigned char unknown08[0x28 - 0x08];
};

struct SaveWaypointRecord {
    unsigned char unknown00[0x10];
    SaveWaypointRecord *next;
    SaveWaypointRecord *prev;
};

struct SaveTrailRecord {
    SaveWaypointRecord *head;
    SaveWaypointRecord *tail;
};

struct SaveUnitListElemRecord {
    UnitId unitId;
    SaveUnitListElemRecord *next;
};

struct SavePackagedUnitRecord {
    unsigned char unknown00[0x54];
    SaveTrailRecord *trail;
    unsigned char unknown58[0xf8 - 0x58];
    SaveBuildingPackage *buildingPackage;
    unsigned char unknownFc[0x160 - 0xfc];
    SaveUnitListElemRecord *unitListHead;
    unsigned char unknown164[0x1a8 - 0x164];
    SavePathNodeRecord *pathHead;
    unsigned char unknown1ac[0x218 - 0x1ac];
    SaveUnitPartRecord *parts;
    SavePackagedUnitRecord *next;
    unsigned char unknown220[0x2e8 - 0x220];
};

struct SaveBuildingPackage {
    unsigned unknown00;
    SavePackagedUnitRecord *unitHead;
};

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterExplosionId(void *explosionId);
void __fastcall SaveGet_RegisterPartState(void *partStateInfo);
void __fastcall provisional_83550(void *unit);
}

extern "C" void __fastcall Save_RegisterBuildingPackage(SaveBuildingPackage *package) {
    SavePackagedUnitRecord *unit;
    SaveUnitPartRecord *part;
    SavePathNodeRecord *node;
    SaveTrailRecord *trail;
    SaveWaypointRecord *waypoint;
    SaveUnitListElemRecord *elem;

    if (!package) {
        return;
    }

    Save_RegisterPointer(&package->unitHead, package->unitHead, 0x20);
    Save_RegisterBlock(0, package, 0x09, 0x08);

    for (unit = package->unitHead; unit; unit = unit->next) {
        provisional_83550(unit);

        for (part = unit->parts; part; part = part->next) {
            SaveGet_RegisterPartState(part->primaryStateInfo);
            SaveGet_RegisterPartState(part->secondaryStateInfo);
            Save_RegisterPointer(&part->sprite, part->sprite, 0x2d);
            Save_RegisterExplosionId(part->explosionId);
            Save_RegisterPointer(&part->type, part->type, 0x17);
            Save_RegisterPointer(&part->displayElement, part->displayElement, 0x0b);
            Save_RegisterPointer(&part->ownerUnit, part->ownerUnit, 0x20);
            Save_RegisterPointer(&part->next, part->next, 0x14);
            Save_RegisterPointer(&part->prev, part->prev, 0x14);
            Save_RegisterBlock(0, part, 0x14, 0xc0);
        }

        for (node = unit->pathHead; node; node = node->next) {
            Save_RegisterPointer(&node->next, node->next, 0x2b);
            Save_RegisterPointer(&node->prev, node->prev, 0x2b);
            Save_RegisterBlock(0, node, 0x2b, 0x28);
        }

        trail = unit->trail;
        Save_RegisterPointer(&trail->head, trail->head, 0x26);
        Save_RegisterPointer(&trail->tail, trail->tail, 0x26);
        Save_RegisterBlock(0, trail, 0x1f, 0x08);

        for (waypoint = trail->head; waypoint; waypoint = waypoint->next) {
            Save_RegisterPointer(&waypoint->next, waypoint->next, 0x26);
            Save_RegisterPointer(&waypoint->prev, waypoint->prev, 0x26);
            Save_RegisterBlock(0, waypoint, 0x26, 0x18);
        }

        for (elem = unit->unitListHead; elem; elem = elem->next) {
            if (g_saveFlags & 2) {
                UnitId_IsValid(&elem->unitId);
            }
            Save_RegisterPointer(&elem->unitId.unit, elem->unitId.unit, 0x20);
            Save_RegisterPointer(&elem->next, elem->next, 0x23);
            Save_RegisterBlock(0, elem, 0x23, 0x0c);
        }

        Save_RegisterBuildingPackage(unit->buildingPackage);
        Save_RegisterBlock(0, unit, 0x20, 0x2e8);
    }
}
