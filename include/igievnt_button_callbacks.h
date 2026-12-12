#pragma once
#include "unitlist_layout.h"

// GOG 2.1.0.46 DKREIGN.EXE button/trail callback dependencies. Names are
// descriptive; canonical binding evidence retains legacy symbol provenance.
extern "C" {
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int parameter);
void __fastcall IgiEvnt_SetMode(int mode);
void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall Igidisp_DrawZone(int zoneId);
int __fastcall ListBox_SetSelectedIndex(void *listBox, int index);
int __fastcall ListBox_GetSelectedItem(void *listBox, char **outText,
                                     void *outData, int *outItemId);
void __fastcall provisional_Orders_c_routine_at_0xd3590(int owner, UnitList *units, int value);
void __fastcall provisional_Orders_c_routine_at_0xd33d0(int owner, UnitList *units, int value);
void __fastcall provisional_Orders_c_routine_at_0xd3210(int owner, UnitList *units, int value);
void __fastcall Gamemsg_Play(void *effect);
extern void *g_igiTrailListBox;
extern const char *g_igiDefaultTrailName;
extern char g_igiTrailNameBuf[];
extern int g_igiSelectedGlobalTrailNum;
extern int g_igiSelectedTrailIndex;
extern UnitList g_igiSelectedUnits;
// Only truth testing is established here; no pointee layout is asserted.
extern void *g_igiSelectedUnit;
extern int g_viewTeam;
extern void *g_igiTrailErrorEffect;
// Current input event fields populated by the event dispatcher at 0xbfba8..0xbfbc4
// (distinct from live mouse coordinates g_igiMouseX/Y at 0x346f58/0x346f5c).
extern int g_igiInputMouseX;
extern int g_igiInputMouseY;
extern int g_igiInputEventType;
}
