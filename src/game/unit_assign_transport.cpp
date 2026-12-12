// GOG 2.1.0.46 DKREIGN.EXE RVA [0x6edb0,0x6eee9).
// Semantic name; prior aliases AssignTransport/helper_6edb0. Original name unknown.
#include "building_full.h"
#include "retail_strings.h"

struct Trail;
struct Waypoint;
// Corresponds to Unit6f210 and SquadMember order/field6c at the same offsets.
// Separate scoped view is necessary because shared headers omit localTrail,
// the second order and the two pointer pairs. No byte-offset dereferences.
struct TransportUnit {
    unsigned char unknownPrefix[0x54];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[8];
#endif
    Trail *localTrail;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_2[8];
#endif
    int order;
    unsigned char unknownOrderState[0x6c - 0x5c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_3[8];
#endif
    Trail *orderTrail;
    Waypoint *orderWaypoint;
    unsigned char unknownBetweenOrders[0x90 - 0x74];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_4[4];
#endif
    int pendingOrder;
    unsigned char unknownPendingState[0xa4 - 0x94];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_164_5[4];
#endif
    Trail *pendingTrail;
    Waypoint *pendingWaypoint;
};
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall provisional_sub_56590(Trail *); // retail 0x56590
Waypoint *__fastcall provisional_Trail_AppendWaypoint(Trail *, int, int, int, int); // 0x56710
void __fastcall Unit_BeginLocalTrail(TransportUnit *, int); // 0xa1e00
extern const char transportUnitCondition[], transportTrailCondition[];
extern const char transportProducerCondition[], transportDestinationCondition[];
extern const char transportUnitFile[], transportTrailFile[];
extern const char transportProducerFile[], transportDestinationFile[];
extern const char clearOrderUnit[], assertClearFile[];
}

extern "C" void __fastcall Unit_AssignTransport(
    TransportUnit *unit, Building *producer, Building *destination)
{
    if (!unit) DR_ASSERT_AT(1694, transportUnitFile, transportUnitCondition, "u");
    if (!unit->localTrail)
        DR_ASSERT_AT(1695, transportTrailFile, transportTrailCondition, "u->localtrail");
    if (!producer)
        DR_ASSERT_AT(1696, transportProducerFile, transportProducerCondition, "b");
    if (!destination)
        DR_ASSERT_AT(1697, transportDestinationFile, transportDestinationCondition, "bdest");
    int producerX = producer->tileX + producer->type->assocOffsetX;
    int producerY = producer->tileY + producer->type->assocOffsetY;
    int destinationX = destination->tileX + destination->type->assocOffsetX;
    int destinationY = destination->tileY + destination->type->assocOffsetY;
    // The repeated null assertion is an inlined clear-orders operation.
    // Keep it even though it follows a dereference. VC4.2 retains the diagnostic;
    // returning from a failed null assertion subsequently dereferences null.
    if (!unit) DR_ASSERT_AT(255, assertClearFile, clearOrderUnit, "u");
    provisional_sub_56590(unit->localTrail);
    if (unit->order == 9) {
        unit->orderTrail = 0;
        unit->orderWaypoint = 0;
    }
    if (unit->pendingOrder == 9) {
        unit->pendingTrail = 0;
        unit->pendingWaypoint = 0;
    }
    provisional_Trail_AppendWaypoint(unit->localTrail, 0, producerX, producerY, 0);
    provisional_Trail_AppendWaypoint(unit->localTrail, 0, destinationX, destinationY, 0);
    Unit_BeginLocalTrail(unit, 1);
}
