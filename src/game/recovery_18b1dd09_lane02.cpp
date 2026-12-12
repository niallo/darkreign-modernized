// GOG 2.1.0.46 DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// Canonical recovery for drain pass 1796393820611095000-18b1dd09 lane02; VC4.2 vc42-squad profile.
// Note: 0x198bc8 (_Zlib_DefaultFree) is held due to /Od prologue stack-slot divergence in runtime_verify.

extern "C" {
// RVA 0x172120 (1 B): installed as the serial screen's idle callback.
void __cdecl MultiMenu_SerialIdle() {}

// RVA 0x313e08, canonical binding: optional no-argument network event callback.
extern void (__cdecl *g_netEventCallback)();
// RVA 0x18ee90 (12 B).
void __fastcall Net_InvokeKickCallback()
{
    if (g_netEventCallback) g_netEventCallback();
}

void __fastcall NetSlot_Reset(int slot); // claimed RVA 0x18ff90
// RVA 0x1927d0: sets _g_netSessionPlayersChanged (RVA 0x313f20) to 1.
void __fastcall Net_MarkPlayersChanged();
// RVA 0x1901c0 (10 B): reset the slot before notifying the session.
void __fastcall NetSlot_RemovePlayer(int slot)
{
    NetSlot_Reset(slot);
    Net_MarkPlayersChanged();
}

// MSVCRT import thunk at RVA 0xd8b10 (jmp DWORD PTR [__imp__calloc]).
#ifndef DR_PORT_NATIVE
void * __cdecl calloc(unsigned items, unsigned size);
#endif
// RVA 0x198b95 (51 B): zlib 1.0.4 zcalloc; opaque participates only in a no-op.
void * __cdecl Zlib_DefaultAlloc(void *opaque, unsigned items, unsigned size)
{
    (void)opaque;
    return calloc(items, size);
}
}

// Primary UiListNode vtable slot +4; no state access or stack arguments.
// Original method names unknown; class identities established by the vtable owners.
class IpxSessionListItem {
public:
    void Idle();
};
// RVA 0x172870 (1 B); queue provenance provisional_sub_172870.
void IpxSessionListItem::Idle() {}

class ActiveNetServerListItem {
public:
    void Idle();
};
// RVA 0x175950 (1 B); queue provenance provisional_sub_175950.
void ActiveNetServerListItem::Idle() {}

// UiBitmap's three-slot vtable is documented at RVA 0x1b2788.
// Slot +8 is Release (also used by UiFourStateIcon::ReleaseBitmaps).
// Only the receiver prefix and the owned bitmap are needed by these methods.
class UiBitmap {
public:
    virtual void ReservedFirst();
    virtual void ReservedSecond();
    virtual void Release();
    unsigned char imageState[0x2c];
};

class TiStatic {
public:
    unsigned char controlAndTextState[0x58];
    UiBitmap image;
    void ReleaseBitmap();
};
// RVA 0x1a7cb0 (9 B); queue provenance provisional_sub_1a7cb0.
// Shared by TiStatic and UiBitmapPanel primary vtables, slot +0x24.
void TiStatic::ReleaseBitmap() { image.Release(); }

class TiDynamicText {
public:
    unsigned char controlAndTextState[0x5c];
    UiBitmap image;
    void ReleaseBitmap();
};
// RVA 0x1a84f0 (9 B); queue provenance provisional_sub_1a84f0.
void TiDynamicText::ReleaseBitmap() { image.Release(); }

class TiPanel {
public:
    unsigned char containerAndFrameState[0x4c];
    UiBitmap backgroundBitmap;
    void ReleaseBitmap();
};
// RVA 0x1ad7e0 (9 B); queue provenance provisional_sub_1ad7e0.
// Also shared by derived panel/window primary vtables.
void TiPanel::ReleaseBitmap() { backgroundBitmap.Release(); }
