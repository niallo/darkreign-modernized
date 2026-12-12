#ifndef DR_IGIEVNT_ORDERS_H
#define DR_IGIEVNT_ORDERS_H

#include "unit.h"
#include "unitlist_layout.h"

extern "C" {
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int parameter);
void __fastcall provisional_Orders_c_routine_at_0xd3590(int team, const UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd33d0(int team, const UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd3210(int team, const UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd6280(int team, const UnitList *selection, int parameter);
void __fastcall provisional_Orders_c_routine_at_0xd6440(int team, const UnitList *selection);
void __fastcall Orders_QueueDefaultBehavior(int team, int behaviorA, int behaviorC, int behaviorB);
void __fastcall Gamemsg_Play(void *effect);

extern SquadMember *g_igiSelectedUnit;
extern UnitList g_igiSelectedUnits;
extern unsigned char g_igiSelectionCommonOrderParam;
extern int g_igiSelectionBehaviorA;
extern int g_igiSelectionBehaviorB;
extern int g_igiSelectionBehaviorC;
extern int g_viewTeam;
extern void *g_igiTrailErrorEffect;
}

#endif
