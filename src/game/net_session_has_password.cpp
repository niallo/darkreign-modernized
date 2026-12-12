// LP64 override for src/net_session_has_password.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// (decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x192020, 0x192046) (38 bytes)
// Queue symbol: provisional_sub_192020 -> @NetSession_HasPassword@4
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 1373 (0x55d), assertion condition "session" (0x2110d0).
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Asserts that the NetSessionDescriptor pointer is non-null, then returns 1 if
// its packed passwordChecksum field (+0x41) is non-zero, or 0 otherwise.

#include "retail_strings.h"

typedef unsigned int U32;

#pragma pack(push, 1)
struct NetSessionDescriptor {
    unsigned char header[0x0d];            // +0x00..+0x0c
    unsigned short sessionType;            // +0x0d..+0x0e
    unsigned short currentPlayers;         // +0x0f..+0x10
    unsigned short maxPlayers;             // +0x11..+0x12
    unsigned short karma;                  // +0x13..+0x14
    short flags;                           // +0x15..+0x16
    char sessionName[0x20];                // +0x17..+0x36
    unsigned char reservedAfterName[0x0a]; // +0x37..+0x40
    U32 passwordChecksum;                  // +0x41..+0x44
    unsigned char reservedMid[0x0a];       // +0x45..+0x4e
    U32 extraFlags;                        // +0x4f..+0x52
    unsigned char tail[0x0c];              // +0x53..+0x5e
};
#pragma pack(pop)

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_netSessionSourcePath[];   // 0x210b6c
extern const char g_netSessionAssertSession[]; // 0x2110d0

int __fastcall NetSession_HasPassword(const NetSessionDescriptor *session) {
    if (!session) {
        DR_ASSERT_FILE_AT(
            1373,
            g_netSessionSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c",
            g_netSessionAssertSession,
            "session");
    }
    return session->passwordChecksum != 0;
}
}
