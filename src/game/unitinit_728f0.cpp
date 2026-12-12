// GOG 2.1.0.46 DKREIGN.EXE decoded [0x728f0, 0x72ed1) (1505 bytes).
// Provisional Unitinit.c routine @provisional_initialize@16.
// Shared types are views established elsewhere; unrecovered field names remain provisional.
#include <string.h>
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"
#include "team_data_full.h"

struct ProvisionalTrailPair;
struct SortDisplayElement;

namespace {

static inline int &intAt(void *base, unsigned offset) {
    return *reinterpret_cast<int *>(static_cast<unsigned char *>(base) + offset);
}

static inline unsigned char &byteAt(void *base, unsigned offset) {
    return *(static_cast<unsigned char *>(base) + offset);
}

static inline void * &ptrAt(void *base, unsigned offset) {
    return *reinterpret_cast<void * *>(static_cast<unsigned char *>(base) + offset);
}

static inline SquadMember * &unitAt(void *base, unsigned offset) {
    return *reinterpret_cast<SquadMember * *>(static_cast<unsigned char *>(base) + offset);
}

static inline void *addrAt(void *base, unsigned offset) {
    return static_cast<unsigned char *>(base) + offset;
}

} // namespace

// C++-mangled claimed symbol at RVA 0x56550.
void __fastcall provisional_Trail_056550(ProvisionalTrailPair **slot);

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Part_AllocateId();
int __fastcall Part_ReserveId(int id);
int __fastcall Unit_MoveLevelForType(int typeKind);
void __fastcall provisional_Buildid_064040(void *buildId);
int __fastcall Random_NextLevelSeeded(int range);
void __fastcall provisional_sub_57270(void *subObj);
void __fastcall UnitList_Init(void *list);
void __fastcall UnitId_Clear(void *unitId);
void __fastcall Path_Init(void *path);
UnitPart *__fastcall Part_Create(PartType *partType, SquadMember *unit,
                                           UnitPart *parentPart, int arg4, int team);
int __fastcall Sprite_GetFrameCount(Sprite *sprite);
int __fastcall UnitPart_GetSpriteFrame(UnitPart *part);
int __fastcall Sprite_GetRotationCount(Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotationCount);
SortDisplayElement *__fastcall SortDisplay_Create(Sprite *sprite, int variant,
                                                  int team, int frame, int rotation,
                                                  int x, int y, int layer, int arg9);
void __fastcall SortDisplay_SetPalette(SortDisplayElement *element, int palette);
void __fastcall SortDisplay_SetState(SortDisplayElement *element, int state);
void __fastcall provisional_Team_c_routine_at_0x1d80(int team);

extern int g_healthTotal;

extern const char provisional_condition_001e7280[];
extern const char retail_source_path_001e7284[];
extern const char provisional_condition_001e72ac[];
extern const char retail_source_path_001e72b0[];
extern const char provisional_condition_001e72d8[];
extern const char retail_source_path_001e72fc[];
extern const char provisional_condition_001e7324[];
extern const char retail_source_path_001e7330[];

extern const char g_shadowFrameUnitCondition[];
extern const char g_shadowFrameUnitFile[];
extern const char g_shadowFrameBasePartCondition[];
extern const char g_shadowFrameBasePartFile[];
extern const char g_shadowFrameSpriteCondition[];
extern const char g_shadowFrameSpriteFile[];

extern const char g_unitTeamInsertCondition[];
extern const char g_unitTeamInsertFile[];

static inline void createShadowDisplay(SquadMember *u, Sprite *shadowsprite, int team) {
    if (!reinterpret_cast<unsigned long>(u))
        Game_Assert(1188, g_shadowFrameUnitFile, g_shadowFrameUnitCondition);
    if (!u->parts)
        Game_Assert(1189, g_shadowFrameBasePartFile, g_shadowFrameBasePartCondition);
    if (!reinterpret_cast<unsigned long>(shadowsprite))
        Game_Assert(1190, g_shadowFrameSpriteFile, g_shadowFrameSpriteCondition);

    int frame = Sprite_GetFrameCount(shadowsprite) - 1;
    int partFrame = UnitPart_GetSpriteFrame(u->parts);
    if (frame >= partFrame)
        frame = partFrame;

    int rotCount = Sprite_GetRotationCount(shadowsprite);
    int rot = Direction_ToSpriteRotation(u->parts->direction, rotCount);

    SortDisplayElement *sd = SortDisplay_Create(
        u->type->fielda8Sprite, 0, team, frame, rot,
        intAt(u, 408), intAt(u, 412), 1, 0);
    ptrAt(u, 784) = sd;
    SortDisplay_SetPalette(sd, 0x30);
    SortDisplay_SetState(static_cast<SortDisplayElement *>(ptrAt(u, 784)), 2);
}

static inline void insertIntoTeamList(SquadMember **head, SquadMember *u) {
    if (!reinterpret_cast<unsigned long>(u))
        Game_Assert(85, g_unitTeamInsertFile, g_unitTeamInsertCondition);
    unitAt(u, 744) = 0;
    unitAt(u, 736) = *head;
    if (*head)
        unitAt(*head, 744) = u;
    *head = u;
}

void __fastcall provisional_initialize(SquadMember *u, UnitType *ut, int team, int id) {
    if (!u)
        Game_Assert(598, retail_source_path_001e7284, provisional_condition_001e7280);
    if (!ut)
        Game_Assert(599, retail_source_path_001e72b0, provisional_condition_001e72ac);
    if (team < 0 || team >= 9)
        Game_Assert(600, retail_source_path_001e72fc, provisional_condition_001e72d8);

    u->type = ut;
    ptrAt(u, 736) = 0;
    ptrAt(u, 744) = 0;
    ptrAt(u, 752) = 0;
    ptrAt(u, 760) = 0;
    ptrAt(u, 768) = 0;
    ptrAt(u, 776) = 0;

    if (id == -1)
        u->id = Part_AllocateId();
    else
        u->id = Part_ReserveId(id);

    u->field08 = ut->moveMode;
    u->moveLevel = Unit_MoveLevelForType(u->field08);
    u->teamIndex = static_cast<unsigned char>(team);
    intAt(u, 28) = 0;

    u->flags &= ~0x01u;
    u->flags &= ~0x02u;
    if (u->type->flags & 0x4000u)
        u->flags |= 0x04u;
    else
        u->flags &= ~0x04u;
    u->flags &= ~0x08u;
    u->flags &= ~0x10u;

    intAt(u, 920) = intAt(ut, 0xd48);
    for (int i = 0; i < 16; ++i) {
        intAt(u, 792 + i * 8) = 0;
        intAt(u, 796 + i * 8) = 0;
    }

    if ((u->type->flags & 0x80000u) == 0)
        u->flags |= 0x80u;
    else
        u->flags &= ~0x80u;
    if ((u->type->flags & 0x40000u) == 0)
        u->flags |= 0x40u;
    else
        u->flags &= ~0x40u;
    if ((u->type->flags & 0x200000u) == 0)
        u->flags |= 0x100u;
    else
        u->flags &= ~0x100u;

    intAt(u, 924) = 0;
    intAt(u, 928) = 0;
    intAt(u, 932) = 0;
    intAt(u, 936) = 9;
    intAt(u, 940) = 0;
    provisional_Buildid_064040(addrAt(u, 944));

    intAt(u, 312) = 0;
    intAt(u, 316) = 0;
    u->flags &= ~0x200u;

    if (u->type->flags & 0x40000000u) {
        int minVal = intAt(u->type, 4012);
        int maxVal = intAt(u->type, 4016);
        intAt(u, 28) = Random_NextLevelSeeded(maxVal - minVal + 1) + minVal;
    }

    memset(u->displayTeamForViewer, static_cast<unsigned char>(team), 9);
    for (int t = 0; t < 9; ++t) {
        u->visibleToTeam[t] = 0;
        u->unknown2d[t] = 0;
    }

    memset(addrAt(u, 76), 0, 20);
    provisional_Trail_056550(reinterpret_cast<ProvisionalTrailPair **>(&u->trail));

    u->order = 0;
    intAt(u, 196) = 0;
    u->orderTick = 0;

    int settingA = intAt(u->type, 0xd4c);
    if (settingA == -1)
        settingA = g_teamData[team].defaultTenacity;
    int settingB = intAt(u->type, 0xd50);
    if (settingB == -1)
        settingB = g_teamData[team].defaultSelfPreservation;
    int settingC = intAt(u->type, 0xd54);
    if (settingC == -1)
        settingC = g_teamData[team].defaultAutonomy;

    intAt(u, 284) = settingA;
    intAt(u, 288) = settingB;
    intAt(u, 292) = settingC;

    u->health = ut->maxHealth;
    intAt(u, 300) = 0;
    intAt(u, 304) = intAt(ut, 3584);
    intAt(u, 308) = 0;
    u->flags &= ~0x20u;
    provisional_Buildid_064040(addrAt(u, 40));

    u->x = -1;
    u->y = -1;
    intAt(u, 408) = -1;
    intAt(u, 412) = -1;

    provisional_sub_57270(addrAt(u, 416));
    UnitList_Init(addrAt(u, 976));
    provisional_Buildid_064040(&u->sourceBuilding);
    provisional_Buildid_064040(&u->destinationBuilding);
    UnitId_Clear(addrAt(u, 504));
    UnitId_Clear(addrAt(u, 512));

    u->motionState = 0;
    u->pendingAction = 0;
    Path_Init(addrAt(u, 1024));

    u->activeMoveRequest = 0;
    u->moveDestinationX = u->x;
    u->moveDestinationY = u->y;
    intAt(u, 596) = u->x;
    intAt(u, 600) = u->y;
    byteAt(u, 604) = 0;
    byteAt(u, 605) = 0;
    byteAt(u, 606) = 0;
    u->waitUntil = 0;
    u->squad = 0;
    u->travelEstimate = 0;
    memset(addrAt(u, 1024), 0, 16);

    UnitPart *prevPart = 0;
    for (int p = 0; p < ut->partinfo.count; ++p) {
        prevPart = Part_Create(ut->partinfo.types[p], u, prevPart, 0, team);
        if (p == 0)
            u->parts = prevPart;
    }

    ptrAt(u, 784) = 0;
    if (u->type->fielda8Sprite)
        createShadowDisplay(u, u->type->fielda8Sprite, team);

    if (!u->parts)
        Game_Assert(813, retail_source_path_001e7330, provisional_condition_001e7324);

    insertIntoTeamList(reinterpret_cast<SquadMember **>(g_teamData[u->teamIndex].unknownE0), u);
    ++(*reinterpret_cast<int *>(g_teamData[u->teamIndex].unknownE0 + 68));
    provisional_Team_c_routine_at_0x1d80(team);
    g_healthTotal += u->health;
}

} // extern "C"
