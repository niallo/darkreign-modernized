// LP64 override for src/unitact_return_to_origin_or_stop.cpp (UnitAct_ReturnToOriginOrStop).
// Uses canonical LP64 SquadMember (unit_state.h), UnitPart (unit_part.h),
// and ActOrderView (originX @ 152, originY @ 156).

#include <stddef.h>
#include <string.h>
#include "retail_strings.h"
#include "unit_part.h"
#include "unit_state.h"

struct alignas(8) ActTarget32 {
    unsigned char raw[32];
};

struct ActOrderView {
    int type;                       // offset 112
    unsigned int tick;              // offset 116
    ActTarget32 target;             // offset 120..151 (32B, align 8)
    int originX;                    // offset 152
    int originY;                    // offset 156
};

static_assert(offsetof(SquadMember, order) == 112, "SquadMember::order LP64 offset");
static_assert(offsetof(SquadMember, pendingOrder) == 196, "SquadMember::pendingOrder LP64 offset");
static_assert(offsetof(SquadMember, activeTenacity) == 272, "SquadMember::activeTenacity LP64 offset");
static_assert(offsetof(SquadMember, x) == 400, "SquadMember::x LP64 offset");
static_assert(offsetof(SquadMember, parts) == 704, "SquadMember::parts LP64 offset");

static inline int pendingOrderKind(const SquadMember *u) {
    int kind = 0;
    memcpy(&kind, u->pendingOrder, sizeof(kind));
    return kind;
}

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned int g_gameTick;

extern const char g_moveUnitCondition[];
extern const char g_moveUnitFile[];
extern const char g_moveMinXCondition[];
extern const char g_moveMinXFile[];
extern const char g_moveMinYCondition[];
extern const char g_moveMinYFile[];
extern const char g_moveMaxXCondition[];
extern const char g_moveMaxXFile[];
extern const char g_moveMaxYCondition[];
extern const char g_moveMaxYFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned int __fastcall PathRequest_NextId();
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned int request);
void __fastcall Unit_StopMotion(SquadMember *unit);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
int __fastcall provisional_Unitact_c_routine_at_0xa3790(
    SquadMember *unit, int originX, int originY, int arg3, int arg4);
}

static inline void inlineMoveTo(SquadMember *unit, int destx, int desty) {
    if (!unit)
        DR_ASSERT_FILE_AT(491, g_moveUnitFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          g_moveUnitCondition, "u");
    if (destx <= 0)
        DR_ASSERT_FILE_AT(492, g_moveMinXFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          g_moveMinXCondition, "destx > 0");
    if (desty <= 0)
        DR_ASSERT_FILE_AT(493, g_moveMinYFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          g_moveMinYCondition, "desty > 0");
    if (g_mapWidth <= destx)
        DR_ASSERT_FILE_AT(494, g_moveMaxXFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          g_moveMaxXCondition, "destx < mapsizex");
    if (g_mapHeight <= desty)
        DR_ASSERT_FILE_AT(495, g_moveMaxYFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          g_moveMaxYCondition, "desty < mapsizey");

    unsigned int request = PathRequest_NextId();
    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_ResetMotion(part);
    Unit_RequestMove(unit, destx, desty, request);
    unit->order = 2;
    unit->orderTick = g_gameTick;
    unit->destinationX = destx;
    unit->destinationY = desty;
    unit->moveRequest = request;
    unit->field6c = 0;
}

extern "C" void __fastcall UnitAct_ReturnToOriginOrStop(SquadMember *unit) {
    ActOrderView *ord = reinterpret_cast<ActOrderView *>(&unit->order);
    provisional_sub_a0d50(unit);
    if (provisional_Unitact_c_routine_at_0xa3790(
            unit, ord->originX, ord->originY, -1, -1))
        return;

    if (unit->activeTenacity == 1 &&
        pendingOrderKind(unit) == 0 &&
        (unit->x != ord->originX || unit->y != ord->originY)) {
        inlineMoveTo(unit, ord->originX, ord->originY);
        return;
    }

    Unit_StopMotion(unit);
    provisional_sub_a0d50(unit);
}
