// LP64 override for src/recovery_1920b0.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1920b0, 0x1920d3) (35 bytes).
// Queue provenance: provisional_sub_1920b0.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// assertion at line 1422 on "session" (0x2110d0).
// Returns session->extraFlags & 0x4 (+0x4f).

#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x4f];
    unsigned int extraFlags; // +0x4f..+0x52
};
#pragma pack(pop)

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_netSessionSourcePath[];    // 0x210b6c (_g_netSessionSourcePath)
extern const char g_netSessionAssertSession[]; // 0x2110d0 (_g_netSessionAssertSession)

unsigned int __fastcall NetSession_HasExtraFlag4(const NetSessionDescriptor *session) {
    if (!session) {
        DR_ASSERT_FILE_AT(
            1422,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionAssertSession,
            "session");
    }
    return session->extraFlags & 0x4;
}
}
