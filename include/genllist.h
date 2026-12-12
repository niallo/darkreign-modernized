#pragma once
#include "genllist_types.h"
extern "C" {
#include "dr_types.h"
int __fastcall GLL_InsertBefore(GenList *gll, dr_iptr data);
void __fastcall GLL_SetPosition(GenList *gll, int position);
dr_iptr __fastcall provisional_sub_6a7a0(GenList *gll);
}
