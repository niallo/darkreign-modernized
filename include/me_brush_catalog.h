#ifndef DR_ME_BRUSH_CATALOG_H
#define DR_ME_BRUSH_CATALOG_H

#include "dr_types.h"
// Shared layout and method declarations for MeBrushCatalog.
// Evidence:
// - 0xe9570 ?CollectClassifiedWaypoints@MeBrushCatalog@@QAEXXZ (925 B, byte-exact in src/me_brush_catalog_collect_waypoints.cpp)
// - 0xe7e30 ?CollectAllBrushes@MeBrushCatalog@@QAEXXZ (38 B [0xe7e30, 0xe7e56): calls 0xe79c0, 0xe7840, 0xe7570, 0xe7b40, 0xe7cc0)
// - 0xe9910 ?ReloadTerrainBrushes@MeBrushCatalog@@QAEXXZ (17 B [0xe9910, 0xe9921): calls 0xe9570, 0xe79c0)
// - 0xe79c0 ?CollectClassifiedUnits@MeBrushCatalog@@QAEXXZ (384 B [0xe79c0, 0xe7b40))
// - 0xe7840 ?CollectClassifiedBuildings@MeBrushCatalog@@QAEXXZ (384 B [0xe7840, 0xe79c0))
// - 0xe7cc0 ?CollectClassifiedStartPoints@MeBrushCatalog@@QAEXXZ (368 B [0xe7cc0, 0xe7e30))

#ifdef __cplusplus

struct MeBrushCatalogWaypointNode {
    unsigned int unknown00;             // +0x00
    int tileX;                          // +0x04
    int tileY;                          // +0x08
    unsigned int unknown0c;             // +0x0c
    MeBrushCatalogWaypointNode *next;   // +0x10
};

struct MeBrushCatalogWaypointPath {
    MeBrushCatalogWaypointNode *head;   // +0x00
};

struct MeBrushWaypoint;

struct MeBrushCatalog {
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual int Classify(MeBrushWaypoint *probe) = 0; // +0x7c (slot 31)

    unsigned char unknown04[0x4c];          // +0x04..+0x4f
    MeBrushCatalogWaypointPath primaryPath; // +0x50

    void CollectAllBrushes();            // RVA 0xe7e30
    void CollectClassifiedBuildings();   // RVA 0xe7840
    void CollectClassifiedUnits();       // RVA 0xe79c0
    void CollectClassifiedStartPoints(); // RVA 0xe7cc0
    void CollectClassifiedWaypoints();   // RVA 0xe9570
    void ReloadTerrainBrushes();         // RVA 0xe9910
};

DR_I386_SIZE_CHECK(DrMeBrushCatalogPrimaryPathOffsetCheck, sizeof(MeBrushCatalog) == 0x54);

#endif // __cplusplus

#endif // DR_ME_BRUSH_CATALOG_H
