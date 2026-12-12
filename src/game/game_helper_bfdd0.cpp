#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0xbfdd0, 0xbfe9c) (204 bytes).
// Queue / provisional symbol: @provisional_sub_bfdd0@0 (semantic: IgiEvnt_ProcessEvents).
// Source unit: Igievnt.c (immediately follows IgiEvnt_DispatchInputEvent at 0xbfba0..0xbfdcd).
// Calling convention: void __fastcall IgiEvnt_ProcessEvents(void)
//   Verified at direct callers 0x405f33, 0x4097f4, 0x4098c4, 0x40f385 (0 arguments, void return).
// External dependencies:
//   - Bound/claimed callees: UnitList_PurgeInvalidForTeam (0x54010), UnitList_GetFirst (0x54250),
//     Igievnt_UpdateSelectionState (0xab8d0), BuildId_Get (0x64160), Mouse_SamplePollPoint (0x860d0),
//     provisional_sub_64230 (0x64230), Event_Dequeue (0x64520), IgiEvnt_DispatchInputEvent (0xbfba0).
//   - Unbound callees (proposed bindings):
//     IgiZone_DispatchActiveEvent (0x66990), Gamemsg_UpdateSoundQueue (0x63a40),
//     IgiZone_DispatchAllEvent (0x66a30).
//   - Unbound globals (proposed binding):
//     g_igiPollMouseButtons (0x346fb4).

#include <stdint.h>
struct IgiPendingEvent {
    uint32_t flags;
    int32_t x;
    int32_t y;
    uint32_t mouseWord;
    uint8_t ascii;
    uint8_t pad11[3];
    int32_t scanCode;
    uint32_t modifiers;
    uint32_t mouseButtonEvent;
    IgiPendingEvent *next;
};

DR_I386_SIZE_CHECK(IgiPendingEventSizeCheck, sizeof(IgiPendingEvent) == 36);

struct UnitListOpaque;
struct BuildingIdOpaque;

extern "C" {
// Claimed / bound callees
void __fastcall UnitList_PurgeInvalidForTeam(UnitListOpaque *list, int team); // RVA 0x54010
void *__fastcall UnitList_GetFirst(UnitListOpaque *list);                     // RVA 0x54250
void __fastcall Igievnt_UpdateSelectionState(void);                           // RVA 0xab8d0
void *__fastcall BuildId_Get(BuildingIdOpaque *buildId);                      // RVA 0x64160
void __fastcall Mouse_SamplePollPoint(int32_t *x, int32_t *y, int *buttons);        // RVA 0x860d0
void __fastcall provisional_sub_64230(IgiPendingEvent **head, IgiPendingEvent **tail); // RVA 0x64230
int __fastcall Event_Dequeue(IgiPendingEvent **head, IgiPendingEvent **tail, IgiPendingEvent *outEvent); // RVA 0x64520
void __fastcall IgiEvnt_DispatchInputEvent(const IgiPendingEvent *event);     // RVA 0xbfba0

// Unbound callees (proposed bindings)
void __fastcall IgiZone_DispatchActiveEvent(int eventCode);                   // RVA 0x66990
void __fastcall Gamemsg_UpdateSoundQueue(void);                               // RVA 0x63a40
void __fastcall IgiZone_DispatchAllEvent(int eventCode);                      // RVA 0x66a30

// Bound globals
extern UnitListOpaque g_igiSelectedUnits;       // RVA 0x343cfc
extern int g_viewTeam;                          // RVA 0x34d664
extern void *g_igiSelectedUnit;             // RVA 0x343d80
extern BuildingIdOpaque g_igiSelectedBuildingId;// RVA 0x343d88
extern void *g_igiSelectedBuilding;             // RVA 0x343d84
extern int32_t g_igiPollMouseX;                    // RVA 0x346fac
extern int32_t g_igiPollMouseY;                    // RVA 0x346fb0
extern unsigned short igi_346fd8;               // RVA 0x346fd8 (hover map tile X)
extern unsigned short igi_346fda;               // RVA 0x346fda (hover map tile Y)
extern void *igi_346fdc;                        // RVA 0x346fdc (hovered unit pointer)
extern void *igi_346fe0;                        // RVA 0x346fe0 (hovered building pointer)
extern int igi_346fe4;                          // RVA 0x346fe4 (hovered mode-3 target)
extern IgiPendingEvent *g_eventQueueHead;       // RVA 0x1e2f40
extern IgiPendingEvent *g_eventQueueTail;       // RVA 0x1e2f44

// Unbound global (proposed binding)
extern int g_igiPollMouseButtons;               // RVA 0x346fb4

void __fastcall IgiEvnt_ProcessEvents(void)
{
    IgiPendingEvent event;

    UnitList_PurgeInvalidForTeam(&g_igiSelectedUnits, g_viewTeam);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
    Igievnt_UpdateSelectionState();
    g_igiSelectedBuilding = BuildId_Get(&g_igiSelectedBuildingId);

    Mouse_SamplePollPoint(&g_igiPollMouseX, &g_igiPollMouseY, &g_igiPollMouseButtons);

    igi_346fd8 = 0;
    igi_346fdc = 0;
    igi_346fda = 0;
    igi_346fe0 = 0;
    igi_346fe4 = 0;

    IgiZone_DispatchActiveEvent(1);

    provisional_sub_64230(&g_eventQueueHead, &g_eventQueueTail);
    while (Event_Dequeue(&g_eventQueueHead, &g_eventQueueTail, &event)) {
        IgiEvnt_DispatchInputEvent(&event);
    }

    Gamemsg_UpdateSoundQueue();
    IgiZone_DispatchAllEvent(5);
}
}
