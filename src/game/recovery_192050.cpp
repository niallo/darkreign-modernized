// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x192050, 0x192076) (38 bytes).
// Queue provenance: provisional_sub_192050.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// assertion at line 1392 on "session" (0x2110d0).
// Returns 1 when neither bit 0x08 nor 0x10 is set in session->flags (+0x15), else 0.

#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x15];
    unsigned short flags; // +0x15..+0x16
};
#pragma pack(pop)

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_netSessionSourcePath[];    // 0x210b6c (_g_netSessionSourcePath)
extern const char g_netSessionAssertSession[]; // 0x2110d0 (_g_netSessionAssertSession)

int __fastcall NetSession_IsJoinable(const NetSessionDescriptor *session) {
    if (!session) {
        DR_ASSERT_FILE_AT(
            1392,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionAssertSession,
            "session");
    }
    return (session->flags & 0x18) == 0;
}
}
