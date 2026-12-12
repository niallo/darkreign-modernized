// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbb9a0, 0xbda54) (8372 bytes).
// Source unit: Igievnt.c (anchored by Game_Assert/Game_Report/Game_Error source
// path strings at 0x1f8554, 0x1f8598, 0x1f85e0, 0x1f8630, 0x1f8658, 0x1f878c,
// 0x1f87f8, 0x1f8820, 0x1f888c, 0x1f88f8, 0x1f8920, 0x1f8b68, 0x1f8bac,
// 0x1f8c74, 0x1f9ef0, 0x1f9f24, 0x1f9f58, and 0x1fa024).
// Queue/Semantic symbol: IgiEvnt_HandleKeyEvent (@IgiEvnt_HandleKeyEvent@0).
// Handles in-game keyboard events: Ctrl+Shift cheat/debug/quit dispatch and
// normal scan-code hotkeys (unit groups 1-0, orders, MFD tabs, pause, chat,
// camera bookmarks, radar jump, quick-save/load, CD audio, brightness, etc.).

#include <ctype.h>
#include <string.h>
#include "retail_strings.h"
#include "team_data.h"

// Retail Igievnt.c was compiled as C, where VC4.2 <ctype.h> expands isalpha()
// to the _pctype/_isctype macro rather than importing __imp__isalpha (which
// DKREIGN.EXE does not import from msvcrt.dll).
#define DR_ISALPHA(c) (MB_CUR_MAX > 1 ? _isctype((c), _ALPHA) : (_pctype[(c)] & _ALPHA))

enum {
    UNITS_IGIGROUPS = 10,
    IGI_CHEAT_BUF_MAX = 0x103,
    IGI_TEAM_COUNT = 9,
#ifdef DR_PORT_LP64
    IGI_TEAM_STRIDE = 904
#else
    IGI_TEAM_STRIDE = 0x274
#endif
};

struct IgiUnitList {
    int count;
    void *head;
    void *tail;
};

struct IgiSoundRecord {
    unsigned char raw[0x10];
};

struct IgiSoundSet {
    int count;
    IgiSoundRecord records[4];
};

#include <stddef.h>
#include "unit.h"
struct IgiUnitType {
#ifdef DR_PORT_LP64
    unsigned char pad00[280];
    IgiSoundSet selectSounds;        // LP64: 280
    IgiSoundSet orderSounds;         // LP64: 348
    unsigned char pad190[3316 - 416];
    unsigned int flags;              // LP64: 3316
#else
    unsigned char pad00[0x108];
    IgiSoundSet selectSounds;        // +0x108
    IgiSoundSet orderSounds;         // +0x14c
    unsigned char pad190[0xce4 - 0x190];
    unsigned long flags;             // +0xce4 (bit 0x100 triggers MFD mode 1)
#endif
};

struct IgiUnit {
    IgiUnitType *type;               // +0x000
    int id;                          // +0x004 (LP64: 8)
#ifdef DR_PORT_LP64
    unsigned char pad08[24 - 12];
    unsigned char teamIndex;         // LP64: 24
    unsigned char pad11[320 - 25];
    int *specialParamPtr;            // LP64: 320
    unsigned char padFC[offsetof(SquadMember, x) - 328];
    int tileX;                       // LP64: offsetof(SquadMember, x)
    int tileY;                       // LP64: offsetof(SquadMember, y)
    unsigned char pad134[offsetof(SquadMember, destinationBuilding) - (offsetof(SquadMember, y) + 4)];
    unsigned char buildId[16];       // LP64: 16B BuildId
    unsigned char pad178[948 - (offsetof(SquadMember, destinationBuilding) + 16)];
#else
    unsigned char pad08[0x10 - 0x08];
    unsigned char teamIndex;         // +0x010
    unsigned char pad11[0xf8 - 0x11];
    int *specialParamPtr;            // +0x0f8
    unsigned char padFC[0x12c - 0xfc];
    int tileX;                       // +0x12c
    int tileY;                       // +0x130
    unsigned char pad134[0x170 - 0x134];
    unsigned char buildId[8];        // +0x170
    unsigned char pad178[0x2dc - 0x178];
#endif
    unsigned char groupMembership[UNITS_IGIGROUPS]; // +0x2dc (LP64: 948)
};

struct IgiUnitListNode {
    IgiUnit *unit;
    int id;
    int pad_id;
    IgiUnitListNode *next;
};

struct IgiBuilding {
#ifdef DR_PORT_LP64
    unsigned char pad00[144];
    int id;                          // LP64: 144
    int pad_id;
    int team;                        // LP64: 152
#else
    unsigned char pad00[0x4c];
    int id;                          // +0x4c
    int team;                        // +0x50
#endif
};

struct IgiUnitListIterator {
    unsigned char raw[0x40];
};

struct IgiUnitTeamIterator {
    unsigned char raw[0x20];
};

struct IgiInputEvent {
    unsigned char pad00[0x14];
    int keyCode;                     // +0x14
    unsigned char pad18[0x08];
};

struct IgiPoint {
    int x;
    int y;
};

struct MinimapBounds {
    unsigned short x;                // +0x00 (RVA 0x34713c)
    unsigned short y;                // +0x02 (RVA 0x34713e)
    unsigned short width;            // +0x04 (RVA 0x347140)
    unsigned short height;           // +0x06 (RVA 0x347142)
};

struct IgiDebugFlags {
    unsigned char debugMode : 1;     // 0x01
    unsigned char bit1      : 1;     // 0x02
    unsigned char bit2      : 1;     // 0x04
    unsigned char toggle08  : 1;     // 0x08 (Ctrl+Shift+'/')
    unsigned char bit4      : 1;     // 0x10
    unsigned char toggle20  : 1;     // 0x20 (cheat 0x80352378)
    unsigned char toggle40  : 1;     // 0x40 (Ctrl+Shift+Numpad'/')
    unsigned char toggle80  : 1;     // 0x80 (cheat 0xdee462b2)
};

struct IgiTeamFundsSlot {
    int funds;
    unsigned char pad04[IGI_TEAM_STRIDE - 4];
};

typedef void (__fastcall *IgiConfirmCallback)(int confirmed);

extern "C" {
// Win32 import (bound: __imp__timeGetTime@0 at RVA 0x368830)
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// Bound callees (config/claims.json and config/bindings.json)
void __fastcall Team_SetFunds(int team, int amount);                                       // RVA 0x001c60
void __cdecl Debug_Log(const char *fmt, ...);                                              // RVA 0x005490
void __fastcall Video_SetPaletteIntensity(int intensity);                                  // RVA 0x014ab0
int __fastcall Video_GetPaletteIntensity(void);                                            // RVA 0x014ae0
unsigned long __fastcall BlockChecksum(const void *data, int len);                         // RVA 0x0153d0
int __fastcall Input_IsScanCodeDown(int scanCode);                                         // RVA 0x025240
void __fastcall Debug_DumpCurrentAllocations(void);                                        // RVA 0x0271d0
void __fastcall Game_Assert(int line, const char *file, const char *expr);                 // RVA 0x028740
void __fastcall IgiZone_Invalidate(int zoneId);                                            // RVA 0x028e80
void __fastcall Igidisp_OpenTextFileListBox(int mode, const char *path, const char *err);  // RVA 0x02a4e0
int __fastcall Sound_PlayRecord(IgiSoundRecord *record, unsigned long unitId);        // RVA 0x033a00
int __fastcall Sound_GetCdTrack(void);                                                // RVA 0x033df0 (CD track getter)
void __fastcall Sound_PlayCdTrack(int track);                                              // RVA 0x033e90
void __fastcall Sound_StopCd(void);                                                        // RVA 0x034010
int __fastcall ListBox_GetSelectedItem(void *listBox, void *outText, void *outData, int *outUser); // RVA 0x035700
void __fastcall ListBox_SetSelectedIndex(void *listBox, int index);                        // RVA 0x035810
void __fastcall MapView_JumpToPosition(int x, int y);                                      // RVA 0x03de40
void __fastcall Path_JoinParts(char *outBuf, const char *dir, const char *sub1, const char *sub2, const char *name, const char *ext); // RVA 0x03f730
void __fastcall provisional_ListInsert(IgiUnitList *list, IgiUnit *unit, unsigned long id, int team); // RVA 0x053c10
void __fastcall provisional_UnitList_RemoveId(IgiUnitList *list, unsigned long id);        // RVA 0x053cb0
int __fastcall UnitList_IsEmpty(IgiUnitList *list);                                        // RVA 0x053d70
int __fastcall UnitList_GetCount(IgiUnitList *list);                                       // RVA 0x053e10
void __fastcall UnitList_AppendList(IgiUnitList *dst, IgiUnitList *src);                   // RVA 0x053e20
void __fastcall UnitList_PurgeInvalidForTeam(IgiUnitList *list, int team);                 // RVA 0x054010
IgiUnitListNode *__fastcall UnitList_FindById(IgiUnitList *list, unsigned long id);             // RVA 0x0540a0
void __fastcall UnitList_Reset(IgiUnitList *list);                                         // RVA 0x0540d0
IgiUnit *__fastcall UnitList_GetFirst(IgiUnitList *list);                                            // RVA 0x054250
int __fastcall provisional_sub_55ec0(int *outX, int *outY);                                // RVA 0x055ec0 (Radar_GetLastEventTile)
void __fastcall provisional_sub_56590(void *trail);                                                  // RVA 0x056590
int __fastcall provisional_sub_56630(void *trail, void *a, void *b, void *c, void *d);             // RVA 0x056630
void __cdecl Game_Report(int level, const char *fmt, ...);                                 // RVA 0x061c90
void *__fastcall provisional_sub_638b0(const char *name);                                  // RVA 0x0638b0 (Effect_FindByName)
void __fastcall Gamemsg_Play(void *msgHandle);                                               // RVA 0x063940
void __cdecl GameMsg_PostFormatted(void *msgHandle, const char *fmt, ...);                   // RVA 0x063960 (Gamemsg_PlayFormatted)
void __fastcall Effect_PlayAt(void *effectHandle, int tileX, int tileY);                     // RVA 0x0639c0
void __fastcall provisional_Buildid_064040(void *buildId);                                 // RVA 0x064040 (BuildId_Clear)
int __fastcall provisional_sub_64100(void *buildId);                                             // RVA 0x064100
int __fastcall BuildId_GetId(void *buildId);                                               // RVA 0x0641c0
int __fastcall Event_PeekPending(void *queueHead, IgiInputEvent *outEvent);                // RVA 0x064500
void __fastcall Event_Dequeue(void **queueHead, void **queueTail, IgiInputEvent *outEvent); // RVA 0x064520 (Event_Dequeue)
unsigned char __fastcall IgiZone_IsActive(int zoneId);                                     // RVA 0x0668e0
void __fastcall IgiZone_DispatchEvent(int zoneId, int eventArg);                           // RVA 0x066960
void __fastcall IgiZone_SetStatus(int zoneId, int status);                                 // RVA 0x066ad0
unsigned char __fastcall provisional_Igizone_066b80(int zoneId);                           // RVA 0x066b80 (IgiZone_IsOpen)
void __fastcall UnitTeamIterator_Start(IgiUnitTeamIterator *iter, int team, int flags, int mask); // RVA 0x06b590
IgiUnit *__fastcall UnitTeamIterator_Next(IgiUnitTeamIterator *iter);                      // RVA 0x06b6f0
void __fastcall provisional_sub_6b7d0(IgiUnitListIterator *iter, IgiUnitList *list);       // RVA 0x06b7d0
IgiUnit *__fastcall provisional_Iterate_06b7e0(IgiUnitListIterator *iter);                      // RVA 0x06b7e0
int __fastcall Unit_HasBuildingPackage(IgiUnit *unit);                                                     // RVA 0x06fd50
unsigned long __fastcall Timer_ReadMilliseconds(void);                                     // RVA 0x071b40
void __cdecl Game_Error(int level, const char *fmt, ...);                                  // RVA 0x0809b0
void __fastcall AiBuild_AdjustTeamCredits(int team, int delta);                                // RVA 0x089d40
void __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int flags);        // RVA 0x08f6b0 (Save_WriteGame)
int __fastcall Save_LoadGame(const char *path, int flags);                                 // RVA 0x08f960
void __fastcall Save_SetLastPath(const char *path);                                        // RVA 0x090140
int __fastcall Random_NextClockSeeded(int limit);                                          // RVA 0x0946d0
void __fastcall String_CopyBounded(char *dst, const char *src, int maxLen);                // RVA 0x0aafa0
void __fastcall Igievnt_UpdateSelectionState(void);                                        // RVA 0x0ab8d0
void __fastcall IgiEvnt_SetMode(int mode);                                                 // RVA 0x0ade00
unsigned char __fastcall IgiEvnt_SetMfdMode(int mode);                                     // RVA 0x0ae2f0
void __fastcall IgiEvnt_SelectUnitsInBox(int x1, int y1, int x2, int y2, IgiUnitType *typeFilter);          // RVA 0x0aef40 (IgiEvnt_SelectUnitsInRect)
void __fastcall Orders_QueueTrail(int team, IgiUnitList *units, int trailId);              // RVA 0x0d1aa0
void __fastcall Orders_QueueSelfDestruct(int team, IgiUnitList *units);                    // RVA 0x0d2610
void __fastcall Orders_QueueUnphase(int team, IgiUnitList *units);                         // RVA 0x0d2b20
void __fastcall provisional_Orders_c_routine_at_0xd50e0(int team, IgiUnitList *units);     // RVA 0x0d50e0 (Orders_QueueScatter)
void __fastcall provisional_Orders_c_routine_at_0xd5bf0(int team, IgiUnitList *units);     // RVA 0x0d5bf0 (Orders_QueueRepair)
void __fastcall provisional_Orders_c_routine_at_0xd5da0(int team, IgiUnitList *units);     // RVA 0x0d5da0 (Orders_QueueStop)
void __fastcall Orders_EnqueueByteCommand(int team);                                       // RVA 0x0d6120
void __fastcall Orders_QueueCommand64(int team, IgiUnitList *units);                       // RVA 0x0d65f0
int __fastcall NetSession_IsActive(void);                                                  // RVA 0x18d400

// Unbound callees and callback (recorded in missing_bindings)
void __fastcall Game_SetSpeedPreset(int preset);                                           // RVA 0x00d6d0
unsigned char __fastcall IgiDisp_TestTeamCounters(void);                                       // RVA 0x02c020
void __fastcall IgiEvnt_OpenZoneModal(int zoneId);                                         // RVA 0x0acde0
void __fastcall IgiEvnt_ConfirmQuitCallback(int confirmed);                                // RVA 0x0ad410 (callback pointer)
void __fastcall IgiEvnt_CaptureScreenshot(int fullMap);                                       // RVA 0x0ad840
void __fastcall IgiEvnt_HandleBuildingShiftL(void);                                        // RVA 0x0aed10
void __fastcall IgiEvent_SendChatMessage(const char *targetName);                             // RVA 0x0b4360
void __fastcall IgiEvnt_HandleNumpadKey(void);                                             // RVA 0x0bb0f0
void __fastcall IgiEvnt_HandleDebugKey(void);                                              // RVA 0x0bb3f0
void __fastcall Orders_QueueBuildingRepair(int team, int buildingId);                      // RVA 0x0d4850
void __fastcall Orders_QueuePauseToggle(void);                                             // RVA 0x0d6830
void __fastcall Orders_QueueQuit(int team, int targetMode, int reason);                    // RVA 0x0d68b0
void __fastcall Orders_QueueBackspaceShift(int team, int arg1, int arg2, int arg3);        // RVA 0x0d69c0
void __fastcall NetSession_BroadcastPause(int paused);                                     // RVA 0x18d5a0

// Bound globals (config/bindings.json)
extern int g_mapViewX;                                // RVA 0x1d3df0
extern int g_mapViewY;                                // RVA 0x1d3df4
extern int g_mapViewTileX;                            // RVA 0x1d3df8
extern int g_mapViewTileY;                            // RVA 0x1d3dfc
extern int g_mapWidth;                                // RVA 0x1e5a7c
extern int g_mapHeight;                               // RVA 0x1e5a80
extern int g_igizoneNetPausePending;                  // RVA 0x317a7c
extern unsigned char g_igizoneNetPausePendingState;   // RVA 0x317a80
extern const char *g_igizoneNetPausePendingActor;     // RVA 0x317a84
extern void *g_igiTrailErrorEffect;                   // RVA 0x318320
extern void *g_igiQuickSaveConfirmSound;              // RVA 0x318358 (quick-save confirmation sound)
extern void *g_gameMsgPaused;                         // RVA 0x31838c
extern void *g_gameMsgUnpaused;                       // RVA 0x318390
extern const char *g_errorFile;                       // RVA 0x318ac4
extern int g_errorLine;                               // RVA 0x318ac8
extern const char *g_reportFile;                      // RVA 0x327608
extern int g_reportLine;                              // RVA 0x32772c
extern int g_singleByteText;                          // RVA 0x32bfe0
extern const char *g_igiDefaultTrailName;             // RVA 0x343cbc
extern int g_igiOrderMode;                            // RVA 0x343ce0
extern int g_igiActionMode;                                // RVA 0x343ce4 (current IGI action mode)
extern int g_igiMapDragMode;                                // RVA 0x343ce8 (modal/pause lock flag 1)
extern int g_igiListDragMode;                                // RVA 0x343cec (modal/pause lock flag 2)
extern IgiUnitList g_igiSelectedUnits;                // RVA 0x343cfc
extern IgiUnitList g_igiUnitGroups[UNITS_IGIGROUPS];  // RVA 0x343d08
extern IgiUnit *g_igiSelectedUnit;                // RVA 0x343d80
extern IgiBuilding *g_igiSelectedBuilding;                       // RVA 0x343d84 (selected building ptr)
extern unsigned char g_igiSelectedBuildingId[8];                   // RVA 0x343d88 (selected building BuildId)
extern unsigned char igi_343da4;                      // RVA 0x343da4 (selection special mode A)
extern unsigned char g_igiSelectionHasFlag25;         // RVA 0x343da9 (selection can self-destruct)
extern unsigned char igi_343daa;                      // RVA 0x343daa (selection can unphase)
extern int g_igiInputEventType;                       // RVA 0x346fc0
extern unsigned char g_igiEventKeyChar;               // RVA 0x346fc4
extern int g_igiEventKeyCode;                         // RVA 0x346fc8
extern int igi_346fcc;                                // RVA 0x346fcc (event modifier bitmask: 3=Shift, 4=Ctrl, 8=Alt)
extern unsigned short igi_346fd8;                     // RVA 0x346fd8 (mouse tile X)
extern unsigned short igi_346fda;                     // RVA 0x346fda (mouse tile Y)
extern int igi_347050;                                // RVA 0x347050 (radar jump saved view X)
extern int igi_347054;                                // RVA 0x347054 (radar jump saved view Y)
extern int igi_347058;                                // RVA 0x347058 (radar jump last event tile X)
extern int igi_34705c;                                // RVA 0x34705c (radar jump last event tile Y)
extern unsigned long igi_347064;                      // RVA 0x347064 (radar jump saved view timestamp)
extern int minimapOffsetX;                            // RVA 0x347134
extern int minimapOffsetY;                            // RVA 0x347138
extern MinimapBounds minimapBounds;                   // RVA 0x34713c (width at +4 = 0x347140, height at +6 = 0x347142)
extern unsigned short g_igiSelectedBuildingIndex;                     // RVA 0x347148 (special action param)
extern unsigned char g_igiOrdersTab;                  // RVA 0x347168
extern void *g_igiTrailListBox;                       // RVA 0x34716c
extern char g_igiTrailNameBuf[256];                   // RVA 0x347170
extern void *g_igiSelectedWaypoint;                              // RVA 0x347278 (selected waypoint ptr)
extern int g_igiSelectedGlobalTrailNum;               // RVA 0x34727c
extern int g_igiSelectedTrailIndex;                   // RVA 0x347280
extern unsigned char g_igiPendingTrail[16];           // RVA 0x347284
extern unsigned char g_igiTrailsTab;                  // RVA 0x347293
extern unsigned char g_igiTrailCreateFlag;            // RVA 0x347294
extern unsigned char igi_3475ff;                      // RVA 0x3475ff (quit pending flag)
extern char g_igiPromptPrimaryText[256];                            // RVA 0x347810 (confirm dialog prompt text)
extern IgiConfirmCallback g_igiConfirmDialogCallback;                   // RVA 0x347910 (confirm dialog callback)
extern IgiDebugFlags igidisp_debugFlags_347914;       // RVA 0x347914
extern IgiPoint g_igiInitialViewPos;                  // RVA 0x34797c (x at 0x34797c, y at 0x347980)
extern int g_viewTeam;                                // RVA 0x34d664
extern char g_localDirectory[];                       // RVA 0x34def0
extern char g_saveDirectory[];                        // RVA 0x34e300
extern int g_runMode;                                 // RVA 0x34e60c
extern signed char slot_34f16f;                       // RVA 0x34f16f (game paused flag)

// Unbound globals (recorded in missing_bindings)
extern void *g_eventQueueHead;                        // RVA 0x1e2f40
extern void *g_eventQueueTail;                        // RVA 0x1e2f44
extern int g_igiCheatBufLen;                          // RVA 0x1f84c8 (initialized -1)
extern unsigned long g_igiQuitStartTime;              // RVA 0x30e1d8
extern char g_igiCheatBuf[260];                       // RVA 0x30e2e8 (buf[-1] = 0x30e2e7 when pre-incremented)
extern void *g_igiQuickLoadErr1Effect;                // RVA 0x31834c
extern void *g_igiQuickLoadErr3Effect;                // RVA 0x318350
extern void *g_igiConfirmPopupEffect;                 // RVA 0x31835c
extern void *g_igiGroupAssignEffect;                  // RVA 0x318360
extern void *g_igiGroupSelectEffects[UNITS_IGIGROUPS];// RVA 0x318364..0x318388
extern void *g_igiCantSelfDestructEffect;             // RVA 0x318450
extern void *g_igiChatTargetListBox;                  // RVA 0x343fa0
extern unsigned long g_igiMoneyCheatHashes[24];       // RVA 0x346fec
extern int g_igiMoneyCheatIndex;                      // RVA 0x34704c
extern int g_igiTrailSavedMfdMode;                    // RVA 0x347298
extern int g_igiChatSavedMfdMode;                     // RVA 0x3474a4
extern int g_igiQuitTargetMode;                       // RVA 0x347600
extern int g_igiQuitReason;                           // RVA 0x347604
// Bound .data strings (config/bindings.json)
extern const char g_igiAssertCondSoundSet[];          // RVA 0x1f8550: "s"
extern const char g_igiEvntAssertFileLine144[];       // RVA 0x1f8554: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundSetCount[];     // RVA 0x1f8578: "s->count <= MAX_UNITSOUNDS"
extern const char g_igiEvntAssertFileLine150[];       // RVA 0x1f8598: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSoundPlayNum[];      // RVA 0x1f85bc: "(playnum >= 0) && (playnum < s->count)"
extern const char g_igiEvntAssertFileLine152[];       // RVA 0x1f85e0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondUnit[];              // RVA 0x1f862c: "u"
extern const char g_igiEvntAssertFileLine169[];       // RVA 0x1f8630: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondInsertSelectedUnit[];// RVA 0x1f8654: "u"
extern const char g_igiEvntAssertFileLine355[];      // RVA 0x1f8658: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondAddGroupMax[];       // RVA 0x1f8774: "group < UNITS_IGIGROUPS"
extern const char retail_source_path_001f878c[];      // RVA 0x1f878c: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondRemoveGroupMax[];    // RVA 0x1f87e0: "group < UNITS_IGIGROUPS"
extern const char retail_source_path_001f87f8[];      // RVA 0x1f87f8: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondRemoveGroupUnit[];   // RVA 0x1f881c: "u"
extern const char retail_source_path_001f8820[];      // RVA 0x1f8820: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiEvntEmptyString[];                         // RVA 0x1f8b64: ""

// Unbound .data strings (recorded in missing_bindings)
extern const char g_igiAssertCondClearGroupMax[];     // RVA 0x1f8874: "group < UNITS_IGIGROUPS"
extern const char g_igiEvntAssertFileLine509[];       // RVA 0x1f888c: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSetGroupMax[];       // RVA 0x1f88e0: "group < UNITS_IGIGROUPS"
extern const char g_igiEvntAssertFileLine528[];       // RVA 0x1f88f8: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondSetGroupList[];      // RVA 0x1f891c: "ul"
extern const char g_igiEvntAssertFileLine529[];       // RVA 0x1f8920: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiEvntReportFileLine1164[];      // RVA 0x1f8b68: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiReportSendingMpQuit[];         // RVA 0x1f8b8c: "Sending MP Quit Order [%d, %d]"
extern const char g_igiEvntReportFileLine1178[];      // RVA 0x1f8bac: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiReportQuitting[];              // RVA 0x1f8bd0: "Quiting [%d, %d]"
extern const char g_igiLogDebugModeOn[];              // RVA 0x1f8be4: "Debug mode is on"
extern const char g_igiLogDebugModeWarning[];         // RVA 0x1f8bf8: "Game processing may now be incorrect - no bug reports please"
extern const char g_igiLogDebugModeActivision[];      // RVA 0x1f8c38: "YOU SHOULDN'T BE DOING THIS UNLESS YOU WORK AT ACTIVISION!"
extern const char g_igiEvntReportFileLine1223[];      // RVA 0x1f8c74: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiReportDebugNafbt[];            // RVA 0x1f8c98: "NAFBT on linear input device"
extern const char g_igiEvntReportFileLine8968[];      // RVA 0x1f9ef0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiReportHappyBirthday[];         // RVA 0x1f9f14: "Happy Birthday"
extern const char g_igiEvntReportFileLine8981[];      // RVA 0x1f9f24: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiReportKaboom[];                // RVA 0x1f9f48: "Kaaabooommm..."
extern const char g_igiEvntErrorFileLine8990[];       // RVA 0x1f9f58: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiErrorOhhHadly[];               // RVA 0x1f9f7c: "ohh, Hadly!"
extern const char g_igiStrTestBlip[];                 // RVA 0x1f9f88: "TESTBLIP"
extern const char g_igiStrQuickLoadExt[];             // RVA 0x1f9f94: ".sav"
extern const char g_igiStrQuickLoadName[];            // RVA 0x1f9f9c: "quick"
extern const char g_igiStrQuickLoadSub2[];            // RVA 0x1f9fa4: ""
extern const char g_igiStrQuickLoadSub1[];            // RVA 0x1f9fa8: ""
extern const char g_igiStrQuickSaveExt[];             // RVA 0x1f9fac: ".sav"
extern const char g_igiStrQuickSaveName[];            // RVA 0x1f9fb4: "quick"
extern const char g_igiStrQuickSaveSub2[];            // RVA 0x1f9fbc: ""
extern const char g_igiStrQuickSaveSub1[];            // RVA 0x1f9fc0: ""
extern const char g_igiStrPauseEmptyP[];              // RVA 0x1f9fc4: ""
extern const char g_igiStrVersionBanner[];            // RVA 0x1f9fc8: "DarkReign v1.4"
extern const char g_igiStrHelpExt[];                  // RVA 0x1f9fd8: ".txt"
extern const char g_igiStrHelpName[];                 // RVA 0x1f9fe0: "help"
extern const char g_igiStrHelpSub2[];                 // RVA 0x1f9fe8: ""
extern const char g_igiStrHelpSub1[];                 // RVA 0x1f9fec: ""
extern const char g_igiStrHelpNotFound[];             // RVA 0x1f9ff0: "Help file not found."
extern const char g_igiStrPauseEmptyBreak[];          // RVA 0x1fa008: ""
extern const char g_igiAssertCondKeyGroupIndex[];     // RVA 0x1fa00c: "index < UNITS_IGIGROUPS"
extern const char g_igiEvntAssertFileLine9837[];      // RVA 0x1fa024: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

static inline void DispatchZoneIfActive(int zoneId)
{
    if (IgiZone_IsActive(zoneId)) {
        g_igiInputEventType = 0x200;
        IgiZone_DispatchEvent(zoneId, 2);
    }
}

static inline void ClampMinimapToView(void)
{
    if (minimapOffsetX > g_mapViewTileX) {
        minimapOffsetX = g_mapViewTileX;
    } else if (minimapOffsetX + minimapBounds.width - 19 < g_mapViewTileX) {
        minimapOffsetX = g_mapViewTileX - minimapBounds.width + 19;
    }

    if (minimapOffsetY > g_mapViewTileY) {
        minimapOffsetY = g_mapViewTileY;
    } else if (minimapOffsetY + minimapBounds.height - 19 < g_mapViewTileY) {
        minimapOffsetY = g_mapViewTileY - minimapBounds.height + 19;
    }
}

static inline void PlaySoundSetForUnit(IgiSoundSet *s, unsigned long unitId)
{
    if (!s)
        DR_ASSERT_AT(144, g_igiEvntAssertFileLine144, g_igiAssertCondSoundSet, "s");
    if (s->count > 0) {
        int playnum;
        if (s->count > 4)
            DR_ASSERT_AT(150, g_igiEvntAssertFileLine150, g_igiAssertCondSoundSetCount, "s->count <= UNITTYPE_MAXSNDSET");
        playnum = Random_NextClockSeeded(s->count);
        if (playnum < 0 || playnum >= s->count)
            DR_ASSERT_AT(152, g_igiEvntAssertFileLine152, g_igiAssertCondSoundPlayNum, "playnum < s->count && playnum >= 0");
        Sound_PlayRecord(&s->records[playnum], unitId);
    }
}

static inline void PlayUnitOrderSound(IgiUnit *u)
{
    if (!u)
        DR_ASSERT_AT(169, g_igiEvntAssertFileLine169, g_igiAssertCondUnit, "u");
    PlaySoundSetForUnit(&u->type->orderSounds, u->id);
}

static inline void InsertSelectedUnit(IgiUnit *u)
{
    if (!u)
        DR_ASSERT_AT(355, g_igiEvntAssertFileLine355, g_igiAssertCondInsertSelectedUnit, "u");
    provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
}

static inline void AddUnitToGroup(unsigned char group, IgiUnit *u)
{
    if (group >= UNITS_IGIGROUPS)
        DR_ASSERT_AT(467, retail_source_path_001f878c, g_igiAssertCondAddGroupMax, "group < UNITS_IGIGROUPS");
    provisional_ListInsert(&g_igiUnitGroups[group], u, u->id, u->teamIndex);
    u->groupMembership[group] = 1;
}

static inline void RemoveUnitFromGroup(unsigned char group, unsigned long unitId, IgiUnit *u)
{
    if (group >= UNITS_IGIGROUPS)
        DR_ASSERT_AT(479, retail_source_path_001f87f8, g_igiAssertCondRemoveGroupMax, "group < UNITS_IGIGROUPS");
    if (!u) {
        IgiUnitListNode *node = UnitList_FindById(&g_igiUnitGroups[group], unitId);
        if (!node)
            return;
        u = node->unit;
        if (!u)
            DR_ASSERT_AT(494, retail_source_path_001f8820, g_igiAssertCondRemoveGroupUnit, "u");
    }
    provisional_UnitList_RemoveId(&g_igiUnitGroups[group], unitId);
    u->groupMembership[group] = 0;
}

static inline void ClearGroup(unsigned char group)
{
    IgiUnitListIterator iter;
    IgiUnit *u;

    if (group >= UNITS_IGIGROUPS)
        DR_ASSERT_AT(509, g_igiEvntAssertFileLine509, g_igiAssertCondClearGroupMax, "group < UNITS_IGIGROUPS");
    provisional_sub_6b7d0(&iter, &g_igiUnitGroups[group]);
    while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
        RemoveUnitFromGroup(group, u->id, u);
    }
}

static inline void SetGroupFromList(unsigned char group, IgiUnitList *ul)
{
    IgiUnitListIterator iter;
    IgiUnit *u;

    if (group >= UNITS_IGIGROUPS)
        DR_ASSERT_AT(528, g_igiEvntAssertFileLine528, g_igiAssertCondSetGroupMax, "group < UNITS_IGIGROUPS");
    if (!ul)
        DR_ASSERT_AT(529, g_igiEvntAssertFileLine529, g_igiAssertCondSetGroupList, "ul");
    provisional_sub_6b7d0(&iter, ul);
    while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
        AddUnitToGroup(group, u);
    }
}

static inline void ToggleGamePause(int newPaused, const char *actorEmptyStr)
{
    if (g_igiMapDragMode || g_igiListDragMode)
        return;

    if (NetSession_IsActive())
        NetSession_BroadcastPause(newPaused);

    if (NetSession_IsActive()) {
        if ((int)slot_34f16f != newPaused) {
            if (!g_igizoneNetPausePending) {
                GameMsg_PostFormatted(newPaused ? g_gameMsgPaused : g_gameMsgUnpaused, actorEmptyStr);
            }
            if (g_igiMapDragMode || g_igiListDragMode) {
                g_igizoneNetPausePending = 1;
                g_igizoneNetPausePendingActor = actorEmptyStr;
                g_igizoneNetPausePendingState = (unsigned char)newPaused;
            } else {
                g_igizoneNetPausePending = 0;
            }
            slot_34f16f = (signed char)newPaused;
        }
    } else {
        g_igizoneNetPausePending = 0;
        slot_34f16f = (signed char)newPaused;
    }

    if (!g_igizoneNetPausePending) {
        if (newPaused)
            IgiZone_SetStatus(2, 1);
        else
            IgiZone_SetStatus(2, 0);
    }
}

static inline void OpenQuitConfirmDialog(int targetMode)
{
    g_igiQuitTargetMode = targetMode;
    g_igiQuitReason = 1;
    g_igiConfirmDialogCallback = IgiEvnt_ConfirmQuitCallback;
    String_CopyBounded(g_igiPromptPrimaryText, DR_STR(g_igiEvntEmptyString, ""), 0xff);
    if (!provisional_Igizone_066b80(0x11))
        IgiEvnt_OpenZoneModal(0x11);
    Gamemsg_Play(g_igiConfirmPopupEffect);
}

extern "C" void __fastcall IgiEvnt_HandleKeyEvent(void)
{
    // Ctrl + Left-Shift modifier branch: cheat buffer, quit, debug toggles
    if (Input_IsScanCodeDown(0x1d) && Input_IsScanCodeDown(0x2a)) {
        if (g_igiCheatBufLen >= 0 && g_igiCheatBufLen < IGI_CHEAT_BUF_MAX) {
            if (DR_ISALPHA(toupper((unsigned char)g_igiEventKeyChar))) {
                char upper = (char)toupper((unsigned char)g_igiEventKeyChar);
                g_igiCheatBuf[g_igiCheatBufLen++] = upper;
                g_igiCheatBuf[g_igiCheatBufLen] = '\0';
                return;
            }
        }

        switch (g_igiEventKeyCode) {
        case 0x10: // Q: immediate / multiplayer quit
            g_igiQuitReason = 1;
            g_igiQuitTargetMode = 6;
            if (!igi_3475ff) {
                g_igiQuitStartTime = timeGetTime();
                igi_3475ff = 1;
            }
            if (NetSession_IsActive() && (timeGetTime() - g_igiQuitStartTime) < 1000) {
                g_reportFile = DR_STR(g_igiEvntReportFileLine1164, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                g_reportLine = 1164;
                Game_Report(4, DR_STR(g_igiReportSendingMpQuit, "Sending MP Quit Order [%d, %d]"),
                            g_igiQuitTargetMode, g_igiQuitReason);
                g_igiQuitStartTime = timeGetTime();
                Orders_QueueQuit(g_viewTeam, g_igiQuitTargetMode, g_igiQuitReason);
            } else {
                g_reportFile = DR_STR(g_igiEvntReportFileLine1178, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                g_reportLine = 1178;
                Game_Report(4, DR_STR(g_igiReportQuitting, "Quiting [%d, %d]"),
                            g_igiQuitTargetMode, g_igiQuitReason);
                g_runMode = g_igiQuitTargetMode;
            }
            return;

        case 0x1c: // Enter: submit cheat code
            if (g_igiCheatBufLen > 0) {
                unsigned long hash = BlockChecksum(g_igiCheatBuf, g_igiCheatBufLen);
                switch (hash) {
                case 0x23831641UL:
                    Orders_EnqueueByteCommand(g_viewTeam);
                    break;
                case 0x2619dd34UL:
                    if (!NetSession_IsActive())
                        Game_SetSpeedPreset(0);
                    break;
                case 0x3034750fUL:
                    Orders_QueuePauseToggle();
                    break;
                case 0x313e7e61UL:
                    Debug_DumpCurrentAllocations();
                    break;
                case 0x45a970c8UL:
                    g_reportFile = DR_STR(g_igiEvntReportFileLine8968, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                    g_reportLine = 8968;
                    Game_Report(0x1000, DR_STR(g_igiReportHappyBirthday, "Happy Birthday"));
                    break;
                case 0x47995585UL:
                    g_reportFile = DR_STR(g_igiEvntReportFileLine8981, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                    g_reportLine = 8981;
                    Game_Report(1, DR_STR(g_igiReportKaboom, "Kaaabooommm..."));
                    *(volatile int *)0 = 0;
                    break;
                case 0x578f8cbaUL:
                    g_errorFile = DR_STR(g_igiEvntErrorFileLine8990, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                    g_errorLine = 8990;
                    Game_Error(4, DR_STR(g_igiErrorOhhHadly, "ohh, Hadly!"));
                    break;
                case 0x79f1db0eUL:
                    if (!NetSession_IsActive())
                        Game_SetSpeedPreset(1);
                    break;
                case 0x80352378UL:
                    if (!NetSession_IsActive())
                        igidisp_debugFlags_347914.toggle20 = !igidisp_debugFlags_347914.toggle20;
                    break;
                case 0x8ef3b0c4UL:
                    IgiEvnt_CaptureScreenshot(1);
                    break;
                case 0xcd638462UL:
                    if (!NetSession_IsActive()) {
                        igidisp_debugFlags_347914.debugMode = 1;
                        Debug_Log(DR_STR(g_igiLogDebugModeOn, "Debug mode is on"));
                        Debug_Log(DR_STR(g_igiLogDebugModeWarning, "Game processing may now be incorrect - no bug reports please"));
                        Debug_Log(DR_STR(g_igiLogDebugModeActivision, "YOU SHOULDN'T BE DOING THIS UNLESS YOU WORK AT ACTIVISION!"));
                        g_reportFile = DR_STR(g_igiEvntReportFileLine1223, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                        g_reportLine = 1223;
                        Game_Report(1, DR_STR(g_igiReportDebugNafbt, "NAFBT on linear input device"));
                    }
                    break;
                case 0xdee462b2UL:
                    igidisp_debugFlags_347914.toggle80 = !igidisp_debugFlags_347914.toggle80;
                    break;
                default:
                    if (!NetSession_IsActive() && g_igiMoneyCheatHashes[g_igiMoneyCheatIndex] == hash) {
                        int team;
                        for (team = 0; team < IGI_TEAM_COUNT; ++team) {
                            int delta = 2000000 - g_teamData[team].funds;
                            if (delta > 0) {
                                Team_SetFunds(team, 2000000);
                                AiBuild_AdjustTeamCredits(team, delta);
                            }
                        }
                    }
                    break;
                }
            }
            g_igiCheatBufLen = -1;
            return;

        case 0x20: // D: start cheat code entry
            g_igiCheatBufLen = 0;
            return;

        case 0x2e: // C: play TESTBLIP at mouse tile
            Effect_PlayAt(provisional_sub_638b0(DR_STR(g_igiStrTestBlip, "TESTBLIP")),
                          (int)igi_346fd8, (int)igi_346fda);
            return;

        case 0x35: // '/'
            igidisp_debugFlags_347914.toggle08 = !igidisp_debugFlags_347914.toggle08;
            return;

        case 0xb5: // Numpad '/'
            igidisp_debugFlags_347914.toggle40 = !igidisp_debugFlags_347914.toggle40;
            return;

        default:
            if (igidisp_debugFlags_347914.debugMode)
                IgiEvnt_HandleDebugKey();
            return;
        }
    }

    // Standard in-game hotkey dispatch
    switch (g_igiEventKeyCode) {
    case 0x01: // Esc
        if (provisional_Igizone_066b80(4)) {
            IgiZone_SetStatus(4, 0);
        } else {
            DispatchZoneIfActive(0x22);
        }
        return;

    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
    case 0x09:
    case 0x0a:
    case 0x0b: // Number keys '1'..'0': unit group assign/select
    {
        unsigned char index;

        provisional_Buildid_064040(g_igiSelectedBuildingId);
        g_igiSelectedBuilding = 0;

        index = (unsigned char)(g_igiEventKeyCode - 2);
        if (index >= UNITS_IGIGROUPS)
            DR_ASSERT_AT(9837, g_igiEvntAssertFileLine9837, g_igiAssertCondKeyGroupIndex, "index < UNITS_IGIGROUPS");

        UnitList_PurgeInvalidForTeam(&g_igiUnitGroups[index], g_viewTeam);

        if (igi_346fcc & 0x08) { // Alt: assign selection to group (keeping other groups)
            if (!UnitList_IsEmpty(&g_igiSelectedUnits)) {
                ClearGroup(index);
                SetGroupFromList(index, &g_igiSelectedUnits);
                Gamemsg_Play(g_igiGroupAssignEffect);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
        } else if (igi_346fcc & 0x04) { // Ctrl: assign exclusively (remove from other groups)
            if (!UnitList_IsEmpty(&g_igiSelectedUnits)) {
                unsigned char g;
                ClearGroup(index);
                SetGroupFromList(index, &g_igiSelectedUnits);
                for (g = 0; g < UNITS_IGIGROUPS; ++g) {
                    if (g != index && !UnitList_IsEmpty(&g_igiUnitGroups[g])) {
                        IgiUnitListIterator iter;
                        IgiUnit *u;
                        provisional_sub_6b7d0(&iter, &g_igiSelectedUnits);
                        while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                            RemoveUnitFromGroup(g, u->id, u);
                        }
                    }
                }
                Gamemsg_Play(g_igiGroupAssignEffect);
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
        } else { // Select group (Shift jumps camera to primary unit)
            if (!UnitList_IsEmpty(&g_igiUnitGroups[index])) {
                int tileX;
                int tileY;

                UnitList_Reset(&g_igiSelectedUnits);
                UnitList_AppendList(&g_igiSelectedUnits, &g_igiUnitGroups[index]);
                UnitList_PurgeInvalidForTeam(&g_igiSelectedUnits, g_viewTeam);
                g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
                Igievnt_UpdateSelectionState();

                tileX = g_igiSelectedUnit->tileX;
                tileY = g_igiSelectedUnit->tileY;
                if (g_igiSelectedUnit && (igi_346fcc & 0x03)) {
                    MapView_JumpToPosition((tileX - 9) * 24, (tileY - 9) * 24);
                    ClampMinimapToView();
                }

                switch (g_igiEventKeyCode) {
                case 0x02: Effect_PlayAt(g_igiGroupSelectEffects[0], tileX, tileY); return;
                case 0x03: Effect_PlayAt(g_igiGroupSelectEffects[1], tileX, tileY); return;
                case 0x04: Effect_PlayAt(g_igiGroupSelectEffects[2], tileX, tileY); return;
                case 0x05: Effect_PlayAt(g_igiGroupSelectEffects[3], tileX, tileY); return;
                case 0x06: Effect_PlayAt(g_igiGroupSelectEffects[4], tileX, tileY); return;
                case 0x07: Effect_PlayAt(g_igiGroupSelectEffects[5], tileX, tileY); return;
                case 0x08: Effect_PlayAt(g_igiGroupSelectEffects[6], tileX, tileY); return;
                case 0x09: Effect_PlayAt(g_igiGroupSelectEffects[7], tileX, tileY); return;
                case 0x0a: Effect_PlayAt(g_igiGroupSelectEffects[8], tileX, tileY); return;
                case 0x0b: Effect_PlayAt(g_igiGroupSelectEffects[9], tileX, tileY); return;
                }
            }
        }
        return;
    }

    case 0x0e: // Backspace
        if (igi_346fcc & 0x03) {
            Orders_QueueBackspaceShift(g_viewTeam, 0, 0, 0);
        } else {
            IgiEvnt_SetMode(0x10);
        }
        return;

    case 0x0f: // Tab: create/edit trail
        if (g_igiActionMode != 6) {
            if (g_igiSelectedUnit) {
                g_igiTrailSavedMfdMode = g_igiOrderMode;
                if (IgiEvnt_SetMfdMode(3)) {
                    g_igiTrailCreateFlag = 1;
                    ListBox_SetSelectedIndex(g_igiTrailListBox, -1);
                    g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
                        g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
                    if (g_igiSelectedTrailIndex == -1) {
                        strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
                    } else {
                        const char *selectedName = 0;
                        if (ListBox_GetSelectedItem(g_igiTrailListBox, &selectedName, 0, 0) != -1) {
                            strcpy(g_igiTrailNameBuf, selectedName);
                        }
                    }
                    IgiZone_Invalidate(0x42);
                    Orders_QueueTrail(g_viewTeam, &g_igiSelectedUnits, 0);
                    if (provisional_sub_56630(g_igiPendingTrail, 0, 0, 0, 0)) {
                        g_igiSelectedWaypoint = 0;
                        provisional_sub_56590(g_igiPendingTrail);
                    }
                    IgiEvnt_SetMode(6);
                }
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
        }
        return;

    case 0x10: // Q: Shift+Q / Ctrl+Q confirm quit
        if (igi_346fcc & 0x03) {
            OpenQuitConfirmDialog(0);
        } else if (igi_346fcc & 0x04) {
            OpenQuitConfirmDialog(5);
        }
        return;

    case 0x11: // W: stop selected units
        if (g_igiSelectedUnit) {
            provisional_Orders_c_routine_at_0xd5da0(g_viewTeam, &g_igiSelectedUnits);
            PlayUnitOrderSound(g_igiSelectedUnit);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
        return;

    case 0x12: // E: select all units on screen (or map with Ctrl; same type with Alt)
    {
        IgiUnitType *typeFilter = 0;
        if (igi_346fcc & 0x04) {
            if ((igi_346fcc & 0x08) && g_igiSelectedUnit)
                typeFilter = g_igiSelectedUnit->type;
            IgiEvnt_SelectUnitsInBox(0, 0, g_mapWidth - 1, g_mapHeight - 1, typeFilter);
        } else {
            if ((igi_346fcc & 0x08) && g_igiSelectedUnit)
                typeFilter = g_igiSelectedUnit->type;
            IgiEvnt_SelectUnitsInBox(g_mapViewTileX, g_mapViewTileY,
                    g_mapViewTileX + 18, g_mapViewTileY + 18, typeFilter);
        }
        return;
    }

    case 0x13: // R: repair selected building or units
        if (g_igiSelectedUnit) {
            if (provisional_sub_64100(g_igiSelectedUnit->buildId)) {
                Orders_QueueBuildingRepair(g_viewTeam, BuildId_GetId(g_igiSelectedUnit->buildId));
            } else {
                provisional_Orders_c_routine_at_0xd5bf0(g_viewTeam, &g_igiSelectedUnits);
                PlayUnitOrderSound(g_igiSelectedUnit);
            }
        } else if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
            Orders_QueueBuildingRepair(g_viewTeam, g_igiSelectedBuilding->id);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
        return;

    case 0x14: // T
        IgiEvnt_SetMode(5);
        return;

    case 0x16: // U
        g_igiInputEventType = 0x200;
        IgiZone_DispatchEvent(0x2b, 2);
        return;

    case 0x17: // I: special unit action / unphase / command 64
        if (g_igiSelectedUnit) {
            if (UnitList_GetCount(&g_igiSelectedUnits) == 1 && Unit_HasBuildingPackage(g_igiSelectedUnit)) {
                IgiEvnt_SetMode(9);
                g_igiSelectedBuildingIndex = (unsigned short)(*g_igiSelectedUnit->specialParamPtr);
            } else if (igi_343da4) {
                IgiEvnt_SetMode(0x0a);
            } else if (igi_343daa) {
                Orders_QueueUnphase(g_viewTeam, &g_igiSelectedUnits);
            } else {
                Orders_QueueCommand64(g_viewTeam, &g_igiSelectedUnits);
            }
        }
        return;

    case 0x18: // O: orders MFD tab
        if (g_igiOrderMode == 2)
            g_igiOrdersTab = (g_igiOrdersTab == 0) ? 1 : 0;
        DispatchZoneIfActive(0x1f);
        return;

    case 0x19: // P: Shift+P pause toggle, or trails MFD tab
        if (!g_singleByteText && (igi_346fcc & 0x03)) {
            ToggleGamePause(slot_34f16f == 0 ? 1 : 0, DR_STR(g_igiStrPauseEmptyP, ""));
        } else {
            if (g_igiOrderMode == 3)
                g_igiTrailsTab = (g_igiTrailsTab == 0) ? 1 : 0;
            DispatchZoneIfActive(0x20);
        }
        return;

    case 0x1c: // Enter: confirm active modal or multiplayer chat
        if (provisional_Igizone_066b80(0x0e)) {
            DispatchZoneIfActive(0x0d);
        } else if (provisional_Igizone_066b80(0x11)) {
            DispatchZoneIfActive(0x0f);
        } else if (NetSession_IsActive() && !g_igiMapDragMode && !g_igiListDragMode) {
            g_igiChatSavedMfdMode = g_igiOrderMode;
            if (g_igiOrderMode != 4)
                IgiEvnt_SetMfdMode(4);
            if (!g_singleByteText && !(igi_346fcc & 0x04)) {
                if (provisional_Igizone_066b80(4)) {
                    const char *chatTarget = 0;
                    if (ListBox_GetSelectedItem(g_igiChatTargetListBox, &chatTarget, 0, 0) != -1) {
                        IgiEvent_SendChatMessage(chatTarget);
                    }
                    IgiZone_SetStatus(4, 0);
                } else {
                    IgiZone_SetStatus(4, 1);
                }
            } else {
                IgiZone_SetStatus(1, 1);
            }
            DispatchZoneIfActive(1);
        }
        return;

    case 0x1d: // Pause/Break prefix (0x1d followed by 0x45 in event queue)
    {
        IgiInputEvent pending;
        if (Event_PeekPending(g_eventQueueHead, &pending) && pending.keyCode == 0x45) {
            int newPaused = (slot_34f16f == 0) ? 1 : 0;
            Event_Dequeue(&g_eventQueueHead, &g_eventQueueTail, &pending);
            ToggleGamePause(newPaused, DR_STR(g_igiStrPauseEmptyBreak, ""));
        }
        return;
    }

    case 0x1e: // A: attack / Shift+A
        DispatchZoneIfActive((igi_346fcc & 0x03) ? 0x1c : 0x1b);
        return;

    case 0x1f: // S
        DispatchZoneIfActive(0x1d);
        return;

    case 0x20: // D: Shift+D self-destruct, else zone 0x2a
        if (igi_346fcc & 0x03) {
            if (g_igiSelectionHasFlag25) {
                Orders_QueueSelfDestruct(g_viewTeam, &g_igiSelectedUnits);
            } else {
                Gamemsg_Play(g_igiCantSelfDestructEffect);
            }
        } else {
            DispatchZoneIfActive(0x2a);
        }
        return;

    case 0x21: // F
        IgiEvnt_SetMode(2);
        return;

    case 0x23: // H: Ctrl+H set home view, H jump to home view
        if (igi_346fcc & 0x04) {
            g_igiInitialViewPos.x = g_mapViewX;
            g_igiInitialViewPos.y = g_mapViewY;
        } else {
            MapView_JumpToPosition(g_igiInitialViewPos.x, g_igiInitialViewPos.y);
            ClampMinimapToView();
        }
        return;

    case 0x24: // J
    case 0x29: // '`'
        DispatchZoneIfActive(0x23);
        return;

    case 0x26: // L: Shift+L
        if (igi_346fcc & 0x03)
            IgiEvnt_HandleBuildingShiftL();
        return;

    case 0x2d: // X: scatter
        if (g_igiSelectedUnit) {
            provisional_Orders_c_routine_at_0xd50e0(g_viewTeam, &g_igiSelectedUnits);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
        return;

    case 0x2e: // C
        DispatchZoneIfActive(0x21);
        return;

    case 0x2f: // V: version log
        Debug_Log(DR_STR(g_igiStrVersionBanner, "DarkReign v1.4"));
        return;

    case 0x30: // B
        DispatchZoneIfActive(0x1e);
        return;

    case 0x31: // N: cycle to next unit (Alt filters by current unit type)
    {
        IgiUnitTeamIterator iter;
        IgiUnit *startUnit = g_igiSelectedUnit;
        IgiUnit *found = 0;

        if (!startUnit) {
            UnitTeamIterator_Start(&iter, g_viewTeam, 0, 6);
            startUnit = UnitTeamIterator_Next(&iter);
        }

        UnitTeamIterator_Start(&iter, g_viewTeam, 0, 6);
        if (startUnit) {
            IgiUnit *cur;
            while ((cur = UnitTeamIterator_Next(&iter)) != 0) {
                if (cur == startUnit) {
                    int wrapped = 0;
                    while (!found) {
                        found = UnitTeamIterator_Next(&iter);
                        if (!found) {
                            if (wrapped)
                                break;
                            UnitTeamIterator_Start(&iter, g_viewTeam, 0, 6);
                            wrapped = 1;
                            continue;
                        }
                        if (g_igiSelectedUnit &&
                            provisional_sub_64100(g_igiSelectedUnit->buildId) &&
                            !provisional_sub_64100(found->buildId)) {
                            found = 0;
                        }
                        if (found && provisional_sub_64100(found->buildId)) {
                            if (!g_igiSelectedUnit || !provisional_sub_64100(g_igiSelectedUnit->buildId))
                                found = 0;
                        }
                        if (!found)
                            continue;
                        if ((igi_346fcc & 0x08) && g_igiSelectedUnit &&
                            found->type != g_igiSelectedUnit->type) {
                            found = 0;
                        }
                    }
                    break;
                }
            }
        }

        if (found) {
            IgiEvnt_SetMode(0);
            provisional_Buildid_064040(g_igiSelectedBuildingId);
            g_igiSelectedBuilding = 0;
            UnitList_Reset(&g_igiSelectedUnits);
            g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            InsertSelectedUnit(found);
            if (UnitList_GetCount(&g_igiSelectedUnits) == 1 &&
                (g_igiSelectedUnit->type->flags & 0x100)) {
                IgiEvnt_SetMfdMode(1);
            }
            if (!g_igiSelectedUnit)
                return;
            PlaySoundSetForUnit(&g_igiSelectedUnit->type->selectSounds,
                                g_igiSelectedUnit->id);
        }

        if (g_igiSelectedUnit) {
            MapView_JumpToPosition((g_igiSelectedUnit->tileX - 9) * 24,
                                   (g_igiSelectedUnit->tileY - 9) * 24);
            ClampMinimapToView();
        }
        return;
    }

    case 0x32: // M: move mode if selection exists
        IgiEvnt_SetMode(g_igiSelectedUnit != 0 ? 1 : 0);
        return;

    case 0x37: // Numpad '*'
        Sound_StopCd();
        return;

    case 0x39: // Space: jump to last radar event / return to previous view
        if (IgiDisp_TestTeamCounters()) {
            int shouldJump = 0;
            int eventX;
            int eventY;
            int destX;
            int destY;

            if (Timer_ReadMilliseconds() - igi_347064 > 10000) {
                igi_347050 = -1;
                igi_347054 = -1;
            }

            if (provisional_sub_55ec0(&eventX, &eventY) &&
                (igi_347058 != eventX || igi_34705c != eventY)) {
                if (igi_347050 == -1 && igi_347054 == -1) {
                    igi_347050 = g_mapViewX;
                    igi_347054 = g_mapViewY;
                    igi_347064 = Timer_ReadMilliseconds();
                }
                igi_347058 = eventX;
                igi_34705c = eventY;
                destX = (eventX - 9) * 24;
                destY = (eventY - 9) * 24;
                shouldJump = 1;
            } else if (igi_347050 != -1 && igi_347054 != -1) {
                destX = igi_347050;
                destY = igi_347054;
                igi_347050 = -1;
                igi_347054 = -1;
                shouldJump = 1;
            } else {
                destX = eventY;
                destY = eventY;
            }

            if (shouldJump) {
                MapView_JumpToPosition(destX, destY);
                ClampMinimapToView();
            }
        }
        return;

    case 0x3b: // F1: help text viewer
        if (!g_igiMapDragMode && !g_igiListDragMode) {
            char pathBuf[260];
            Path_JoinParts(pathBuf, g_localDirectory,
                           DR_STR(g_igiStrHelpSub1, ""), DR_STR(g_igiStrHelpSub2, ""),
                           DR_STR(g_igiStrHelpName, "help"), DR_STR(g_igiStrHelpExt, ".txt"));
            Igidisp_OpenTextFileListBox(3, pathBuf, DR_STR(g_igiStrHelpNotFound, "Help file not found."));
        }
        return;

    case 0x3c: // F2: Alt+F2 quick-save (single-player only)
        if (!NetSession_IsActive() && (igi_346fcc & 0x08)) {
            char pathBuf[260];
            Path_JoinParts(pathBuf, g_saveDirectory,
                           DR_STR(g_igiStrQuickSaveSub1, ""), DR_STR(g_igiStrQuickSaveSub2, ""),
                           DR_STR(g_igiStrQuickSaveName, "quick"), DR_STR(g_igiStrQuickSaveExt, ".sav"));
            provisional_Save_c_routine_at_0x8f6b0(pathBuf, 0);
            Gamemsg_Play(g_igiQuickSaveConfirmSound);
        }
        return;

    case 0x3d: // F3: Alt+F3 quick-load (single-player only)
        if (!NetSession_IsActive() && (igi_346fcc & 0x08)) {
            char pathBuf[260];
            int loadResult;
            Path_JoinParts(pathBuf, g_saveDirectory,
                           DR_STR(g_igiStrQuickLoadSub1, ""), DR_STR(g_igiStrQuickLoadSub2, ""),
                           DR_STR(g_igiStrQuickLoadName, "quick"), DR_STR(g_igiStrQuickLoadExt, ".sav"));
            loadResult = Save_LoadGame(pathBuf, 0);
            if (loadResult == 2) {
                g_runMode = 7;
                Save_SetLastPath(pathBuf);
            } else if (loadResult == 1) {
                Gamemsg_Play(g_igiQuickLoadErr1Effect);
            } else if (loadResult == 3) {
                Gamemsg_Play(g_igiQuickLoadErr3Effect);
            }
        }
        return;

    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4f:
    case 0x50:
    case 0x51: // Numpad 1..9
        IgiEvnt_HandleNumpadKey();
        return;

    case 0x4a: // Numpad '-': previous CD track
        Sound_PlayCdTrack(Sound_GetCdTrack() - 1);
        return;

    case 0x4e: // Numpad '+': next CD track
        Sound_PlayCdTrack(Sound_GetCdTrack() + 1);
        return;

    case 0x57: // F11: decrease palette intensity
        Video_SetPaletteIntensity(Video_GetPaletteIntensity() - 1);
        return;

    case 0x58: // F12: increase palette intensity
        Video_SetPaletteIntensity(Video_GetPaletteIntensity() + 1);
        return;

    case 0xb7: // PrintScreen: screenshot
        IgiEvnt_CaptureScreenshot(0);
        return;

    case 0xc7: // Home: building rally/action mode 0xe
        if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam)
            IgiEvnt_SetMode(0x0e);
        return;

    case 0xcf: // End: building rally/action mode 0xf
        if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam)
            IgiEvnt_SetMode(0x0f);
        return;
    }
}
