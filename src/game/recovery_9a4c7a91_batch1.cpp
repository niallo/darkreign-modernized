// Recovery lane DRAIN-9a4c7a91-batch1 (vc42-squad units).
// Target: GOG 2.1.0.46 DKREIGN.EXE decoded (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// Profile: vc42-squad
//
// Units in this file:
// 1. [0xcf070, 0xcf09b) (43 B) - @Orders_ExecuteSpy@4 (queue: provisional_sub_cf070)
// 2. [0x11d8d0, 0x11d8e0) (16 B) - ?HighlightOverlay@MeBrushOvl@@QAEXXZ (queue: provisional_sub_11d8d0)
// 3. [0x19e2bd, 0x19e2ee) (49 B) - _Zlib_InflateFixedAlloc (binding: _Zlib_InflateFixedAlloc)
//
// Note: [0xb4a40, 0xb4a50) (16 B) is a truncated switch-dispatch header of
// @IgiEvnt_OnConfirmPopupZone@4 ([0xb4a40, 0xb4ba0), 352 B) caused by a stale
// interior claim at [0xb4a50, 0xb4a64); diagnosed as unresolved in result.json.

struct SpyOrderPacket {
    unsigned char pad00[0x06];
    unsigned char playerId;    // +0x06
    unsigned char pad07;       // +0x07
    int unitId;                // +0x08
    int targetId;              // +0x0c
    unsigned short tileX;      // +0x10
    unsigned short tileY;      // +0x12
};

struct OverlayInstance;

struct ZlibHuft {
    unsigned char exop;
    unsigned char bits;
    unsigned short pad;
    unsigned int base;
};

extern "C" {
void *__fastcall Resource_FindById(int resourceId); // RVA 0xcb4e0 (@Resource_FindById@4)
void __fastcall UnitAct_SetSpyOrder(
    int unitId,
    int playerId,
    void *target,
    int tileX,
    unsigned short tileY); // RVA 0xa1950 (@UnitAct_SetSpyOrder@20)

void __fastcall Ovl_SetHighlightDisplay(OverlayInstance *overlay); // RVA 0x771b0 (@Ovl_SetHighlightDisplay@4)

ZlibHuft g_zlibFixedMem[530] = {}; // RVA 0x3163e8 (_g_zlibFixedMem)
}

// GOG 2.1.0.46 DKREIGN.EXE [0xcf070, 0xcf09b) (43 bytes).
// Queue provisional symbol: provisional_sub_cf070.
extern "C" void __fastcall Orders_ExecuteSpy(SpyOrderPacket *order) {
    void *target = Resource_FindById(order->targetId);
    if (target != 0) {
        UnitAct_SetSpyOrder(order->unitId, order->playerId, target, order->tileX, order->tileY);
    }
}

// GOG 2.1.0.46 DKREIGN.EXE [0x11d8d0, 0x11d8e0) (16 bytes).
// Source unit: D:\Dev\Projects\DarkReign\MapEditor\MeBrushOvl.cpp
// Queue provisional symbol: provisional_sub_11d8d0.
class MeBrushOvl {
public:
    unsigned char pad00[0x1a8];
    OverlayInstance *overlay; // +0x1a8

    void HighlightOverlay();
};

void MeBrushOvl::HighlightOverlay() {
    if (overlay != 0) {
        Ovl_SetHighlightDisplay(overlay);
    }
}

// GOG 2.1.0.46 DKREIGN.EXE [0x19e2bd, 0x19e2ee) (49 bytes).
// Binding: _Zlib_InflateFixedAlloc.
// Retail was compiled unoptimized (/Od) in zlib; under vc42-squad (/O2) this is
// behaviorally identical: subtracts items from *opaque and returns &g_zlibFixedMem[*opaque].
extern "C" void *__cdecl Zlib_InflateFixedAlloc(int *opaque, unsigned int items, unsigned int size) {
    *opaque -= (int)(items + size - size);
    return &g_zlibFixedMem[*opaque];
}
