#include "battle_layout.h"
#include "save_orders.h"
#include "production_queue.h"
#include "team_data.h"
#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb55c0, 0xb6905) (4933 bytes).
// Igievnt.c build-list zone callback (symbol: @IgiEvnt_OnBuildListZone@4).
// Handles draw (event 0), poll/tab-sync/drag-scroll (event 1), and mouse input
// (event 2: right-drag scroll, left-click unit/building/infiltrated build,
// right-click pause/cancel/deselect) for zone 0x2c.
// Compiler profile: vc42-squad.

#include <stddef.h>
#include <stdlib.h>

#include "igizone.h"
#include "retail_strings.h"

#include "slist.h"

struct IgiBuildUnitType {
    int index;                             // +0x00
    char name[64];                         // +0x04
#ifdef DR_PORT_LP64
    unsigned char unknown44[440 - 68];
    unsigned short cost;                   // LP64: 440
    unsigned char unknown1aa[3316 - 442];
    unsigned int flags;                    // LP64: 3316
    unsigned char unknownce8[3512 - 3320];
    int buildCategory;                     // LP64: 3512 (tfunit_91030.cpp isDecoy)
    unsigned char unknownd9c[4066 - 3516];
    unsigned short prereqId;               // LP64: 4066
    unsigned char unknownfa4[4104 - 4068];
#else
    unsigned char unknown44[0x1a8 - 0x44];
    unsigned short cost;                   // +0x1a8
    unsigned char unknown1aa[0xce4 - 0x1aa];
    unsigned int flags;                    // +0xce4 (bit 0x100 = construction rig)
    unsigned char unknownce8[0xd98 - 0xce8];
    int buildCategory;                     // +0xd98 (1 = special/advanced tab)
    unsigned char unknownd9c[0xfa2 - 0xd9c];
    unsigned short prereqId;               // +0xfa2
    unsigned char unknownfa4[0xfc8 - 0xfa4];
#endif
};

struct IgiUnit {
    IgiBuildUnitType *type;                // +0x00
    int id;                                // +0x04 (LP64: 8)
#ifdef DR_PORT_LP64
    unsigned char unknown08[368 - 12];
#else
    unsigned char unknown08[0x11c - 0x08];
#endif
    int state;                             // +0x11c (4 = busy/infiltrating)
};

struct IgiBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[176];
    char name[64];                         // LP64: 176
    unsigned char unknownc8[388 - 240];
    int cost;                              // LP64: 388
    unsigned char unknown14c[632 - 392];
    unsigned short prereqId;               // LP64: 632
    unsigned char unknown23a[696 - 634];
    int producerCategory;                  // LP64: 696
    unsigned char unknown27c[736 - 700];
    void *isSpecial;                       // LP64: 736 (BuildingType::original)
    void *isHidden;                        // LP64: 744 (BuildingType::upgradesFrom)
    unsigned char unknown2a0[816 - 752];
#else
    unsigned char unknown00[0x88];
    char name[64];                         // +0x88
    unsigned char unknownc8[0x148 - 0xc8];
    int cost;                              // +0x148
    unsigned char unknown14c[0x238 - 0x14c];
    unsigned short prereqId;               // +0x238
    unsigned char unknown23a[0x278 - 0x23a];
    int producerCategory;                  // +0x278 (1 = building, 3 = unit)
    unsigned char unknown27c[0x298 - 0x27c];
    int isSpecial;                         // +0x298
    int isHidden;                          // +0x29c
    unsigned char unknown2a0[0x2cc - 0x2a0];
#endif
};

struct IgiUnitId {
#ifdef DR_PORT_LP64
    void *ptr;
    int id;
    int pad;
#else
    int low;
    int high;
#endif
};

struct IgiBuilding {
    IgiBuildingType *type;                 // +0x00
#ifdef DR_PORT_LP64
    unsigned char unknown04[128 - 8];
    IgiBuildUnitType *producingUnitType;   // LP64: 128
    unsigned char unknown44[144 - 136];
    int id;                                // LP64: 144
    unsigned char pad148[4];
    int team;                              // LP64: 152
    int buildState;                        // LP64: 156
    unsigned char unknown58[4];
    int buildProgress;                     // LP64: 164
    unsigned char unknown60[184 - 168];
    int posX;                              // LP64: 184
    int posY;                              // LP64: 188
    unsigned char unknown78[232 - 192];
    IgiUnitId infiltrators[8];             // LP64: 232 (8 * 16 = 128 -> 360)
    unsigned char unknownd8[1160 - 360];
    unsigned char busyFlag;                // LP64: 1160
#else
    unsigned char unknown04[0x40 - 0x04];
    IgiBuildUnitType *producingUnitType;   // +0x40
    unsigned char unknown44[0x4c - 0x44];
    int id;                                // +0x4c
    int team;                              // +0x50
    int buildState;                        // +0x54 (6 = constructing unit)
    unsigned char unknown58[0x5c - 0x58];
    int buildProgress;                     // +0x5c
    unsigned char unknown60[0x70 - 0x60];
    int posX;                              // +0x70
    int posY;                              // +0x74
    unsigned char unknown78[0x98 - 0x78];
    IgiUnitId infiltrators[8];             // +0x98 (stride 8)
    unsigned char unknownd8[0x28c - 0xd8];
    unsigned char busyFlag;                // +0x28c
#endif
};

struct IgiBuildRef {
#ifdef DR_PORT_LP64
    void *ptr;
    int id;
    int pad;
#else
    int type;                              // +0x00
    int id;                                // +0x04
#endif
};

struct IgiGllList {
#ifdef DR_PORT_LP64
    unsigned char unknown00[24];
#else
    unsigned char unknown00[0x0c];
#endif
    int current;                           // +0x0c (LP64: 24 = count)
    int minIndex;                          // +0x10 (LP64: 28 = pos)
};

struct IgiTeamFundsEntry {
    int funds;                             // +0x00
    unsigned char pad[0x274 - 4];
};

DR_I386_SIZE_CHECK(CheckUnitTypeSize, sizeof(IgiBuildUnitType) == 0xfc8);
DR_I386_SIZE_CHECK(CheckBuildingTypeSize, sizeof(IgiBuildingType) == 0x2cc);
DR_I386_SIZE_CHECK(CheckTeamFundsStride, sizeof(IgiTeamFundsEntry) == 0x274);

extern "C" {
extern Zone zones[];                                                // RVA 0x343dac
extern int g_gridBuildingTypeCount;                                 // RVA 0x31791c
extern IgiBuildingType *g_gridBuildingTypes;                        // RVA 0x31793c
extern void *g_igiInsufficientFundsEffect;                          // RVA 0x31833c
extern void *g_msgUnitBuild;                                        // RVA 0x318340
extern void *g_igiCantSelfDestructEffect;                           // RVA 0x318450
extern int g_igiOrderMode;                                        // RVA 0x343ce0
extern int g_igiActionMode;                                         // RVA 0x343ce4
extern int g_igiMapDragMode;                                        // RVA 0x343ce8
extern int g_igiListDragMode;                                       // RVA 0x343cec
extern unsigned short g_igiDragAnchorX;                             // RVA 0x343cf0
extern unsigned short g_igiDragAnchorY;                             // RVA 0x343cf2
extern unsigned char g_igiDragActive;                               // RVA 0x343cf4
extern unsigned char g_igiSelectedUnits[];                          // RVA 0x343cfc
extern IgiUnit *g_igiSelectedUnit;                              // RVA 0x343d80
extern IgiBuilding *g_igiSelectedBuilding;                          // RVA 0x343d84
extern unsigned char g_igiSelectedBuildingId[];                     // RVA 0x343d88
extern unsigned char g_igiBuildHighlightPending;                    // RVA 0x343d92
extern int g_igiPollMouseX;                                         // RVA 0x346fac
extern int g_igiPollMouseY;                                         // RVA 0x346fb0
extern int g_igiInputMouseX;                                        // RVA 0x346fb8
extern int g_igiInputMouseY;                                        // RVA 0x346fbc
extern int g_igiInputEventType;                                     // RVA 0x346fc0
extern int igi_346fcc;                                              // RVA 0x346fcc (modifier flags)
extern int g_igiActiveBuildTab;                                     // RVA 0x347144
extern unsigned short g_igiSelectedBuildingIndex;                   // RVA 0x347148
extern Slist *g_igiBuildListBoxes[4];                               // RVA 0x34714c
extern unsigned char igi_34715c;                                    // RVA 0x34715c
IgiBuilding *igi_347160 = {};                                     // RVA 0x347160
extern int igi_347164;                                              // RVA 0x347164
extern void *g_igiSelectedWaypoint;                                 // RVA 0x347278
extern int g_viewTeam;                                              // RVA 0x34d664
extern unsigned char g_apEnabledFlag;                               // RVA 0x34f161

extern const char g_assertFileIgievntLine6257[];                    // RVA 0x1f9c54
extern const char g_assertFileIgievntLine6258[];                    // RVA 0x1f9c90
extern const char g_assertExprIgiFirstUnit[];                       // RVA 0x1f9c40
extern const char g_assertExprIndexLeBuildMaxTypes[];               // RVA 0x1f9c78

int __fastcall UnitId_IsValid(IgiUnitId *unitId);                   // RVA 0x260a0
IgiUnit *__fastcall UnitId_GetUnit(IgiUnitId *unitId);              // RVA 0x26100
void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall IgiDisp_MarkPanelsDirty(void);                      // RVA 0x287e0
void __fastcall IgiZone_Invalidate(int zoneId);                     // RVA 0x28e80
void __fastcall Igidisp_DrawZone(int zoneId);                       // RVA 0x2cb50
void __fastcall Ap_GetUnitQueueStatus(IgiBuilding *building, int unitTypeIndex,
                                      int *outQueued, int *outPaused); // RVA 0x368a0
int __fastcall Ap_HasPendingEntryWork(int unitTypeIndex);           // RVA 0x37380
IgiBuilding *__fastcall provisional_sub_37600(int team, int unitTypeIndex); // RVA 0x37600
IgiGllList *__fastcall ActionPoint_GetEntryValue(int team, int unitTypeIndex); // RVA 0x37710
int __fastcall UnitList_GetCount(void *list);                       // RVA 0x53e10
void __fastcall UnitList_Reset(void *list);                         // RVA 0x540d0
IgiUnit *__fastcall UnitList_GetFirst(void *list);                  // RVA 0x54250
void __fastcall Gamemsg_Play(void *msgId);                          // RVA 0x63940
void __fastcall Effect_PlayAt(void *effectId, int x, int y);        // RVA 0x639c0
void __fastcall provisional_Buildid_064040(void *buildId);          // RVA 0x64040
IgiBuilding *__fastcall BuildId_Get(IgiBuildRef *ref);              // RVA 0x64160
void __fastcall IgiZone_DispatchEvent(int zoneId, int state);       // RVA 0x66960
void __fastcall IgiZone_SetStatus(int zoneId, int enabled);         // RVA 0x66ad0
IgiBuildRef *__fastcall GLL_GetCurrentReference(IgiGllList *list);  // RVA 0x6ab30
void __fastcall provisional_sub_6ac30(IgiGllList *list);            // RVA 0x6ac30
void __fastcall provisional_sub_6ae90(IgiGllList *list);            // RVA 0x6ae90
IgiBuildUnitType *__fastcall Units_GetUnitType(int index);          // RVA 0x73680
int __fastcall Units_UnitTypeCount(void);                           // RVA 0x736c0
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2); // RVA 0x85f60
void __fastcall Mouse_SetPosition(int x, int y);                    // RVA 0x85fe0
void __fastcall Mouse_ShowCursor(void);                             // RVA 0x86d70
void __fastcall Mouse_HideCursor(void);                             // RVA 0x86d90
int __fastcall Unit_GetBuildPrereqStatus(unsigned short prereqId, IgiUnit *unit); // RVA 0xac6d0
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);          // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void);      // RVA 0xaca30
void __fastcall IgiEvnt_SetMode(int mode);                          // RVA 0xade00
void __fastcall IgiEvnt_SetMfdMode(int mode);                       // RVA 0xae2f0
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team); // RVA 0xc22d0
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team); // RVA 0xc23b0
unsigned char __fastcall Building_CanProduceUnitType(unsigned short producerPrereqId,
                                                     unsigned short targetPrereqId,
                                                     int team);     // RVA 0xc3040
int __fastcall Build_IsAvailable(IgiBuilding *building);            // RVA 0xc3900
IgiBuilding *__fastcall Build_FindProducerBuilding(int team, unsigned short prereqId); // RVA 0xc9b40
void __fastcall BuildTeamIterator_Start(void *, int, int);
IgiBuilding *__fastcall BuildTeamIterator_Next(void *);
unsigned char __fastcall Build_GetStatusFlag(IgiBuilding *building); // RVA 0xcc530
void __fastcall Orders_QueueConstructUnit(int team, int unitTypeIndex, IgiBuilding *building); // RVA 0xd4310
void __fastcall Orders_QueueBuildingPauseBuild(int team, int buildingId);  // RVA 0xd48d0
void __fastcall Orders_QueueBuildingResumeBuild(int team, int buildingId); // RVA 0xd4950
void __fastcall Orders_QueueBuildingCancelBuild(int team, int buildingId); // RVA 0xd49d0
void __fastcall Orders_EnqueueCommand51(int team, int unitId, int buildingId,
                                        int orderSubtype, int prereqId); // RVA 0xd5290
}

using NativeSave::ProductionEdit;

static void editQueue(ProductionEdit action, IgiBuilding *building, int type) {
    NativeSave::editProduction(action, type, building ? building->id : -1);
}

static inline void SetActiveBuildTabInline(int tab)
{
    g_igiActiveBuildTab = tab;
    IgiZone_DispatchEvent(0x2c, 1);
    IgiZone_SetStatus(0x2b, 1);
    IgiZone_SetStatus(0x2a, 1);
    if (g_igiActiveBuildTab >= 2 && g_igiActiveBuildTab <= 3) {
        IgiZone_SetStatus(0x2b, 0);
        IgiZone_SetStatus(0x2a, 0);
    }

    switch (g_igiActiveBuildTab) {
    case 0: {
        Slist *list = g_igiBuildListBoxes[0];
        int savedScrollY = list->scrollY;
        Slist_Clear(list);
        int count = Units_UnitTypeCount();
        for (int i = 0; i < count; ++i) {
            IgiBuildUnitType *unitType = Units_GetUnitType(i);
            if (Prereq_IsAvailable(unitType->prereqId, g_viewTeam)) {
                if ((igi_34715c && unitType->buildCategory == 1) ||
                    (!igi_34715c && unitType->buildCategory != 1)) {
                    Slist_AddItem(list, -4, unitType->name, unitType, i, 64);
                }
            }
        }
        Slist_Scroll(list, 0, savedScrollY);
        break;
    }
    case 1: {
        Slist *list = g_igiBuildListBoxes[1];
        int savedScrollY = list->scrollY;
        Slist_Clear(list);
        for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
            if (Prereq_IsAvailable(g_gridBuildingTypes[i].prereqId, g_viewTeam)) {
                if (!g_gridBuildingTypes[i].isHidden) {
                    if ((igi_34715c && g_gridBuildingTypes[i].isSpecial) ||
                        (!igi_34715c && !g_gridBuildingTypes[i].isSpecial)) {
                        Slist_AddItem(list, -4, g_gridBuildingTypes[i].name,
                                      &g_gridBuildingTypes[i], i, 64);
                    }
                }
            }
        }
        Slist_Scroll(list, 0, savedScrollY);
        break;
    }
    case 2:
        IgiBuild_RefreshInfiltratedUnitList();
        break;
    case 3:
        IgiBuild_RefreshInfiltratedBuildingList();
        break;
    }

    IgiZone_Invalidate(0x2c);
    IgiDisp_MarkPanelsDirty();
}

static inline IgiBuilding *GetFriendlySelectedBuilding(void)
{
    if (g_igiSelectedBuilding != NULL && g_igiSelectedBuilding->team == g_viewTeam) {
        return g_igiSelectedBuilding;
    }
    return NULL;
}

static void cancelOne(int index, IgiBuildUnitType *type) {
    auto selected = GetFriendlySelectedBuilding();
    if (g_igiSelectedBuilding && !selected) return;
    bool acceptsUnbound = !selected || !g_apEnabledFlag ||
                          provisional_sub_37600(g_viewTeam, index) == selected;
    for (int i = g_provisional_lineCount - 1; i >= 0; --i) {
        auto entry = g_buildQueueEntries[i];
        if (entry.unitTypeIndex == index &&
            (!selected || entry.buildingId == selected->id || (entry.buildingId == -1 && acceptsUnbound))) {
            NativeSave::editProduction(ProductionEdit::RemoveAt, i, -1);
            return;
        }
    }
    unsigned iter[16];
    BuildTeamIterator_Start(iter, g_viewTeam, 0);
    while (auto b = BuildTeamIterator_Next(iter)) {
        if ((!selected || selected == b) && b->buildState == 6 && b->producingUnitType == type) {
            Orders_QueueBuildingCancelBuild(g_viewTeam, b->id);
            return;
        }
    }
}

extern "C" void __fastcall IgiEvnt_OnBuildListZone(int eventCode)
{
    if (eventCode == 0) {
        IgiZone_Invalidate(0x2c);
        Igidisp_DrawZone(0x2c);
        return;
    }

    if (eventCode == 1) {
        if (UnitList_GetCount(g_igiSelectedUnits) == 1 &&
            (g_igiSelectedUnit->type->flags & 0x100)) {
            if (g_igiActiveBuildTab != 1) {
                SetActiveBuildTabInline(1);
            }
        } else if (g_igiSelectedBuilding != NULL &&
                   g_igiSelectedBuilding->team != g_viewTeam &&
                   UnitId_IsValid(&g_igiSelectedBuilding->infiltrators[g_viewTeam])) {
            int targetTab;
            int category = g_igiSelectedBuilding->type->producerCategory;
            if (category == 1) {
                targetTab = 3;
            } else if (category == 3) {
                targetTab = 2;
            } else {
                targetTab = 0;
            }
            if (g_igiActiveBuildTab != targetTab || igi_347160 != g_igiSelectedBuilding) {
                igi_347160 = g_igiSelectedBuilding;
                SetActiveBuildTabInline(targetTab);
            }
        } else {
            if (g_igiActiveBuildTab != 0) {
                SetActiveBuildTabInline(0);
            }
        }

        if (g_igiListDragMode == 1) {
            if (g_igiDragActive) {
                Slist_Scroll(g_igiBuildListBoxes[g_igiActiveBuildTab], 0,
                             g_igiPollMouseY - 0xbd);
                Mouse_SetPosition(battleLayout.extra() + 0x220, 0xbd);
            } else if (abs(g_igiPollMouseX - g_igiDragAnchorX) > 3 ||
                       abs(g_igiPollMouseY - g_igiDragAnchorY) > 3) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_SetPosition(battleLayout.extra() + 0x220, 0xbd);
                Mouse_HideCursor();
                g_igiDragActive = 1;
            }
        }
        return;
    }

    if (eventCode != 2) {
        return;
    }

    switch (g_igiInputEventType) {
    case 0x20:
        if (!g_igiMapDragMode && !g_igiListDragMode) {
            Mouse_SetClipBounds(zones[0x2c].lx, zones[0x2c].ly,
                                zones[0x2c].rx, zones[0x2c].ry);
            g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
            g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
            g_igiListDragMode = 1;
            g_igiDragActive = 0;
        }
        break;

    case 0x40: {
        int itemIndex;
        if (Slist_GetItemAtPoint(g_igiBuildListBoxes[g_igiActiveBuildTab],
                                 g_igiInputMouseX, g_igiInputMouseY,
                                 0, 0, &itemIndex) == -1) {
            igi_347164 = -1;
        } else {
            igi_347164 = itemIndex;
        }
        break;
    }

    case 0x200:
    case 0x2000: {
        int itemIndex;
        int hit = Slist_GetItemAtPoint(g_igiBuildListBoxes[g_igiActiveBuildTab],
                                       g_igiInputMouseX, g_igiInputMouseY,
                                       0, 0, &itemIndex);
        if (hit != -1 && igi_347164 != itemIndex) {
            return;
        }

        switch (g_igiActiveBuildTab) {
        case 0: {
            if (hit == -1) {
                return;
            }
            const int batch = (igi_346fcc & 3) ? 5 : 1;
            auto wait = [&](int buildingId, int started = 0) {
                for (int i = started; i < batch; ++i)
                    NativeSave::editProduction(ProductionEdit::Add, itemIndex, buildingId);
            };

            if (g_igiSelectedBuilding != NULL && g_igiSelectedBuilding->team != g_viewTeam) {
                Gamemsg_Play(g_igiCantSelfDestructEffect);
                g_igiBuildHighlightPending = 1;
                return;
            }

            IgiBuildUnitType *unitType = Units_GetUnitType(itemIndex);
            if (!Prereq_CanBuild(unitType->prereqId, g_viewTeam)) {
                if (GetFriendlySelectedBuilding() != NULL &&
                    g_igiSelectedBuilding->buildState == 6 &&
                    g_igiSelectedBuilding->producingUnitType == unitType &&
                    Build_GetStatusFlag(g_igiSelectedBuilding)) {
                    Orders_QueueBuildingResumeBuild(g_viewTeam, g_igiSelectedBuilding->id);
                    return;
                }
                Gamemsg_Play(g_igiCantSelfDestructEffect);
                g_igiBuildHighlightPending = 1;
                return;
            }

            IgiBuilding *producer = NULL;
            if (GetFriendlySelectedBuilding() != NULL) {
                int resumedSelected = 0;
                if (g_igiSelectedBuilding->buildState == 6 &&
                    g_igiSelectedBuilding->producingUnitType == unitType &&
                    Build_GetStatusFlag(g_igiSelectedBuilding)) {
                    resumedSelected = 1;
                    Orders_QueueBuildingResumeBuild(g_viewTeam, g_igiSelectedBuilding->id);
                }

                if (!Building_CanProduceUnitType(g_igiSelectedBuilding->type->prereqId,
                                                 unitType->prereqId, g_viewTeam)) {
                    return;
                }

                int queued = 0;
                int paused = 0;
                if (g_apEnabledFlag) {
                    Ap_GetUnitQueueStatus(g_igiSelectedBuilding, unitType->index, &queued, &paused);
                }

                if (!g_igiSelectedBuilding->busyFlag && Build_IsAvailable(g_igiSelectedBuilding)) {
                    if (paused && queued > 0) {
                        editQueue(ProductionEdit::Resume, g_igiSelectedBuilding, unitType->index);
                        return;
                    }
                    producer = g_igiSelectedBuilding;
                } else {
                    if (g_apEnabledFlag) {
                        IgiBuilding *apBuilding = provisional_sub_37600(g_viewTeam, unitType->index);
                        int isPrimaryProducer =
                            (apBuilding != NULL && apBuilding->id == g_igiSelectedBuilding->id) ? 1 : 0;
                        if (paused) {
                            if (queued > 0) {
                                editQueue(ProductionEdit::Resume, g_igiSelectedBuilding, unitType->index);
                                return;
                            }
                            editQueue(ProductionEdit::Resume, g_igiSelectedBuilding, unitType->index);
                            if (!resumedSelected) {
                                wait(isPrimaryProducer ? -1 : g_igiSelectedBuilding->id);
                            }
                            return;
                        }
                        if (!resumedSelected) {
                            wait(isPrimaryProducer ? -1 : g_igiSelectedBuilding->id);
                        }
                        return;
                    }
                    wait(g_igiSelectedBuilding->id);
                    return;
                }
            } else {
                if (g_apEnabledFlag) {
                    int resumedCount = 0;
                    IgiGllList *list = ActionPoint_GetEntryValue(g_viewTeam, itemIndex);
                    if (list != NULL) {
                        provisional_sub_6ac30(list);
                        while (list->current >= list->minIndex && list->current != 0) {
                            IgiBuildRef *ref = GLL_GetCurrentReference(list);
                            IgiBuilding *b = BuildId_Get(ref);
                            if (b != NULL &&
                                b->buildState == 6 &&
                                b->producingUnitType == unitType &&
                                Build_GetStatusFlag(b)) {
                                Orders_QueueBuildingResumeBuild(g_viewTeam, ref->id);
                                resumedCount++;
                            }
                            provisional_sub_6ae90(list);
                        }
                    }

                    if (Ap_HasPendingEntryWork(unitType->index)) {
                        editQueue(ProductionEdit::Resume, NULL, unitType->index);
                        return;
                    }

                    if (resumedCount > 0) {
                        return;
                    }

                    producer = provisional_sub_37600(g_viewTeam, unitType->index);
                    if (producer != NULL && !producer->busyFlag && Build_IsAvailable(producer)) {
                        int totalQueued = 0;
                        for (int i = 0; i < Units_UnitTypeCount(); ++i) {
                            int q = 0;
                            int p = 0;
                            Ap_GetUnitQueueStatus(producer, i, &q, &p);
                            totalQueued += q;
                        }
                        if (totalQueued > 0) {
                            wait(-1);
                            return;
                        }
                    } else {
                        wait(-1);
                        return;
                    }
                } else {
                    producer = Build_FindProducerBuilding(g_viewTeam, unitType->prereqId);
                    if (producer == NULL) {
                        wait(-1);
                        return;
                    }
                }
            }

            if (g_teamData[g_viewTeam].funds < (int)unitType->cost) {
                Gamemsg_Play(g_igiInsufficientFundsEffect);
                return;
            }
            Effect_PlayAt(g_msgUnitBuild, producer->posX, producer->posY);
            Orders_QueueConstructUnit(g_viewTeam, itemIndex, producer);
            wait(GetFriendlySelectedBuilding() ? producer->id : -1, 1);
            return;
        }

        case 1: {
            if (hit == -1) {
                return;
            }
            if (!g_igiSelectedUnit) {
                DR_ASSERT_AT(6257, g_assertFileIgievntLine6257,
                             g_assertExprIgiFirstUnit, "igi_nfo.firstunit");
            }
            if (itemIndex > 200) {
                DR_ASSERT_AT(6258, g_assertFileIgievntLine6258,
                             g_assertExprIndexLeBuildMaxTypes, "index <= BUILD_MAXTYPES");
            }
            if (Prereq_CanBuild(g_gridBuildingTypes[itemIndex].prereqId, g_viewTeam) &&
                Building_CanProduceUnitType(g_igiSelectedUnit->type->prereqId,
                                            g_gridBuildingTypes[itemIndex].prereqId,
                                            g_viewTeam)) {
                if (g_gridBuildingTypes[itemIndex].cost <= g_teamData[g_viewTeam].funds) {
                    g_igiSelectedBuildingIndex = (unsigned short)itemIndex;
                    if (g_igiActionMode != 9) {
                        IgiEvnt_SetMode(9);
                    }
                    return;
                }
                Gamemsg_Play(g_igiInsufficientFundsEffect);
            }
            Gamemsg_Play(g_igiCantSelfDestructEffect);
            g_igiBuildHighlightPending = 1;
            return;
        }

        case 2: {
            if (hit == -1 || g_igiSelectedBuilding == NULL) {
                return;
            }
            IgiBuildUnitType *unitType = Units_GetUnitType(itemIndex);
            IgiUnit *infiltrator = UnitId_GetUnit(&g_igiSelectedBuilding->infiltrators[g_viewTeam]);
            if (infiltrator == NULL) {
                return;
            }
            int status = Unit_GetBuildPrereqStatus(unitType->prereqId, infiltrator);
            if ((status == 1 || status == 3) && infiltrator->state != 4) {
                Orders_EnqueueCommand51(g_viewTeam, infiltrator->id,
                                        g_igiSelectedBuilding->id, 3,
                                        unitType->prereqId);
            }
            return;
        }

        case 3: {
            if (hit == -1 || g_igiSelectedBuilding == NULL) {
                return;
            }
            IgiUnit *infiltrator = UnitId_GetUnit(&g_igiSelectedBuilding->infiltrators[g_viewTeam]);
            if (infiltrator == NULL) {
                return;
            }
            int status = Unit_GetBuildPrereqStatus(g_gridBuildingTypes[itemIndex].prereqId, infiltrator);
            if ((status == 1 || status == 3) && infiltrator->state != 4) {
                Orders_EnqueueCommand51(g_viewTeam, infiltrator->id,
                                        g_igiSelectedBuilding->id, 3,
                                        g_gridBuildingTypes[itemIndex].prereqId);
            }
            return;
        }
        }
        break;
    }

    case 0x400:
        if (g_igiListDragMode == 1) {
            Mouse_SetClipBounds(0, 0, 639, 479);
            if (g_igiDragActive) {
                Mouse_SetPosition(battleLayout.extra() + g_igiDragAnchorX, g_igiDragAnchorY);
                Mouse_ShowCursor();
            } else if (g_apEnabledFlag || g_igiActiveBuildTab == 0) {
                int itemIndex;
                int hit = Slist_GetItemAtPoint(g_igiBuildListBoxes[g_igiActiveBuildTab],
                                               g_igiInputMouseX, g_igiInputMouseY,
                                               0, 0, &itemIndex);
                if (g_igiActiveBuildTab == 0 && hit != -1) {
                    IgiBuildUnitType *unitType = Units_GetUnitType(itemIndex);
                    if (igi_346fcc & 0x3) {
                        editQueue(ProductionEdit::RemoveType, nullptr, itemIndex);
                    } else if (!(igi_346fcc & 4) || !g_apEnabledFlag) {
                        cancelOne(itemIndex, unitType);
                    } else if (g_igiSelectedBuilding != NULL) {
                        if (GetFriendlySelectedBuilding() != NULL) {
                            if (Prereq_CanBuild(unitType->prereqId, g_viewTeam) &&
                                Building_CanProduceUnitType(g_igiSelectedBuilding->type->prereqId,
                                                            unitType->prereqId, g_viewTeam)) {
                                editQueue(ProductionEdit::TogglePause, g_igiSelectedBuilding, itemIndex);
                            }
                            if (g_igiSelectedBuilding->buildState == 6 &&
                                g_igiSelectedBuilding->producingUnitType == unitType) {
                                if (Build_GetStatusFlag(g_igiSelectedBuilding)) {
                                    Orders_QueueBuildingCancelBuild(g_viewTeam, g_igiSelectedBuilding->id);
                                } else {
                                    Orders_QueueBuildingPauseBuild(g_viewTeam, g_igiSelectedBuilding->id);
                                }
                            }
                        }
                    } else {
                        if (Prereq_CanBuild(unitType->prereqId, g_viewTeam)) {
                            editQueue(ProductionEdit::TogglePause, NULL, itemIndex);
                        }
                        int activeCount = 0;
                        int pausedCount = 0;
                        IgiGllList *list = ActionPoint_GetEntryValue(g_viewTeam, itemIndex);
                        if (list != NULL) {
                            provisional_sub_6ac30(list);
                            while (list->current >= list->minIndex && list->current != 0) {
                                IgiBuildRef *ref = GLL_GetCurrentReference(list);
                                IgiBuilding *b = BuildId_Get(ref);
                                if (b != NULL &&
                                    b->buildState == 6 &&
                                    b->producingUnitType == unitType &&
                                    b->buildProgress > 0) {
                                    activeCount++;
                                    if (Build_GetStatusFlag(b)) {
                                        pausedCount++;
                                    }
                                }
                                provisional_sub_6ae90(list);
                            }

                            list = ActionPoint_GetEntryValue(g_viewTeam, itemIndex);
                            if (activeCount == pausedCount) {
                                provisional_sub_6ac30(list);
                                while (list->current >= list->minIndex && list->current != 0) {
                                    IgiBuildRef *ref = GLL_GetCurrentReference(list);
                                    IgiBuilding *b = BuildId_Get(ref);
                                    if (b != NULL &&
                                        b->buildState == 6 &&
                                        b->producingUnitType == unitType) {
                                        Orders_QueueBuildingCancelBuild(g_viewTeam, b->id);
                                    }
                                    provisional_sub_6ae90(list);
                                }
                            } else {
                                provisional_sub_6ac30(list);
                                while (list->current >= list->minIndex && list->current != 0) {
                                    IgiBuildRef *ref = GLL_GetCurrentReference(list);
                                    IgiBuilding *b = BuildId_Get(ref);
                                    if (b != NULL &&
                                        b->buildState == 6 &&
                                        b->producingUnitType == unitType &&
                                        !Build_GetStatusFlag(b)) {
                                        Orders_QueueBuildingPauseBuild(g_viewTeam, b->id);
                                    }
                                    provisional_sub_6ae90(list);
                                }
                            }
                        }
                    }
                }
            } else {
                if (g_igiActionMode != 9) {
                    if (g_igiOrderMode == 3 && g_igiSelectedWaypoint != 0) {
                        g_igiSelectedWaypoint = 0;
                    } else if (g_igiSelectedUnit == NULL && g_igiSelectedBuilding == NULL) {
                        IgiEvnt_SetMfdMode(1);
                    } else {
                        UnitList_Reset(g_igiSelectedUnits);
                        g_igiSelectedUnit = UnitList_GetFirst(g_igiSelectedUnits);
                        provisional_Buildid_064040(g_igiSelectedBuildingId);
                        g_igiSelectedBuilding = NULL;
                    }
                }
                IgiEvnt_SetMode(0);
            }
            g_igiListDragMode = 0;
        }
        break;
    }
}
