// LP64 override for src/redsmk_18b6f0.cpp (RedSmk_CreateAnimControl).
// Preserves 64-bit pointer parameters (param1=path, param2=buffer) across the
// arm64 calling convention into RedWin_CreateControl.
#include "dr_types.h"

extern "C" {
void *__fastcall RedWin_CreateControl(
    unsigned int classTag,
    void *parent,
    int style,
    int x,
    int y,
    int width,
    int height,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4);
}

extern "C" void *__fastcall RedSmk_CreateAnimControl(
    void *parent,
    int style,
    int x,
    int y,
    int width,
    int height,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4)
{
    return RedWin_CreateControl(
        0x414e494d,
        parent,
        style,
        x,
        y,
        width,
        height,
        param1,
        param2,
        param3,
        param4);
}
