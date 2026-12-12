// GOG 2.1.0.46 DKREIGN.EXE. Names describe observed operations;
// original queue names were provisional_sub_<RVA>. Pinned VC4.2 /Gr /O2.
#include <string.h>
#include <stdlib.h>
#include "building_full.h"
#include "igizone.h"
extern "C" {
int __fastcall Tfscen_WriteRegionCallback(void *, void *);
void __fastcall Regions_ForEach(int (__fastcall *)(void *,void *), void *);
extern Building *g_igiSelectedBuilding;
BuildingIdSlot g_igiSelectedBuildingId = {};
extern int g_igiMapDragMode, g_igiListDragMode, g_igiInputEventType, g_igiActionMode;
unsigned char __fastcall IgiZone_IsActive(int);
void __fastcall IgiZone_DispatchEvent(int,int);
void __fastcall IgiZone_SetVisible(int,int);
void __fastcall Mouse_SetClipBounds(int,int,int,int);
void __fastcall IgiEvnt_SetMode(int);
// Existing provider spelling retained: RVA 0x64040, Buildid.c clear operation.
void __fastcall provisional_Buildid_064040(BuildingIdSlot *);
Building *__fastcall BuildId_Get(BuildingIdSlot *);
}
// RVA 0xaa890: region visitor followed by success.
extern "C" int __fastcall Tfscen_WriteRegions(void *stream) {
 Regions_ForEach(Tfscen_WriteRegionCallback,stream); return 1;
}
// RVA 0xaa8b0: unsigned ASCII classification, no locale dependency.
extern "C" int __fastcall Text_IsAsciiAlphanumeric(unsigned char character) {
 if ((character > '/' && character < ':') ||
     (character > '@' && character < '[') ||
     (character > '`' && character < '{')) return 1;
 return 0;
}
// RVA 0xaa930: capacity and index are unsigned; existing NUL grows by one.
extern "C" void __fastcall Text_SetCharacter(char *text,unsigned capacity,unsigned index,char character) {
 capacity -= 2; if (capacity >= index) capacity = index;
 unsigned length = strlen(text);
 text[capacity] = character;
 if(length == capacity) text[capacity+1] = 0;
}
// RVA 0xac360: Building::team is the shared +0x50 field.
extern "C" Building *__fastcall IgiEvnt_GetOwnedSelectedBuilding() {
 Building *building = g_igiSelectedBuilding;
 if(building) { int team = g_viewTeam; if(building->team == team) return building; return 0; }
 return 0;
}
// RVA 0xac380.
extern "C" void __fastcall IgiEvnt_ClearSelectedBuilding() {
 provisional_Buildid_064040(&g_igiSelectedBuildingId); g_igiSelectedBuilding = 0;
}
// RVA 0xacd00.
extern "C" int __fastcall IgiEvnt_IsDragIdle() {
 if(g_igiMapDragMode || g_igiListDragMode) return 0; return 1;
}
// RVA 0xad660: byte result from IsActive; event code 2.
extern "C" void __fastcall IgiEvnt_DispatchInputEvent_ad660(int zone,int type,int requireActive) {
 if(!requireActive || IgiZone_IsActive(zone)) { g_igiInputEventType=type; IgiZone_DispatchEvent(zone,2); }
}
// RVA 0xadab0.
extern "C" void __fastcall IgiEvnt_ResetMouseClip() { Mouse_SetClipBounds(0,0,639,479); }
// Selection iterator storage is the 0x40-byte Iterate.c object. The unit
// destination reference follows the shared unit_full.h +0x170 layout.
struct SelectionIterator { unsigned storage[16]; };
struct SelectionUnit { unsigned char precedingDestination[0x170]; BuildingIdSlot destinationBuilding; };
extern "C" {
extern UnitList g_igiSelectedUnits;
void __fastcall provisional_sub_6b7d0(SelectionIterator *,UnitList *);
SelectionUnit *__fastcall provisional_Iterate_06b7e0(SelectionIterator *);
}
// RVA 0xaecd0.
extern "C" Building *__fastcall IgiEvnt_FindSelectedDestinationBuilding() {
 SelectionIterator iterator; provisional_sub_6b7d0(&iterator,&g_igiSelectedUnits);
 SelectionUnit *unit;
 while((unit=provisional_Iterate_06b7e0(&iterator)) != 0) {
  Building *building=BuildId_Get(&unit->destinationBuilding); if(building) return building;
 }
 return 0;
}
// RVA 0xaee00: signed abs, including VC4.2's wrapping INT_MIN behavior.
extern "C" int __fastcall IgiEvnt_ExceedsCoordinateTolerance(int x,int otherX,int y,int otherY,int tolerance) {
 if(abs(x-otherX)>tolerance || abs(y-otherY)>tolerance) return 1; return 0;
}
// RVA 0xaee40: inline switch tables belong to this body, not global data.
extern "C" void __fastcall IgiEvnt_CancelActionMode() {
 switch(g_igiActionMode) {
 case 6: case 7: case 8: case 9: IgiEvnt_SetMode(0); break;
 case 11: case 12: case 13: case 14: case 15: IgiEvnt_SetMode(0); break;
 }
}
// RVA 0xbdbf0: inclusive word bounds; shared Zone payload at +0x24.
extern "C" void __fastcall IgiEvnt_InitHiddenPopup(int zone,unsigned long callback,
 unsigned short x,unsigned short y,unsigned short width,unsigned short height,unsigned short value) {
 IgiZone_Init(zone,3,x,y,(unsigned short)(x+width-1),(unsigned short)(y+height-1),value,callback);
 zones[zone].popupValue=0; IgiZone_SetVisible(zone,0);
}
