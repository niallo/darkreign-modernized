#include "building_full.h"
#include "game_error.h"
#include "retail_strings.h"
#include "unit_type.h"

// Retail source: D:\Dev\Projects\DarkReign\Unitact.c (lines 4605-4820)
// Target span: [0xa48c0, 0xa4c28) (872 bytes)

enum ServiceOrderType {
    SO_REPAIRSELF = 13,
    SO_REARMSELF = 14
};

enum ServiceSelfState {
    SERVICE_STATE_IDLE = 0,
    SERVICE_STATE_APPROACHING = 1,
    SERVICE_STATE_SERVICING = 2,
    SERVICE_STATE_EXITING = 3
};

using UnitTypeServiceView = UnitType;
using BuildingTypeServiceView = BuildingType;
using ServiceBuilding = Building;

struct ServiceBuildId {
    ServiceBuilding *building;
    int id;
};

struct ServiceSelfOrder {
    ServiceBuildId b;                                 // LP64: 120..135
    int returnX;                                      // LP64: 136
    int returnY;                                      // LP64: 140
    int state;                                        // LP64: 144
};

struct ServiceUnit {
    UnitTypeServiceView *type;                        // 0..7
    unsigned char unknown04[0x10 - 0x04];             // 8..19
    unsigned char _dr_lp64_align_16_0[4];             // 20..23
    unsigned char teamIndex;                          // 24 (matches unit.h)
    unsigned char unknown11[120 - 25];                // 25..119
    ServiceSelfOrder serviceself;                     // 120..147
    unsigned char unknown74[296 - 148];               // 148..295 (health @ 296)
    int health;                                       // +0xe0
    unsigned char unknowne4[0x12c - 0xe4];            // +0xe4..+0x12b

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_14[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_15[8];
#endif
    int x;                                            // +0x12c
    int y;                                            // +0x130
    unsigned char unknown134[0x188 - 0x134];          // +0x134..+0x187


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_4[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_12[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_13[8];
#endif
    int motionState;                                  // +0x188
    unsigned char unknown18c[0x1c0 - 0x18c];          // +0x18c..+0x1bf


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_448_5[4];
#endif
    int moveDestinationX;                             // +0x1c0
    int moveDestinationY;                             // +0x1c4
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall provisional_sub_64100(ServiceBuildId *ref);
ServiceBuilding *__fastcall BuildId_Get(ServiceBuildId *ref);
int __fastcall Unit_IsStopped(ServiceUnit *unit);
void __fastcall Unit_StopMotion(ServiceUnit *unit);
void __fastcall provisional_sub_a0d50(ServiceUnit *unit);
int __fastcall Unit_SumPartWeaponField(ServiceUnit *unit);
int __fastcall Unit_SumPartWeaponCounters(ServiceUnit *unit);
void __fastcall Build_UpdateUnitQueueThunk(ServiceBuilding *building, ServiceUnit *unit);
int __fastcall Ai_IsTeamValid(int teamIndex);
unsigned __fastcall PathRequest_NextId(void);
void __fastcall Unit_RequestMove(ServiceUnit *unit, int x, int y, unsigned requestId);

extern const char retail_source_path_001f67a0[];
extern const char retail_source_path_001f67cc[];
extern const char retail_source_path_001f681c[];
extern const char retail_source_path_001f686c[];
extern const char retail_source_path_001f6890[];

extern const char g_unitactAssertServiceType[];
extern const char g_unitactAssertUnit[];
extern const char g_unitactAssertBuildIdValidCase1[];
extern const char g_unitactAssertBuildIdValidCase2[];
extern const char g_unitactErrServiceStateInvalid[];
}

static inline int ServiceAbs(int value) {
    return value < 0 ? -value : value;
}

extern "C" void __fastcall InstallationServiceDispatch(ServiceUnit *unit, int service_type) {
    if (!((service_type == SO_REARMSELF) || (service_type == SO_REPAIRSELF))) {
        DR_ASSERT_AT(4610, retail_source_path_001f67a0, g_unitactAssertServiceType,
                     "(service_type == SO_REARMSELF) || (service_type == SO_REPAIRSELF)");
    }

    if (!unit) {
        DR_ASSERT_AT(4613, retail_source_path_001f67cc, g_unitactAssertUnit, "unit");
    }

    switch (unit->serviceself.state) {
    case SERVICE_STATE_IDLE:
        break;

    case SERVICE_STATE_APPROACHING: {
        ServiceBuilding *building;
        if (!provisional_sub_64100(&unit->serviceself.b)) {
            DR_ASSERT_AT(4637, retail_source_path_001f681c, g_unitactAssertBuildIdValidCase1,
                         "BuildId_Valid (&unit->sorder.serviceself.b)");
        }
        building = BuildId_Get(&unit->serviceself.b);
        if (Unit_IsStopped(unit)) {
            int padX = building->tileX + building->type->assocOffsetX;
            int padY = building->tileY + building->type->assocOffsetY;
            if (padX == unit->x && padY == unit->y && unit->motionState == 0) {
                unit->serviceself.state = SERVICE_STATE_SERVICING;
            }
        }
        break;
    }

    case SERVICE_STATE_SERVICING: {
        ServiceBuilding *building;
        int done;
        if (!provisional_sub_64100(&unit->serviceself.b)) {
            DR_ASSERT_AT(4676, retail_source_path_001f686c, g_unitactAssertBuildIdValidCase2,
                         "BuildId_Valid (&unit->sorder.serviceself.b)");
        }
        building = BuildId_Get(&unit->serviceself.b);
        if (service_type == SO_REARMSELF) {
            done = (Unit_SumPartWeaponField(unit) <= Unit_SumPartWeaponCounters(unit));
        } else {
            done = (unit->type->maxHealth == unit->health);
        }

        if (done) {
            int exitX;
            int exitY;
            Build_UpdateUnitQueueThunk(building, unit);
            if (Ai_IsTeamValid(unit->teamIndex)) {
                exitX = unit->serviceself.returnX;
                exitY = unit->serviceself.returnY;
            } else {
                exitX = building->exitX;
                exitY = building->exitY;
            }
            Unit_RequestMove(unit, exitX, exitY, PathRequest_NextId());
            unit->serviceself.state = SERVICE_STATE_EXITING;
        } else {
            int padX = building->tileX + building->type->assocOffsetX;
            int padY = building->tileY + building->type->assocOffsetY;
            int unitX = unit->x;
            if (padX != unitX || unit->y != padY || unit->motionState != 0) {
                int unitY = unit->y;
                int dx;
                int dy;
                int dist;
                int motionState;
                unit->serviceself.state = SERVICE_STATE_APPROACHING;
                dx = ServiceAbs(unitX - padX);
                dy = ServiceAbs(unitY - padY);
                dist = (dx > dy) ? dx : dy;
                motionState = unit->motionState;
                if (dist > 5) {
                    if (motionState != 1 && motionState != 2 && motionState != 3) {
                        Unit_RequestMove(unit, padX, padY, PathRequest_NextId());
                    }
                } else {
                    if (((motionState == 1 || motionState == 2 || motionState == 3) &&
                         (unit->moveDestinationX != padX || unit->moveDestinationY != padY)) ||
                        (motionState == 0 && (padX != unitX || padY != unitY))) {
                        Unit_RequestMove(unit, padX, padY, PathRequest_NextId());
                    }
                }
            }
        }
        break;
    }

    case SERVICE_STATE_EXITING:
        if (Unit_IsStopped(unit)) {
            ServiceBuilding *building = BuildId_Get(&unit->serviceself.b);
            int padX;
            int padY;
            if (building) {
                padX = building->tileX + building->type->assocOffsetX;
                padY = building->tileY + building->type->assocOffsetY;
            }
            if (building && unit->x == padX && unit->y == padY) {
                int exitX;
                int exitY;
                if (Ai_IsTeamValid(unit->teamIndex)) {
                    exitX = unit->serviceself.returnX;
                    exitY = unit->serviceself.returnY;
                } else {
                    exitX = building->exitX;
                    exitY = building->exitY;
                }
                Unit_RequestMove(unit, exitX, exitY, PathRequest_NextId());
            } else {
                Unit_StopMotion(unit);
                provisional_sub_a0d50(unit);
            }
        }
        break;

    default:
        g_errorFile = DR_STR(retail_source_path_001f6890, "D:\\Dev\\Projects\\DarkReign\\Unitact.c");
        g_errorLine = 4818;
        Game_Error(4, DR_STR(g_unitactErrServiceStateInvalid, "Service state invalid for unit"));
        break;
    }
}
