#include "player_path.h"
#include "state_views.h"
#include "dr_types.h"
#include <math.h>
#include "building_full.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"
// Provisional list/iterator storage. Retail exposes a 12-byte list and reserves
// 64 bytes for the iterator; only the first two iterator words are known here.
struct Iterator { int mode; void *current; unsigned char unknown08[56]; };
extern "C" {
extern int g_mapWidth, g_mapHeight;
extern unsigned g_gameTick;
extern const char condition_x[], path_x[], condition_y[], path_y[];
extern const char condition_width[], path_width[], condition_height[], path_height[];
void __fastcall Game_Assert(int, const char *, const char *);
unsigned __fastcall PathRequest_NextId();
void __fastcall UnitList_FilterByTeam(UnitList *, int);
void __fastcall UnitList_Init(UnitList *);
void __fastcall UnitList_Clear(UnitList *);
void __fastcall provisional_ListInsert(UnitList *, SquadMember *, int, int);
void __fastcall UnitList_Append(UnitList *, dr_uptr, unsigned);
void __fastcall provisional_sub_6b7d0(Iterator *, UnitList *);
SquadMember *__fastcall provisional_Iterate_06b7e0(Iterator *);
int __fastcall Random_NextLevelSeeded(int);
void *__fastcall BuildId_Get(void *);
int __fastcall provisional_sub_6dcb0(void *, int, int);
void __fastcall Unit_ToggleAlternateType(SquadMember *);
void __fastcall UnitPart_ResetMotion(UnitPart *);
void __fastcall Unit_RequestMove(SquadMember *, int, int, unsigned);
}
extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa1530(
    UnitList *input, int x, int y, int preserve, int team)
{
    int special=0;
    int index=0;
    if(x<=0) Game_Assert(521,path_x,condition_x);
    if(y<=0) Game_Assert(522,path_y,condition_y);
    if(x<g_mapWidth) {} else Game_Assert(523,path_width,condition_width);
    if(y<g_mapHeight) {} else Game_Assert(524,path_height,condition_height);
    unsigned request=PathRequest_NextId();
    UnitList_FilterByTeam(input,team);
    UnitList list;
    UnitList_Init(&list);
    Iterator iterator;
    provisional_sub_6b7d0(&iterator,input);
    SquadMember *unit;
    while((unit=provisional_Iterate_06b7e0(&iterator))!=0) {
        if(index++ & 1) provisional_ListInsert(&list,unit,unit->id,unit->teamIndex);
        else UnitList_Append(&list,(dr_uptr)unit,unit->id);
        if(unit->order==1) special=1;
    }
    int count=0, centerX=0, centerY=0, spread;
    provisional_sub_6b7d0(&iterator,&list);
    while((unit=provisional_Iterate_06b7e0(&iterator))!=0) {
        centerX+=unit->x;
        centerY+=unit->y;
        ++count;
    }
    if(count>0) {
        centerX/=count;
        centerY/=count;
        spread=(int)sqrt((double)count);
    }
    provisional_sub_6b7d0(&iterator,&list);
    while((unit=provisional_Iterate_06b7e0(&iterator))!=0) {
        int dx,dy;
        if(preserve) { dx=x+unit->x-centerX; dy=y+unit->y-centerY; }
        else { dx=x+Random_NextLevelSeeded(spread)-spread/2;
               dy=y+Random_NextLevelSeeded(spread)-spread/2; }
        dx=dx>1?dx:1;
        dx=dx<g_mapWidth-1?dx:g_mapWidth-1;
        dy=dy>1?dy:1;
        dy=dy<g_mapHeight-1?dy:g_mapHeight-1;
        Building *building=(Building *)BuildId_Get(&unit->sourceBuilding);
        if(building && (building->type->flags&0x400) &&
           !provisional_team_enabled[building->state]) continue;
        if(provisional_sub_6dcb0(unit->type,dx,dy)) {
            if(((unit->type->flags&0x2000) && unit->type->morphTargetType &&
                !provisional_sub_6dcb0(unit->type->morphTargetType,dx,dy)) ||
               (unit->morphUnitType && !provisional_sub_6dcb0(unit->morphUnitType,dx,dy)))
                Unit_ToggleAlternateType(unit);
        }
        if(special) unit->specialOrderFlag=1;
        else if(unit->queuedOrderType!=18) unit->queuedOrderType=0;
        for(UnitPart *part=unit->parts;part;part=part->next) UnitPart_ResetMotion(part);
        PlayerPath::markMove(unit, request);
        Unit_RequestMove(unit,dx,dy,request);
        unit->order=2;
        unit->orderTick=g_gameTick;
        unit->destinationX=dx;
        unit->destinationY=dy;
        unit->moveRequest=request;
        unit->field6c=0;
    }
    UnitList_Clear(&list);
}
