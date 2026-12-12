#pragma once

#include "unit_id_handle.h"

extern "C" {
void __fastcall UnitId_Set(UnitId *uid, SquadMember *unit);
int __fastcall UnitId_IsValid(UnitId *uid);
SquadMember *__fastcall UnitId_GetUnit(UnitId *uid);
int __fastcall UnitId_GetId(UnitId *uid);
}
