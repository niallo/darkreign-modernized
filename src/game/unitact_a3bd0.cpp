#include "unit.h"
#include "unit_type.h"
#include "part_type.h"
#include "unit_part.h"
#include "unit_id.h"
#include "building_id.h"
#include "retail_strings.h"

struct TargetRecord {
    int kind;
    union {
        struct { int x, y; } ground;
        UnitId unit;
        struct { BuildId id; int x, y; } building;
    } data;
};

struct ProvisionalState {
    int kind;
    int words[13];
};

template <class T>
struct ObservedField {
    static T &at(void *base, unsigned offset) {
        return *reinterpret_cast<T *>(static_cast<char *>(base) + offset);
    }
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_gameTick;
extern int g_unitActRetaliateStep;
extern const float g_unitActHypotenuseScale;

extern const char unitCondition[];
extern const char unitFile[];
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
extern const char g_unitActHypotenuseFile[];

void __fastcall Target_InitFromEntity(TargetRecord *target, int mode,
    SquadMember *unit, Building *building, int x, int y);
int __fastcall Target_IsValid(TargetRecord *target);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, TargetRecord *target);
unsigned __fastcall PathRequest_NextId();
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned request);
unsigned __fastcall Line_HypotenuseAt(int x, int y, const char *file, int line);
int __fastcall Map_IsInteriorTile(int x, int y);
int __fastcall Unit_SharesRegion(SquadMember *unit, int x, int y);
unsigned __fastcall Random_NextLevelSeeded(unsigned limit);
}

static inline int absolute(int value) {
    return value < 0 ? -value : value;
}

static inline WeaponDefinition *findPrimaryWeapon(UnitType *unitType, int checkNull) {
    if (checkNull && !unitType)
        DR_ASSERT_AT(3087, unitFile, unitCondition, "u");
    int count = unitType->partinfo.count;
    for (int i = 0; i < count; ++i) {
        PartType *partType = unitType->partinfo.types[i];
        if (partType->weaponCount > 0)
            return partType->weapons[0].weapon;
    }
    return 0;
}

static inline void inlineMoveTo(SquadMember *unit, int destx, int desty) {
    if (!unit)
        DR_ASSERT_AT(491, g_moveUnitFile, g_moveUnitCondition, "u");
    if (destx <= 0)
        DR_ASSERT_AT(492, g_moveMinXFile, g_moveMinXCondition, "destx > 0");
    if (desty <= 0)
        DR_ASSERT_AT(493, g_moveMinYFile, g_moveMinYCondition, "desty > 0");
    if (destx >= g_mapWidth)
        DR_ASSERT_AT(494, g_moveMaxXFile, g_moveMaxXCondition, "destx < mapsizex");
    if (desty >= g_mapHeight)
        DR_ASSERT_AT(495, g_moveMaxYFile, g_moveMaxYCondition, "desty < mapsizey");

    unsigned request = PathRequest_NextId();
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

extern "C" void __fastcall UnitAct_RespondToAttack(
    SquadMember *u, SquadMember *attacker, int allowRetreat)
{
    if (!attacker || !u)
        return;

    if (u->type->moveMode == 2)
        return;

    if (!ObservedField<int>::at(u, 0xc8) && !ObservedField<int>::at(u, 0xcc))
        return;

    TargetRecord target;
    Target_InitFromEntity(&target, 2, attacker, 0, attacker->x, attacker->y);
    if (!Target_IsValid(&target))
        return;

    WeaponDefinition *weapon = findPrimaryWeapon(u->type, 1);

    int canRetaliate;
    if (UnitAct_CanEngageTarget(u, &target) &&
        weapon &&
        weapon->damage >= 0 &&
        (u->flags & 0x100)) {
        canRetaliate = 1;
    } else {
        canRetaliate = 0;
    }

    int stance = ObservedField<int>::at(u, 0xcc);
    if (!stance)
        return;

    ProvisionalState *curState = &ObservedField<ProvisionalState>::at(u, 0x58);
    if (curState->kind == 1) {
        int subKind = ObservedField<int>::at(u, 0x60);
        if (subKind == 2)
            return;
        if (stance < 2)
            return;
        if (!canRetaliate)
            return;
        if (subKind == 3) {
            int ok = 1;
            for (int i = 0; i < 4 && ok; ++i) {
                void *targetObj = ObservedField<void *>::at(u, 0x64);
                void *targetType = ObservedField<void *>::at(targetObj, 0x0);
                UnitType *slotType = ObservedField<UnitType *>::at(targetType, 0x110 + i * 0xc);
                if (slotType && findPrimaryWeapon(slotType, 0))
                    ok = 0;
            }
            if (!ok)
                return;
        }
    } else if (curState->kind != 0) {
        return;
    }

    ProvisionalState *savedState = &ObservedField<ProvisionalState>::at(u, 0x90);
    if (!savedState->kind) {
        if (curState->kind == 0) {
            if (ObservedField<int>::at(u, 0xc8) < 2 && (u->flags & 0x100)) {
                inlineMoveTo(u, u->x, u->y);
                *savedState = *curState;
            } else {
                savedState->kind = 21;
            }
        } else {
            *savedState = *curState;
        }
    }

    int moveDist;
    if (canRetaliate) {
        moveDist = g_unitActRetaliateStep;
        ObservedField<int>::at(u, 0xcc) = 2;
    } else {
        if (allowRetreat <= 0)
            return;
        moveDist = -static_cast<int>(u->type->seeingRange);
    }

    int ux = u->x;
    int uy = u->y;
    int dx = attacker->x - ux;
    int dy = attacker->y - uy;
    int hyp = static_cast<int>(
        Line_HypotenuseAt(absolute(dx), absolute(dy),
                          DR_STR(g_unitActHypotenuseFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c"),
                          4300));
    float scale = static_cast<float>(moveDist) /
        (static_cast<float>(hyp) * g_unitActHypotenuseScale);
    int offX = static_cast<int>(static_cast<float>(dx) * scale);
    int offY = static_cast<int>(static_cast<float>(dy) * scale);

    int tries = 0;
    do {
        int destX = ux + offX;
        int destY = uy + offY;
        if (Map_IsInteriorTile(destX, destY) && Unit_SharesRegion(u, destX, destY)) {
            inlineMoveTo(u, destX, destY);
            return;
        }
        ++tries;
        int rangeX = u->type->seeingRange;
        offX = static_cast<int>(Random_NextLevelSeeded(rangeX * 2 + 1)) - rangeX;
        int rangeY = u->type->seeingRange;
        offY = static_cast<int>(Random_NextLevelSeeded(rangeY * 2 + 1)) - rangeY;
    } while (tries <= 3);
}
