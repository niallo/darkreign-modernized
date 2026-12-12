#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x825a0 (span [0x825a0, 0x82980), 992 bytes).
// Former queue symbol: @provisional_825a0@4.
// Original source unit: D:\Dev\Projects\DarkReign\saveget.c
// Dispatched from Save_RegisterRecord (RVA 0x8d250) for type tag 0x1d
// (STANDINGORDERINFO, 56 bytes) and called directly from RVA 0x83550 for
// unit standing-order fields at +0x58 and +0x90.

#include <string.h>
#include "building_id.h"
#include "game_error.h"
#include "retail_strings.h"
#include "unit_id.h"

struct SaveTargetLocation {
    int x;
    int y;
};

struct SaveTargetBuilding {
    BuildId buildId;
    int extra0;
    int extra1;
};

struct SaveTarget {
    int mode;
    union {
        SaveTargetLocation location;
        UnitId unitId;
        SaveTargetBuilding building;
        unsigned char raw[0x10];
    } data;
};

struct StandingOrderTargetPayload {
    SaveTarget target;
    unsigned char extra[0x18];
};

struct StandingOrderBuildPayload30 {
    BuildId buildId;
    unsigned char extra[0x28];
};

struct StandingOrderBuildPayload18 {
    BuildId buildId;
    unsigned char extra[0x10];
};

struct StandingOrderBuildPayload14 {
    BuildId buildId;
    unsigned char extra[0x0c];
};

struct StandingOrderBuildPayload10 {
    BuildId buildId;
    unsigned char extra[0x08];
};

struct StandingOrderBuildPayload0c {
    BuildId buildId;
    int extra;
};

struct StandingOrderTrailPayload {
    unsigned char header[0x0c];
    void *trail;
    void *waypoint;
};

struct StandingOrderUnitPayload {
    UnitId unitId;
    int extra;
};

struct StandingOrderOverlayPayload {
    void *overlayType;
    int extra;
};

struct StandingOrderUnitTypePayload {
    void *unitType;
    int extra0;
    int extra1;
};

struct StandingOrderInfo {
    int state;
    int flags;
    union {
        int scalar;
        StandingOrderTargetPayload targetOrder;
        unsigned char payload10[0x10];
        StandingOrderBuildPayload30 buildOrder30;
        StandingOrderBuildPayload18 buildOrder18;
        StandingOrderBuildPayload14 buildOrder14;
        StandingOrderBuildPayload10 buildOrder10;
        StandingOrderBuildPayload0c buildOrder0c;
        StandingOrderTrailPayload trailOrder;
        StandingOrderUnitPayload unitOrder;
        StandingOrderOverlayPayload overlayOrder;
        StandingOrderUnitTypePayload unitTypeOrder;
        unsigned char payload08[0x08];
        unsigned char raw[0x30];
    } data;
};

extern "C" {
extern unsigned g_saveFlags;
extern const char g_saveGetTargetErrorFile[];        // RVA 0x1eb0e8
extern const char g_saveGetTargetErrorFormat[];      // RVA 0x1eb10c
extern const char g_saveGetStandingOrderErrorFile[]; // RVA 0x1eb140
extern const char g_saveGetStandingOrderErrorFormat[]; // RVA 0x1eb164
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

static inline void registerBuildId(BuildId *ref) {
    if (g_saveFlags & 2) {
        if (ref->building != reinterpret_cast<Building *>(-1)) {
            if (!ref->building || ref->id != ref->building->id) {
                ref->id = -1;
                ref->building = 0;
            }
        }
    }
    Save_RegisterPointer(&ref->building, ref->building, 0x08);
}

static inline void registerUnitId(UnitId *ref) {
    if (g_saveFlags & 2) {
        UnitId_IsValid(ref);
    }
    Save_RegisterPointer(&ref->unit, ref->unit, 0x20);
}

static inline void registerTarget(SaveTarget *target) {
    int usedSize = 0;

    switch (target->mode) {
    case 0:
        break;
    case 1:
        usedSize = sizeof(SaveTargetLocation);
        break;
    case 2:
        registerUnitId(&target->data.unitId);
        usedSize = sizeof(UnitId);
        break;
    case 3:
        registerBuildId(&target->data.building.buildId);
        usedSize = sizeof(SaveTargetBuilding);
        break;
    default:
        g_errorFile = DR_STR(g_saveGetTargetErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 892;
        Game_Error(
            4,
            DR_STR(g_saveGetTargetErrorFormat, "Unknown target mode %d - cannot continue to save."),
            target->mode
        );
        break;
    }

    int remaining = sizeof(SaveTarget) - (reinterpret_cast<dr_iptr>(reinterpret_cast<char *>(&target->data) + usedSize) - reinterpret_cast<dr_iptr>(target));
    if (remaining > 0) {
        memset(target->data.raw + usedSize, 0, remaining);
    }
}

extern "C" void __fastcall SaveGet_StandingOrderInfo(StandingOrderInfo *order) {
    int usedSize = 0;

    switch (order->state) {
    case 0:
        usedSize = sizeof(int);
        break;
    case 1:
        registerTarget(&order->data.targetOrder.target);
        usedSize = sizeof(StandingOrderTargetPayload);
        break;
    case 2:
        usedSize = sizeof(order->data.payload10);
        break;
    case 3:
        usedSize = sizeof(order->data.payload10);
        break;
    case 4:
        registerBuildId(&order->data.buildOrder30.buildId);
        usedSize = sizeof(StandingOrderBuildPayload30);
        break;
    case 5:
        registerBuildId(&order->data.buildOrder18.buildId);
        usedSize = sizeof(StandingOrderBuildPayload18);
        break;
    case 6:
        usedSize = sizeof(int);
        break;
    case 7:
        registerBuildId(&order->data.buildOrder10.buildId);
        usedSize = sizeof(StandingOrderBuildPayload10);
        break;
    case 8:
        registerBuildId(&order->data.buildOrder10.buildId);
        usedSize = sizeof(StandingOrderBuildPayload10);
        break;
    case 9:
        Save_RegisterPointer(&order->data.trailOrder.trail, order->data.trailOrder.trail, 0x1f);
        Save_RegisterPointer(&order->data.trailOrder.waypoint, order->data.trailOrder.waypoint, 0x26);
        usedSize = sizeof(StandingOrderTrailPayload);
        break;
    case 10:
        registerUnitId(&order->data.unitOrder.unitId);
        usedSize = sizeof(StandingOrderUnitPayload);
        break;
    case 11:
        registerBuildId(&order->data.buildOrder0c.buildId);
        usedSize = sizeof(StandingOrderBuildPayload0c);
        break;
    case 12:
        usedSize = sizeof(int);
        break;
    case 13:
    case 14:
        registerBuildId(&order->data.buildOrder14.buildId);
        usedSize = sizeof(StandingOrderBuildPayload14);
        break;
    case 15:
        Save_RegisterPointer(&order->data.overlayOrder.overlayType, order->data.overlayOrder.overlayType, 0x13);
        usedSize = sizeof(StandingOrderOverlayPayload);
        break;
    case 16:
        Save_RegisterPointer(&order->data.unitTypeOrder.unitType, order->data.unitTypeOrder.unitType, 0x24);
        usedSize = sizeof(StandingOrderUnitTypePayload);
        break;
    case 17:
        usedSize = sizeof(int);
        break;
    case 18:
        usedSize = sizeof(order->data.payload08);
        break;
    case 21:
        break;
    default:
        g_errorFile = DR_STR(g_saveGetStandingOrderErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 983;
        Game_Error(
            4,
            DR_STR(g_saveGetStandingOrderErrorFormat, "Unknown standing order state %d - cannot continue to save."),
            order->state
        );
        break;
    }

    int remaining = sizeof(StandingOrderInfo) - (reinterpret_cast<dr_iptr>(reinterpret_cast<char *>(&order->data) + usedSize) - reinterpret_cast<dr_iptr>(order));
    if (remaining > 0) {
        memset(reinterpret_cast<char *>(&order->data) + usedSize, 0, remaining);
    }
}
