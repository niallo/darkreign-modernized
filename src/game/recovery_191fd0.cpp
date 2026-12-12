// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x191fd0, 0x191ff0) (32 bytes).
// Queue symbol: provisional_sub_191fd0.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 1333 (0x535).
// Asserts session != NULL and returns pointer to session->name (offset +0x17).

#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x13]; // +0x00..+0x12
    short playerCount;          // +0x13..+0x14
    unsigned char pad[2];       // +0x15..+0x16
    char name[1];               // +0x17
};
#pragma pack(pop)

extern "C" {

extern const char g_netSessionSourcePath[];    // RVA 0x210b6c
extern const char g_netSessionAssertSession[]; // RVA 0x2110d0 ("session")

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

const char * __fastcall NetSession_GetName(const NetSessionDescriptor *session) {
    if (!session) {
        DR_ASSERT_AT(1333, g_netSessionSourcePath, g_netSessionAssertSession, "session");
    }
    return session->name;
}

}
