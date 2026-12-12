#pragma once

struct UnitType;

extern "C" {
int __fastcall Units_UnitTypeCount();
UnitType *__fastcall Units_GetUnitType(int i);
UnitType *__fastcall Units_FindUnitType(const char *name);
}
