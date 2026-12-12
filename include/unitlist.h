#pragma once

struct UnitList;

#ifdef __cplusplus
extern "C" {
#endif
void __fastcall UnitList_Init(struct UnitList *list);
void __fastcall UnitList_Reset(struct UnitList *list);
void __fastcall UnitList_Clear(struct UnitList *list);
#include "dr_types.h"
void __fastcall UnitList_Append(struct UnitList *list, dr_uptr field0, unsigned field4);
unsigned __fastcall UnitList_GetCount(const struct UnitList *list);
#ifdef __cplusplus
}
#endif
