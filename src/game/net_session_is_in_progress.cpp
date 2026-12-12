// LP64 override for src/net_session_is_in_progress.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x192080, 0x1920a3) (35 bytes).
// Provisional queue symbol: provisional_sub_192080.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 1412 (0x584), asserting "session" (0x2110d0).
// Caller evidence (0x16146a, 0x172a40, 0x175530): returns bit 0 of
// NetSessionDescriptor::extraFlags (+0x4f), indicating whether the session is
// currently in progress ("In Progress ..." vs "Waiting for Players ...").
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include <stddef.h>
#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x4f]; // +0x00..+0x4e
    unsigned int extraFlags;   // +0x4f..+0x52
};
#pragma pack(pop)

DR_I386_SIZE_CHECK(DrNetSessionExtraFlagsOffsetCheck, offsetof(NetSessionDescriptor, extraFlags) == 0x4f);

extern "C" {

extern const char g_netSessionSourcePath[];    // 0x210b6c
extern const char g_netSessionAssertSession[]; // 0x2110d0 ("session")

void __fastcall Game_Assert(int line, const char *file, const char *condition); // 0x28740

int __fastcall NetSession_IsInProgress(const NetSessionDescriptor *session) {
    if (!session) {
        DR_ASSERT_AT(1412, g_netSessionSourcePath, g_netSessionAssertSession, "session");
    }
    return session->extraFlags & 1;
}

}
