// LP64 override for src/recovery_18b890.cpp (RedSmk_AttachPrimarySurface, RVA 0x18b890).
// Fixes LP64 pointer truncation (src/recovery_18b890.cpp declared `pixels` as 32-bit `int`).

#include "dr_types.h"

struct RedSmk_Handle {
    dr_ulong32 field_00;
    dr_ulong32 width;
    dr_ulong32 height;
};

typedef unsigned long (__stdcall *SmackCopyToBufferFn)(
    RedSmk_Handle *smk,
    unsigned long destX,
    unsigned long destY,
    unsigned long pitch,
    unsigned long height,
    void *surface,
    unsigned long flags);

extern "C" {
extern SmackCopyToBufferFn const g_smackerCopyToBuffer;

unsigned long __fastcall RedSmk_AttachPrimarySurface(
    unsigned char *pixels,
    int pitch,
    int height,
    RedSmk_Handle *smk) {
    unsigned long destX = (640UL - smk->width) >> 1;
    unsigned long destY = (480UL - smk->height) >> 1;
    return g_smackerCopyToBuffer(
        smk, destX, destY,
        static_cast<unsigned long>(pitch),
        static_cast<unsigned long>(height),
        pixels, 0);
}
}
