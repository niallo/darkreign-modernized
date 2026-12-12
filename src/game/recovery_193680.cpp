// LP64 override for src/recovery_193680.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x193680, 0x193741) (193 bytes).
// Queue symbol: _NetSession_EnumSessionsCallback -> semantic name: NetSession_EnumSessionsCallback.
// Source unit: ActivLink/Net_session.c (callers at 0x191551 and 0x191631 pass 0x593680 as the
// ActivNet dpEnumSessions callback).
//
// When sessionDesc is NULL, signals enumeration completion by setting *enumDone = 1 and
// returns 1. Otherwise allocates and appends a copy of *sessionDesc to
// g_netSessionPendingEnumList, iterates g_netSessionEnumList updating any existing entry
// matching sessionDesc->karma (offset +0x0f), and if none matched allocates and appends a
// copy to g_netSessionEnumList. Always returns 1.

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0f];            // 0x00..0x0e
    unsigned short karma;                  // 0x0f..0x10 (session key compared on enum update)
    unsigned char body[0x4e];              // 0x11..0x5e (total 0x5f = 95 bytes)
};
#pragma pack(pop)

struct ActivList {
    unsigned int opaque[4];
};

struct ActivListIterator {
    unsigned int opaque[4];               // 16 bytes on stack
};

extern "C" {
extern ActivList g_netSessionEnumList;                        // 0x313f10 (_g_netSessionEnumList)
ActivList g_netSessionPendingEnumList = {};                 // 0x3140f8 (_g_netSessionPendingEnumList)

void * __fastcall Game_Allocate(unsigned int size);          // 0x26220 (@Game_Allocate@4)
void __fastcall ActivList_Append(ActivList *list, void *item); // 0x195c40 (@ActivList_Append@8)
void __fastcall ActivList_InitIterator(ActivListIterator *iter, ActivList *list); // 0x195ca0 (@ActivList_InitIterator@8)
void * __fastcall ActivList_First(ActivListIterator *iter);   // 0x195cf0 (@ActivList_First@4)
void * __fastcall ActivList_Next(ActivListIterator *iter);    // 0x195d50 (@ActivList_Next@4)

int __stdcall NetSession_EnumSessionsCallback(
    const NetSessionDescriptor *sessionDesc,
    unsigned int *timeOut,
    unsigned int flags,
    int *enumDone) {
    (void)timeOut;
    (void)flags;

    if (sessionDesc != 0) {
        int found = 0;
        NetSessionDescriptor *pendingCopy =
            (NetSessionDescriptor *)Game_Allocate(sizeof(NetSessionDescriptor));
        *pendingCopy = *sessionDesc;
        ActivList_Append(&g_netSessionPendingEnumList, pendingCopy);

        ActivListIterator iter;
        ActivList_InitIterator(&iter, &g_netSessionEnumList);
        NetSessionDescriptor *existing = (NetSessionDescriptor *)ActivList_First(&iter);
        while (existing != 0) {
            if (existing->karma == sessionDesc->karma) {
                *existing = *sessionDesc;
                found = 1;
            }
            existing = (NetSessionDescriptor *)ActivList_Next(&iter);
        }

        if (!found) {
            NetSessionDescriptor *enumCopy =
                (NetSessionDescriptor *)Game_Allocate(sizeof(NetSessionDescriptor));
            *enumCopy = *sessionDesc;
            ActivList_Append(&g_netSessionEnumList, enumCopy);
        }
    } else {
        *enumDone = 1;
    }

    return 1;
}
}
