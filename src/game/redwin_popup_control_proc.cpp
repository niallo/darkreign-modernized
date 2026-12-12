// LP64 override for src/redwin_popup_control_proc.cpp (Redwin_PopupControlProc, 'POPP', RVA 0x179720).
// Uses canonical LP64 RedwinControlBase from port/include_overrides/redwin.h:
//   imageChunk stored in base.fontHandle (+0x30, i386 +0x20)
//   drawX..drawHeight at +0x68..+0x74 (i386 +0x40..+0x4c)
//   exitCode/userData stored in base.notifyCallback (+0x88, i386 +0x60)
//   resourceSlot at +0x98 (i386 +0x68, right after RedwinControlBase).

#include <stddef.h>
#include "redwin.h"

struct RedwinPopupImageChunk {
    unsigned char header[0x0c];
    unsigned short width;   // +0x0c
    unsigned short height;  // +0x0e
};

struct RedwinPopupControl {
    RedwinControlBase base; // +0x00 .. +0x97 (LP64)
    void *resourceSlot;     // +0x98 (LP64) / +0x68 (i386)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(RedwinPopupControl, base.fontHandle) == 0x30, "POPP imageChunk LP64 offset");
static_assert(offsetof(RedwinPopupControl, base.drawX) == 0x68, "POPP drawX LP64 offset");
static_assert(offsetof(RedwinPopupControl, base.notifyCallback) == 0x88, "POPP userData LP64 offset");
static_assert(offsetof(RedwinPopupControl, resourceSlot) == 0x98, "POPP resourceSlot LP64 offset");
#endif

extern "C" {
void __fastcall Game_FreeSlot(void **slot); // RVA 0x262e0
void __fastcall Redwin_BlitImage(void *imageChunk, int drawX, int drawY,
    int drawWidth, int drawHeight, int srcX, int srcY); // RVA 0x188e10
void *__fastcall Redwin_LoadResource(const char *resourceName,
    unsigned long extensionTag, int flags); // RVA 0x18c210
void *__fastcall Redwin_FindChunk(void *resourceData,
    unsigned long chunkTag); // RVA 0x18c360

int __fastcall Redwin_PopupControlProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    RedwinPopupControl *control = (RedwinPopupControl *)controlInstance;

    switch (message & 0xffff) {
    case 0x01:
        {
            control->resourceSlot = Redwin_LoadResource((const char *)param1, 0x2e464c54, 0);
            RedwinPopupImageChunk *chunk = (RedwinPopupImageChunk *)Redwin_FindChunk(control->resourceSlot, 0x5049584c);
            control->base.fontHandle = (unsigned long)(dr_uptr)chunk;
            if (chunk != 0) {
                int width = chunk->width;
                int height = chunk->height;
                control->base.drawWidth = width;
                control->base.drawHeight = height;
                control->base.drawX = 320 - width / 2;
                control->base.drawY = 240 - height / 2;
            }
        }
        break;
    case 0x02:
        if (control->resourceSlot != 0) {
            Game_FreeSlot(&control->resourceSlot);
        }
        control->resourceSlot = 0;
        break;
    case 0x10:
        if (control->base.fontHandle != 0) {
            Redwin_BlitImage((void *)(dr_uptr)control->base.fontHandle,
                control->base.drawX, control->base.drawY,
                control->base.drawWidth, control->base.drawHeight, 0, 0);
        }
        break;
    case 0x30:
        control->base.notifyCallback = (void *)(dr_uptr)param1;
        break;
    }

    return Redwin_DefaultControlProc(controlInstance, message,
        param1, param2, param3, param4);
}
}
