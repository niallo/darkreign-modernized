#include "battle_hud.h"
#include "battle_camera.h"
#include "trail.h"
#include "overlay.h"
#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb0410, 0xb225f) (7759 bytes).
// Source unit: Igievnt.c (anchored by Game_Assert source path strings at
// lines 144, 150, 152, 169, 355, 400, 413, 644, 3149..3639).
// Legacy queue/binding symbol: @f_b0410@0 (to be renamed).
// Semantic symbol: IgiEvnt_DispatchMapClickAction (@IgiEvnt_DispatchMapClickAction@0).
// Resolves the current map-click context action via IgiEvent_ResolveAction
// (RVA 0xaf6a0) and dispatches all 46 action cases (0..45): unit movement/attack/
// guard/disembark/transport/teleport/construction orders, unit/building selection,
// primary building assignment, building actions/repair, and waypoint trail editing.

#include "building_id.h"
#include "retail_strings.h"
#include "unit_id.h"

enum {
    BUILDING_MAX_ATTACHED_UNITS = 4,
    UNITTYPE_MAXSNDSET = 4
};

struct provisional_SoundRecord {
    int unknown00;
    int value04;
    int unknown08;
    int unknown0c;
};

struct UnitSoundSet {
    int count;
    provisional_SoundRecord entries[UNITTYPE_MAXSNDSET];
};

struct IgiUnitType {
    int typeId;
    unsigned char pad04[0x108 - 0x04];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_264[16]; // arm64: selectSounds at 0x118 (280)
#endif
    UnitSoundSet selectSounds;
    UnitSoundSet orderSounds;
    unsigned char pad190[0xce4 - (0x14c + sizeof(UnitSoundSet))];
    unsigned int flags;
};

struct IgiUnit {
    IgiUnitType *type;
    int id;
    unsigned char pad08[0x10 - 0x08];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16[4]; // arm64: teamIndex at 24
#endif
    unsigned char teamIndex;
};

#include "unitlist_layout.h"
using IgiUnitList = UnitList;

struct IgiBuildingType {
    int typeId;
    unsigned char pad04[0x224 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_0[64]; // arm64: low224 at 612, assocOffset at 620, prereqId at 632
#endif
    dr_ulong32 footprintPacked;   // bits 16..19: signed height, bits 20..23: signed width
    unsigned char pad228[0x22c - 0x228];
    dr_ulong32 entryOffsetPacked; // bits 0..3: signed dx, bits 4..7: signed dy
    unsigned char pad230[0x238 - 0x230];
    unsigned short category;
#ifdef DR_PORT_LP64
    unsigned char pad23a[816 - 634];
#else
    unsigned char pad23a[0x2cc - 0x23a];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiBuildingType) == 816, "IgiBuildingType LP64 stride");
#endif

struct IgiBuilding {
    IgiBuildingType *type;
    unsigned char pad04[0x18 - 0x04];
    UnitId attachedUnits[BUILDING_MAX_ATTACHED_UNITS];
    unsigned char pad38[0x4c - 0x38];
    unsigned long id;
    int team;
    int state;
    unsigned char pad58[0x70 - 0x58];
    int tileX;
    int tileY;
    unsigned char pad78[0x98 - 0x78];
    UnitId teamUnits[16];
    unsigned char pad118[0x108 - 0x98]; // overlapped in retail layout; primaryFlag at 0x108
};

struct IgiBuildingWithPrimary {
    IgiBuildingType *type;
    unsigned char pad04[0x18 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[16];
#endif
    UnitId attachedUnits[BUILDING_MAX_ATTACHED_UNITS];
    unsigned char pad38[0x4c - 0x38];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_1[12];
    int id;
    int _dr_lp64_pad_id;
#else
    unsigned long id;
#endif
    int team;
    int state;
    unsigned char pad58[0x70 - 0x58];
    int tileX;
    int tileY;
    unsigned char pad78[0x98 - 0x78];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_152_2[8];
#endif
    UnitId teamUnits[14];
    int primaryFlag; // offset 0x108
};
#ifdef DR_PORT_LP64
static_assert(offsetof(IgiBuildingWithPrimary, attachedUnits) == 48, "IgiBuildingWithPrimary::attachedUnits LP64 offset");
static_assert(offsetof(IgiBuildingWithPrimary, id) == 144, "IgiBuildingWithPrimary::id LP64 offset");
static_assert(offsetof(IgiBuildingWithPrimary, team) == 152, "IgiBuildingWithPrimary::team LP64 offset");
static_assert(offsetof(IgiBuildingWithPrimary, state) == 156, "IgiBuildingWithPrimary::state LP64 offset");
static_assert(offsetof(IgiBuildingWithPrimary, tileX) == 184, "IgiBuildingWithPrimary::tileX LP64 offset");
static_assert(offsetof(IgiBuildingWithPrimary, teamUnits) == 232, "IgiBuildingWithPrimary::teamUnits LP64 offset");
static_assert(offsetof(IgiBuildingWithPrimary, primaryFlag) == 456, "IgiBuildingWithPrimary::primaryFlag LP64 offset");
#endif

// Claimed C++ callee (config/claims.json: RVA 0x33a00)
int __fastcall provisional_Sound_033a00(provisional_SoundRecord *entry, int unitId);

extern "C" {
// Claimed and bound callees (config/claims.json and config/bindings.json)
void __fastcall Game_Assert(int line, const char *file, const char *expr);
int __fastcall Random_NextClockSeeded(int range);
void __fastcall IgiEvnt_SetMode(int mode);
void __fastcall IgiEvnt_SetMfdMode(int mode);
void __fastcall IgiEvnt_SelectUnitsInBox(int x1, int y1, int x2, int y2, IgiUnitType *typeFilter);
void __fastcall Igievnt_UpdateSelectionState(void);
int __fastcall Unit_HasBuildingPackage(IgiUnit *unit);
Overlay *__fastcall Ovl_FindAtPoint(int pixelX, int pixelY);
int __fastcall Build_CanPlaceBuilding(IgiUnit *unit, IgiBuildingType *btype, int tileX, int tileY, unsigned char *tileStatusGrid);
void __fastcall Effect_PlayAt(void *msgId, int tileX, int tileY);
void __fastcall Ap_AssignPrimaryBuilding(IgiBuildingWithPrimary *building, int flag1, int flag2);
void __fastcall BuildQueue_StartNextConstructOrder(IgiBuildingWithPrimary *building);
void __fastcall IgiDisp_RefreshPrimaryBuilding(int team, int category);

void __fastcall UnitList_Reset(IgiUnitList *list);
IgiUnit *__fastcall UnitList_GetFirst(IgiUnitList *list);
int __fastcall UnitList_GetCount(IgiUnitList *list);
void __fastcall provisional_ListInsert(IgiUnitList *list, IgiUnit *unit, unsigned long id, int team);
int __fastcall UnitList_FindById(IgiUnitList *list, unsigned long id);
void __fastcall provisional_UnitList_RemoveId(IgiUnitList *list, unsigned long id);
void __fastcall UnitList_PurgeInvalidForTeam(IgiUnitList *list, int team);

void __fastcall provisional_Buildid_064040(BuildId *ref);
void __fastcall provisional_sub_64070(BuildId *ref, IgiBuildingWithPrimary *building);

void __fastcall Trail_AppendCopy(void *dstTrail, void *srcTrail);
int __fastcall provisional_Trail_c_routine_at_0x56f40(void *trail, int x, int y);

void __fastcall provisional_Orders_c_routine_at_0xd1ef0(int team, IgiUnitList *list, int x, int y, int flag);
void __fastcall provisional_Orders_c_routine_at_0xd2270(int team, IgiUnitList *list, int x, int y, int flag);
void __fastcall provisional_Orders_c_routine_at_0xd2440(int team, IgiUnitList *list, int x, int y, int attackMode);
void __fastcall provisional_Orders_c_routine_at_0xd2cd0(int team, IgiUnitList *list, unsigned long unitId);
void __fastcall provisional_Orders_c_routine_at_0xd2e90(int team, IgiUnitList *list, unsigned long unitId, int attackMode);
void __fastcall provisional_Orders_c_routine_at_0xd3050(int team, IgiUnitList *list, unsigned long buildId, int attackMode);
void __fastcall Orders_EnqueueBuildingAction(int team, unsigned long buildId);
void __fastcall Orders_EnqueueBuildingAltAction(int team, unsigned long buildId);
void __fastcall Orders_QueueTeleport(int team, unsigned long buildId, int x, int y);
void __fastcall provisional_Orders_c_routine_at_0xd3920(int team, IgiUnitList *list, int unitTypeId, int unitTeam);
void __fastcall provisional_Orders_c_routine_at_0xd3ae0(int team, IgiUnitList *list, int overlayId);
void __fastcall Orders_QueueDisembark(int team, unsigned long unitId, int allFlag);
void __fastcall Orders_QueueDisembarkBuilding(int team, unsigned long buildId, int allFlag);
void __fastcall Orders_QueueConstructBuilding(int team, unsigned long unitId, int buildingIndex, int x, int y);
void __fastcall provisional_Orders_c_routine_at_0xd4450(int team, IgiUnitList *list, unsigned long unitId);
void __fastcall provisional_Orders_c_routine_at_0xd4610(int team, IgiUnitList *list, unsigned long buildId);
void __fastcall Orders_QueueBuildingRepair(int team, unsigned long buildId);
void __fastcall Orders_QueueCommand39(int team, unsigned long unitId, int x, int y);
void __fastcall Orders_QueueCommand40(int team, unsigned long buildId, int x, int y);
void __fastcall Orders_QueueSetClusterDest(int team, unsigned long buildId, int x, int y);
void __fastcall Orders_EnqueueCommand51(int team, unsigned long unitId, unsigned long buildId, int subCmd, int extra);
void __fastcall provisional_Orders_c_routine_at_0xd5330(int team, IgiUnitList *list, unsigned long buildId);
void __fastcall provisional_Orders_c_routine_at_0xd54f0(int team, IgiUnitList *list, unsigned long buildId);
void __fastcall provisional_Orders_c_routine_at_0xd56b0(int team, IgiUnitList *list, unsigned long buildId);
void __fastcall provisional_Orders_c_routine_at_0xd5870(int team, IgiUnitList *list, unsigned long buildId);
void __fastcall provisional_Orders_c_routine_at_0xd5a30(int team, IgiUnitList *list, unsigned long buildId);
void __fastcall provisional_Orders_c_routine_at_0xd5f50(int team, IgiUnitList *list, int btypeId, int x, int y);
void __fastcall Orders_QueueBackspaceShift(int team, int flag, int x, int y);

// Unbound callees (recorded in proposed_bindings)
int __fastcall IgiEvent_ResolveAction(
    IgiUnit *unit, IgiBuildingWithPrimary *build, int param3,
    unsigned short tileX, unsigned short tileY, int modifiers); // RVA 0xaf6a0
void __fastcall Orders_QueueBuildingCancelOrToggle(int team, unsigned long buildId); // RVA 0xd4c80
void *__fastcall Trail_InsertWaypoint(
    void *trail, void *afterWaypoint, int insertBefore,
    int x, int y, int flags); // RVA 0x567f0

// Bound globals (config/bindings.json)
extern int g_mapViewTileX;                               // RVA 0x1d3df8: viewport tile X
extern int g_mapViewTileY;                               // RVA 0x1d3dfc: viewport tile Y
extern int g_mapWidth;                            // RVA 0x1e5a7c: map width in tiles
extern int g_mapHeight;                            // RVA 0x1e5a80: map height in tiles
extern IgiBuildingType *g_gridBuildingTypes;       // RVA 0x31793c: building type table
extern void *g_msgPrimSel;                          // RVA 0x318330: primary selected message/effect handle
extern void *g_msgCantBuildThere;                   // RVA 0x318334: cant build there message/effect handle
extern int g_igiActionMode;                             // RVA 0x343ce4: current IGI mode
extern IgiUnitList g_igiSelectedUnits;             // RVA 0x343cfc: active selected unit list
extern IgiUnit *g_igiSelectedUnit;             // RVA 0x343d80: primary selected unit (igi_nfo.firstunit)
extern IgiBuildingWithPrimary *g_igiSelectedBuilding; // RVA 0x343d84: selected building (igi_nfo.sbuild)
extern BuildId g_igiSelectedBuildingId;            // RVA 0x343d88: BuildId for selected building
extern int igi_346fcc;                             // RVA 0x346fcc: event modifier flags
extern unsigned short igi_346fd8;                  // RVA 0x346fd8: event tile X
extern unsigned short igi_346fda;                  // RVA 0x346fda: event tile Y
IgiUnit *igi_346fdc = {};                        // RVA 0x346fdc: event target unit (igi_nfo.event.unit)
extern IgiBuildingWithPrimary *igi_346fe0;         // RVA 0x346fe0: event target building (igi_nfo.event.build)
extern int igi_346fe4;                             // RVA 0x346fe4: event extra param
extern unsigned short g_igiSelectedBuildingIndex;  // RVA 0x347148: selected building type index
extern void *g_igiSelectedWaypoint;                // RVA 0x347278: current trail waypoint
extern TrailList g_igiPendingTrail;          // RVA 0x347284: pending trail buffer
extern void *g_igiSelectedTrail;                   // RVA 0x34728c: selected trail
extern unsigned char g_igiTrailCreateFlag;         // RVA 0x347294: trail create flag
extern int g_viewTeam;                               // RVA 0x34d664: current player/view team (myteam)
extern unsigned char g_apEnabledFlag;              // RVA 0x34f161: auto-pilot enabled flag

// Bound Game_Assert strings (config/bindings.json)
extern const char g_igiEvntAssertFileLine144[];
extern const char g_igiAssertCondSoundSet[];
extern const char g_igiEvntAssertFileLine150[];
extern const char g_igiAssertCondSoundSetCount[];
extern const char g_igiEvntAssertFileLine152[];
extern const char g_igiAssertCondSoundPlayNum[];
extern const char g_igiEvntAssertFileLine169[];
extern const char g_igiAssertCondUnit[];
extern const char g_igiEvntAssertFileLine355[];
extern const char g_igiAssertCondInsertSelectedUnit[];
extern const char g_igiEvntAssertFileLine400[];
extern const char g_igiEvntAssertCondLine400[];
extern const char g_igiEvntAssertFileLine413[];
extern const char g_igiEvntAssertCondLine413[];
extern const char g_igiEvntAssertFileLine644[];
extern const char g_igiAssertCondSelectBuilding[];
extern const char g_igiEvntAssertFileLine3149[];
extern const char g_igiEvntAssertCondLine3149[];
extern const char g_igiEvntAssertFileLine3162[];
extern const char g_igiEvntAssertCondLine3162[];
extern const char g_igiEvntAssertFileLine3163[];
extern const char g_igiEvntAssertCondLine3163[];
extern const char g_igiEvntAssertFileLine3175[];
extern const char g_igiEvntAssertCondLine3175[];
extern const char g_igiEvntAssertFileLine3176[];
extern const char g_igiEvntAssertCondLine3176[];
extern const char g_igiEvntAssertFileLine3188[];
extern const char g_igiEvntAssertCondLine3188[];
extern const char g_igiEvntAssertFileLine3189[];
extern const char g_igiEvntAssertCondLine3189[];
extern const char g_igiEvntAssertFileLine3201[];
extern const char g_igiEvntAssertCondLine3201[];
extern const char g_igiEvntAssertFileLine3202[];
extern const char g_igiEvntAssertCondLine3202[];
extern const char g_igiEvntAssertFileLine3215[];
extern const char g_igiEvntAssertCondLine3215[];
extern const char g_igiEvntAssertFileLine3216[];
extern const char g_igiEvntAssertCondLine3216[];
extern const char g_igiEvntAssertFileLine3229[];
extern const char g_igiEvntAssertCondLine3229[];
extern const char g_igiEvntAssertFileLine3230[];
extern const char g_igiEvntAssertCondLine3230[];
extern const char g_igiEvntAssertFileLine3243[];
extern const char g_igiEvntAssertCondLine3243[];
extern const char g_igiEvntAssertFileLine3244[];
extern const char g_igiEvntAssertCondLine3244[];
extern const char g_igiEvntAssertFileLine3257[];
extern const char g_igiEvntAssertCondLine3257[];
extern const char g_igiEvntAssertFileLine3258[];
extern const char g_igiEvntAssertCondLine3258[];
extern const char g_igiEvntAssertFileLine3275[];
extern const char g_igiEvntAssertCondLine3275[];
extern const char g_igiEvntAssertFileLine3299[];
extern const char g_igiEvntAssertCondLine3299[];
extern const char g_igiEvntAssertFileLine3300[];
extern const char g_igiEvntAssertCondLine3300[];
extern const char g_igiEvntAssertFileLine3313[];
extern const char g_igiEvntAssertCondLine3313[];
extern const char g_igiEvntAssertFileLine3314[];
extern const char g_igiEvntAssertCondLine3314[];
extern const char g_igiEvntAssertFileLine3366[];
extern const char g_igiEvntAssertCondLine3366[];
extern const char g_igiEvntAssertFileLine3378[];
extern const char g_igiEvntAssertCondLine3378[];
extern const char g_igiEvntAssertFileLine3390[];
extern const char g_igiEvntAssertCondLine3390[];
extern const char g_igiEvntAssertFileLine3404[];
extern const char g_igiEvntAssertCondLine3404[];
extern const char g_igiEvntAssertFileLine3405[];
extern const char g_igiEvntAssertCondLine3405[];
extern const char g_igiEvntAssertFileLine3422[];
extern const char g_igiEvntAssertCondLine3422[];
extern const char g_igiEvntAssertFileLine3437[];
extern const char g_igiEvntAssertCondLine3437[];
extern const char g_igiEvntAssertFileLine3438[];
extern const char g_igiEvntAssertCondLine3438[];
extern const char g_igiEvntAssertFileLine3524[];
extern const char g_igiEvntAssertCondLine3524[];
extern const char g_igiEvntAssertFileLine3583[];
extern const char g_igiEvntAssertCondLine3583[];
extern const char g_igiEvntAssertFileLine3594[];
extern const char g_igiEvntAssertCondLine3594[];
extern const char g_igiEvntAssertFileLine3605[];
extern const char g_igiEvntAssertCondLine3605[];
extern const char g_igiEvntAssertFileLine3622[];
extern const char g_igiEvntAssertCondLine3622[];
extern const char g_igiEvntAssertFileLine3631[];
extern const char g_igiEvntAssertCondLine3631[];
extern const char g_igiEvntAssertFileLine3639[];
extern const char g_igiEvntAssertCondLine3639[];
}

static inline void PlayUnitSoundSet(UnitSoundSet *s, int unitId)
{
    if (!s) {
        DR_ASSERT_FILE_AT(
            144,
            g_igiEvntAssertFileLine144,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondSoundSet,
            "s");
    }
    if (s->count > 0) {
        if (s->count > UNITTYPE_MAXSNDSET) {
            DR_ASSERT_FILE_AT(
                150,
                g_igiEvntAssertFileLine150,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiAssertCondSoundSetCount,
                "s->count <= UNITTYPE_MAXSNDSET");
        }
        int playnum = Random_NextClockSeeded(s->count);
        if (!(playnum < s->count && playnum >= 0)) {
            DR_ASSERT_FILE_AT(
                152,
                g_igiEvntAssertFileLine152,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiAssertCondSoundPlayNum,
                "playnum < s->count && playnum >= 0");
        }
        provisional_Sound_033a00(&s->entries[playnum], unitId);
    }
}

static inline void PlayUnitOrderSound(IgiUnit *u)
{
    if (!u) {
        DR_ASSERT_FILE_AT(
            169,
            g_igiEvntAssertFileLine169,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondUnit,
            "u");
    }
    PlayUnitSoundSet(&u->type->orderSounds, (int)u->id);
}

static inline int AttackModeFromIgiMode(int mode)
{
    if (mode == 3)
        return 0;
    if (mode == 4)
        return 1;
    return 2;
}

static inline int SignedField4(unsigned long packed, int shift)
{
    return ((int)(packed << (28 - shift))) >> 28;
}

extern "C" void __fastcall IgiEvnt_DispatchMapClickAction(void)
{
    int action = IgiEvent_ResolveAction(
        igi_346fdc, igi_346fe0, igi_346fe4, igi_346fd8, igi_346fda, igi_346fcc);

    switch (action) {
    case 0:
    case 2:
    case 5:
    case 16:
    case 32:
    case 44:
        IgiEvnt_SetMode(0);
        break;

    case 1:
    case 3:
        if (g_igiSelectedUnit) {
            hud::confirm(igi_346fd8, igi_346fda, false);
            PlayUnitSoundSet(&g_igiSelectedUnit->type->orderSounds, (int)g_igiSelectedUnit->id);
            provisional_Orders_c_routine_at_0xd2270(
                g_viewTeam, &g_igiSelectedUnits, igi_346fd8, igi_346fda, (action == 3) ? 1 : 0);
        }
        IgiEvnt_SetMode(0);
        break;

    case 4:
        if (g_igiSelectedUnit) {
            hud::confirm(igi_346fd8, igi_346fda, true);
            PlayUnitSoundSet(&g_igiSelectedUnit->type->orderSounds, (int)g_igiSelectedUnit->id);
            if (igi_346fdc) {
                provisional_Orders_c_routine_at_0xd2e90(
                    g_viewTeam, &g_igiSelectedUnits, igi_346fdc->id, AttackModeFromIgiMode(g_igiActionMode));
            } else if (igi_346fe0) {
                provisional_Orders_c_routine_at_0xd3050(
                    g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id, AttackModeFromIgiMode(g_igiActionMode));
            } else {
                provisional_Orders_c_routine_at_0xd2440(
                    g_viewTeam, &g_igiSelectedUnits, igi_346fd8, igi_346fda, AttackModeFromIgiMode(g_igiActionMode));
            }
        }
        IgiEvnt_SetMode(0);
        break;

    case 6:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3149, g_igiEvntAssertFileLine3149, g_igiEvntAssertCondLine3149, "igi_nfo.firstunit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd1ef0(
            g_viewTeam, &g_igiSelectedUnits, igi_346fd8, igi_346fda, 0);
        IgiEvnt_SetMode(0);
        break;

    case 7:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3162, g_igiEvntAssertFileLine3162, g_igiEvntAssertCondLine3162, "igi_nfo.firstunit");
        if (!igi_346fdc)
            DR_ASSERT_AT(3163, g_igiEvntAssertFileLine3163, g_igiEvntAssertCondLine3163, "igi_nfo.event.unit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd4450(g_viewTeam, &g_igiSelectedUnits, igi_346fdc->id);
        break;

    case 8:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3175, g_igiEvntAssertFileLine3175, g_igiEvntAssertCondLine3175, "igi_nfo.firstunit");
        if (!igi_346fdc)
            DR_ASSERT_AT(3176, g_igiEvntAssertFileLine3176, g_igiEvntAssertCondLine3176, "igi_nfo.event.unit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        Orders_QueueDisembark(g_viewTeam, igi_346fdc->id, (igi_346fcc & 4) == 0 ? 1 : 0);
        break;

    case 9:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3188, g_igiEvntAssertFileLine3188, g_igiEvntAssertCondLine3188, "igi_nfo.firstunit");
        if (!igi_346fe0)
            DR_ASSERT_AT(3189, g_igiEvntAssertFileLine3189, g_igiEvntAssertCondLine3189, "igi_nfo.event.build");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd4610(g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id);
        break;

    case 10:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3201, g_igiEvntAssertFileLine3201, g_igiEvntAssertCondLine3201, "igi_nfo.firstunit");
        if (!igi_346fdc)
            DR_ASSERT_AT(3202, g_igiEvntAssertFileLine3202, g_igiEvntAssertCondLine3202, "igi_nfo.event.unit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd2cd0(g_viewTeam, &g_igiSelectedUnits, igi_346fdc->id);
        IgiEvnt_SetMode(0);
        break;

    case 11:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3215, g_igiEvntAssertFileLine3215, g_igiEvntAssertCondLine3215, "igi_nfo.firstunit");
        if (!igi_346fe0)
            DR_ASSERT_AT(3216, g_igiEvntAssertFileLine3216, g_igiEvntAssertCondLine3216, "igi_nfo.event.build");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd5330(g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id);
        IgiEvnt_SetMode(0);
        break;

    case 12:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3229, g_igiEvntAssertFileLine3229, g_igiEvntAssertCondLine3229, "igi_nfo.firstunit");
        if (!igi_346fe0)
            DR_ASSERT_AT(3230, g_igiEvntAssertFileLine3230, g_igiEvntAssertCondLine3230, "igi_nfo.event.build");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd54f0(g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id);
        IgiEvnt_SetMode(0);
        break;

    case 13:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3243, g_igiEvntAssertFileLine3243, g_igiEvntAssertCondLine3243, "igi_nfo.firstunit");
        if (!igi_346fe0)
            DR_ASSERT_AT(3244, g_igiEvntAssertFileLine3244, g_igiEvntAssertCondLine3244, "igi_nfo.event.build");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd56b0(g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id);
        IgiEvnt_SetMode(0);
        break;

    case 14:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3257, g_igiEvntAssertFileLine3257, g_igiEvntAssertCondLine3257, "igi_nfo.firstunit");
        if (!igi_346fdc)
            DR_ASSERT_AT(3258, g_igiEvntAssertFileLine3258, g_igiEvntAssertCondLine3258, "igi_nfo.event.unit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd3920(
            g_viewTeam, &g_igiSelectedUnits, igi_346fdc->type->typeId, igi_346fdc->teamIndex);
        IgiEvnt_SetMode(0);
        break;

    case 15:
        {
            if (!g_igiSelectedUnit)
                DR_ASSERT_AT(3275, g_igiEvntAssertFileLine3275, g_igiEvntAssertCondLine3275, "igi_nfo.firstunit");
            Overlay *ovl = Ovl_FindAtPoint(igi_346fd8 * 24, igi_346fda * 24);
            if (ovl) {
                PlayUnitOrderSound(g_igiSelectedUnit);
                provisional_Orders_c_routine_at_0xd3ae0(g_viewTeam, &g_igiSelectedUnits, ovl->typeIndex);
            }
            IgiEvnt_SetMode(0);
        }
        break;

    case 17:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3299, g_igiEvntAssertFileLine3299, g_igiEvntAssertCondLine3299, "igi_nfo.firstunit");
        if (!igi_346fe0)
            DR_ASSERT_AT(3300, g_igiEvntAssertFileLine3300, g_igiEvntAssertCondLine3300, "igi_nfo.event.build");
        PlayUnitOrderSound(g_igiSelectedUnit);
        Orders_EnqueueCommand51(g_viewTeam, g_igiSelectedUnit->id, igi_346fe0->id, 0, 0);
        IgiEvnt_SetMode(0);
        break;

    case 18:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3313, g_igiEvntAssertFileLine3313, g_igiEvntAssertCondLine3313, "igi_nfo.firstunit");
        if (!igi_346fe0)
            DR_ASSERT_AT(3314, g_igiEvntAssertFileLine3314, g_igiEvntAssertCondLine3314, "igi_nfo.event.build");
        PlayUnitOrderSound(g_igiSelectedUnit);
        Orders_EnqueueCommand51(g_viewTeam, g_igiSelectedUnit->id, igi_346fe0->id, 1, 0);
        break;

    case 19:
    case 20:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3366, g_igiEvntAssertFileLine3366, g_igiEvntAssertCondLine3366, "igi_nfo.firstunit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd5870(g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id);
        break;

    case 21:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3378, g_igiEvntAssertFileLine3378, g_igiEvntAssertCondLine3378, "igi_nfo.firstunit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd5a30(g_viewTeam, &g_igiSelectedUnits, igi_346fe0->id);
        break;

    case 22:
    case 23:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3390, g_igiEvntAssertFileLine3390, g_igiEvntAssertCondLine3390, "igi_nfo.firstunit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd2e90(g_viewTeam, &g_igiSelectedUnits, igi_346fdc->id, 0);
        break;

    case 24:
        {
            IgiBuildingWithPrimary *b = igi_346fe0;
            if (!b)
                DR_ASSERT_AT(3404, g_igiEvntAssertFileLine3404, g_igiEvntAssertCondLine3404, "b");
            if (!g_igiSelectedUnit)
                DR_ASSERT_AT(3405, g_igiEvntAssertFileLine3405, g_igiEvntAssertCondLine3405, "igi_nfo.firstunit");
            PlayUnitOrderSound(g_igiSelectedUnit);
            int dx = SignedField4(b->type->entryOffsetPacked, 0);
            int dy = SignedField4(b->type->entryOffsetPacked, 4);
            provisional_Orders_c_routine_at_0xd5f50(
                g_viewTeam, &g_igiSelectedUnits, b->type->typeId, b->tileX + dx, b->tileY + dy);
        }
        break;

    case 25:
        if (!g_igiSelectedUnit)
            DR_ASSERT_AT(3422, g_igiEvntAssertFileLine3422, g_igiEvntAssertCondLine3422, "igi_nfo.firstunit");
        PlayUnitOrderSound(g_igiSelectedUnit);
        provisional_Orders_c_routine_at_0xd2e90(
            g_viewTeam, &g_igiSelectedUnits, igi_346fdc->id, AttackModeFromIgiMode(g_igiActionMode));
        break;

    case 26:
        if (!igi_346fdc)
            DR_ASSERT_AT(3437, g_igiEvntAssertFileLine3437, g_igiEvntAssertCondLine3437, "igi_nfo.event.unit");
        if ((int)igi_346fdc->teamIndex != g_viewTeam)
            DR_ASSERT_AT(3438, g_igiEvntAssertFileLine3438, g_igiEvntAssertCondLine3438, "igi_nfo.event.unit->team == myteam");
        switch (g_igiActionMode) {
        case 6: case 7: case 8: case 9:
        case 11: case 12: case 13: case 14: case 15:
            IgiEvnt_SetMode(0);
            break;
        default:
            break;
        }
        if ((igi_346fcc & 8) && (igi_346fcc & 4)) {
            IgiEvnt_SelectUnitsInBox(0, 0, g_mapWidth - 1, g_mapHeight - 1, igi_346fdc->type);
        } else if ((igi_346fcc & 8) || (!igi_346fcc && hud::doubleClick(igi_346fdc->id))) {
            IgiEvnt_SelectUnitsInBox(g_mapViewTileX, g_mapViewTileY,
                g_mapViewTileX + BattleTilesX() - 1, g_mapViewTileY + BattleTiles() - 1, igi_346fdc->type);
        } else if (igi_346fcc & 3) {
            IgiUnit *u = igi_346fdc;
            if (!u)
                DR_ASSERT_AT(413, g_igiEvntAssertFileLine413, g_igiEvntAssertCondLine413, "u");
            if (UnitList_FindById(&g_igiSelectedUnits, u->id)) {
                if (!u)
                    DR_ASSERT_AT(400, g_igiEvntAssertFileLine400, g_igiEvntAssertCondLine400, "u");
                provisional_UnitList_RemoveId(&g_igiSelectedUnits, u->id);
                g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            } else {
                if (!u)
                    DR_ASSERT_AT(355, g_igiEvntAssertFileLine355, g_igiAssertCondInsertSelectedUnit, "u");
                provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
                g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            }
        } else {
            UnitList_Reset(&g_igiSelectedUnits);
            g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            IgiUnit *u = igi_346fdc;
            if (!u)
                DR_ASSERT_AT(355, g_igiEvntAssertFileLine355, g_igiAssertCondInsertSelectedUnit, "u");
            provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
            g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            if (UnitList_GetCount(&g_igiSelectedUnits) == 1 &&
                (g_igiSelectedUnit->type->flags & 0x100)) {
                IgiEvnt_SetMfdMode(1);
            }
            if (g_igiSelectedUnit) {
                PlayUnitSoundSet(&g_igiSelectedUnit->type->selectSounds, (int)g_igiSelectedUnit->id);
            }
        }
        provisional_Buildid_064040(&g_igiSelectedBuildingId);
        g_igiSelectedBuilding = 0;
        break;

    case 27:
        if (igi_346fe0 && igi_346fe0->team == g_viewTeam) {
            if (igi_346fe0->state == 2 || igi_346fe0->state == 7) {
                Orders_EnqueueBuildingAltAction(g_viewTeam, igi_346fe0->id);
            } else {
                Orders_EnqueueBuildingAction(g_viewTeam, igi_346fe0->id);
            }
        }
        break;

    case 28:
        if (igi_346fe0 && igi_346fe0->team == g_viewTeam) {
            Orders_QueueBuildingCancelOrToggle(g_viewTeam, igi_346fe0->id);
        }
        break;

    case 29:
        if (igi_346fe0 && igi_346fe0->team == g_viewTeam) {
            Orders_QueueBuildingRepair(g_viewTeam, igi_346fe0->id);
        }
        break;

    case 30:
        {
            if (!g_igiSelectedUnit)
                DR_ASSERT_AT(3524, g_igiEvntAssertFileLine3524, g_igiEvntAssertCondLine3524, "igi_nfo.firstunit");
            if ((g_igiSelectedUnit->type->flags & 0x100) ||
                Unit_HasBuildingPackage(g_igiSelectedUnit)) {
                IgiBuildingType *btype = &g_gridBuildingTypes[g_igiSelectedBuildingIndex];
                int bw = SignedField4(btype->footprintPacked, 16);
                int bh = SignedField4(btype->footprintPacked, 20);
                int placeX = (int)igi_346fd8 - (bw / 2) + 1;
                int placeY = (int)igi_346fda - (bh / 2) + 1;
                if (Build_CanPlaceBuilding(g_igiSelectedUnit, btype, placeX, placeY, 0)) {
                    PlayUnitOrderSound(g_igiSelectedUnit);
                    int hasPkg = Unit_HasBuildingPackage(g_igiSelectedUnit);
                    bw = SignedField4(btype->footprintPacked, 16);
                    bh = SignedField4(btype->footprintPacked, 20);
                    placeX = (int)igi_346fd8 - (bw / 2) + 1;
                    placeY = (int)igi_346fda - (bh / 2) + 1;
                    if (hasPkg) {
                        Orders_QueueCommand39(g_viewTeam, g_igiSelectedUnit->id, placeX, placeY);
                    } else {
                        Orders_QueueConstructBuilding(
                            g_viewTeam, g_igiSelectedUnit->id, g_igiSelectedBuildingIndex, placeX, placeY);
                    }
                    UnitList_Reset(&g_igiSelectedUnits);
                    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
                    IgiEvnt_SetMode(0);
                } else {
                    Effect_PlayAt(g_msgCantBuildThere, igi_346fd8, igi_346fda);
                }
            }
        }
        break;

    case 31:
        if (!g_igiSelectedBuilding)
            DR_ASSERT_AT(3583, g_igiEvntAssertFileLine3583, g_igiEvntAssertCondLine3583, "igi_nfo.sbuild");
        Orders_QueueTeleport(g_viewTeam, g_igiSelectedBuilding->id, igi_346fd8, igi_346fda);
        break;

    case 33:
        if (!igi_346fe0)
            DR_ASSERT_AT(3594, g_igiEvntAssertFileLine3594, g_igiEvntAssertCondLine3594, "igi_nfo.event.build");
        Orders_QueueDisembarkBuilding(g_viewTeam, igi_346fe0->id, (igi_346fcc & 4) == 0 ? 1 : 0);
        break;

    case 34:
        if (!g_igiSelectedBuilding)
            DR_ASSERT_AT(3605, g_igiEvntAssertFileLine3605, g_igiEvntAssertCondLine3605, "igi_nfo.sbuild");
        if (UnitId_IsValid(&g_igiSelectedBuilding->teamUnits[g_viewTeam])) {
            IgiUnit *u = (IgiUnit *)UnitId_GetUnit(&g_igiSelectedBuilding->teamUnits[g_viewTeam]);
            PlayUnitOrderSound(u);
            unsigned long uid = UnitId_GetId(&g_igiSelectedBuilding->teamUnits[g_viewTeam]);
            Orders_EnqueueCommand51(g_viewTeam, uid, g_igiSelectedBuilding->id, 4, 0);
        }
        break;

    case 35:
        if (!g_igiSelectedBuilding)
            DR_ASSERT_AT(3622, g_igiEvntAssertFileLine3622, g_igiEvntAssertCondLine3622, "igi_nfo.sbuild");
        Orders_EnqueueCommand51(g_viewTeam, 0, g_igiSelectedBuilding->id, 5, 0);
        break;

    case 36:
        {
            if (!igi_346fe0)
                DR_ASSERT_AT(3631, g_igiEvntAssertFileLine3631, g_igiEvntAssertCondLine3631, "igi_nfo.event.build");
            IgiBuildingWithPrimary *b = igi_346fe0;
            if (g_apEnabledFlag) {
                Ap_AssignPrimaryBuilding(b, 1, 0);
            } else {
                IgiDisp_RefreshPrimaryBuilding(g_viewTeam, b->type->category);
                b->primaryFlag = 1;
            }
            Effect_PlayAt(g_msgPrimSel, b->tileX, b->tileY);
            if (g_apEnabledFlag) {
                BuildQueue_StartNextConstructOrder(b);
            }
        }
        break;

    case 37:
        {
            if (!igi_346fe0)
                DR_ASSERT_AT(3639, g_igiEvntAssertFileLine3639, g_igiEvntAssertCondLine3639, "igi_nfo.event.build");
            int selectedAny = 0;
            IgiBuildingWithPrimary *b = igi_346fe0;
            if (!b) {
                DR_ASSERT_FILE_AT(
                    644,
                    g_igiEvntAssertFileLine644,
                    "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                    g_igiAssertCondSelectBuilding,
                    "b");
            }
            provisional_Buildid_064040(&g_igiSelectedBuildingId);
            g_igiSelectedBuilding = 0;
            UnitList_Reset(&g_igiSelectedUnits);
            g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            for (int i = 0; i < BUILDING_MAX_ATTACHED_UNITS; ++i) {
                IgiUnit *u = (IgiUnit *)UnitId_GetUnit(&b->attachedUnits[i]);
                if (u) {
                    provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
                    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
                    selectedAny = 1;
                }
            }
            if (selectedAny) {
                UnitList_PurgeInvalidForTeam(&g_igiSelectedUnits, g_viewTeam);
                g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
                Igievnt_UpdateSelectionState();
                if (g_igiSelectedUnit) {
                    PlayUnitSoundSet(&g_igiSelectedUnit->type->selectSounds, (int)g_igiSelectedUnit->id);
                }
            } else {
                provisional_sub_64070(&g_igiSelectedBuildingId, b);
                g_igiSelectedBuilding = (IgiBuildingWithPrimary *)BuildId_Get(&g_igiSelectedBuildingId);
            }
            IgiEvnt_SetMode(0);
        }
        break;

    case 38:
        if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
            Orders_QueueCommand40(g_viewTeam, g_igiSelectedBuilding->id, igi_346fd8, igi_346fda);
        }
        IgiEvnt_SetMode(0);
        break;

    case 39:
        if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
            Orders_QueueSetClusterDest(g_viewTeam, g_igiSelectedBuilding->id, igi_346fd8, igi_346fda);
        }
        IgiEvnt_SetMode(0);
        break;

    case 41:
        {
            int x, y;
            if (igi_346fe0) {
                int dx = SignedField4(igi_346fe0->type->entryOffsetPacked, 0);
                int dy = SignedField4(igi_346fe0->type->entryOffsetPacked, 4);
                x = igi_346fe0->tileX + dx;
                y = igi_346fe0->tileY + dy;
            } else {
                x = igi_346fd8;
                y = igi_346fda;
            }
            if (!g_igiTrailCreateFlag && g_igiSelectedTrail &&
                !provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
                Trail_AppendCopy(&g_igiPendingTrail, g_igiSelectedTrail);
                g_igiSelectedWaypoint = provisional_Trail_GetTail(&g_igiPendingTrail, 0, 0, 0, 0);
            }
            if (!provisional_Trail_c_routine_at_0x56f40(&g_igiPendingTrail, x & 0xffff, y & 0xffff)) {
                g_igiSelectedWaypoint = Trail_InsertWaypoint(
                    &g_igiPendingTrail, g_igiSelectedWaypoint, 0, x, y, 0);
            }
        }
        break;

    case 42:
        {
            int x = igi_346fd8;
            int y = igi_346fda;
            if (g_igiSelectedTrail &&
                !provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
                Trail_AppendCopy(&g_igiPendingTrail, g_igiSelectedTrail);
                g_igiSelectedWaypoint = provisional_Trail_GetTail(&g_igiPendingTrail, 0, 0, 0, 0);
            }
            if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0) &&
                !provisional_Trail_c_routine_at_0x56f40(&g_igiPendingTrail, x, y)) {
                g_igiSelectedWaypoint = Trail_InsertWaypoint(
                    &g_igiPendingTrail, g_igiSelectedWaypoint, 1, x, y, 0);
            }
        }
        break;

    case 45:
        Orders_QueueBackspaceShift(g_viewTeam, 1, igi_346fd8, igi_346fda);
        IgiEvnt_SetMode(0);
        break;

    case 40:
    case 43:
    default:
        break;
    }
}
