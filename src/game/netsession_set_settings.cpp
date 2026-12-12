// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x192250, 0x192263) (19 bytes)
// Bound symbol: @NetSession_SetSettings@4
// Compiler profile: vc42-omit-frame-pointer (Visual C++ 4.2, /Oy)
//
// Copies a 28-byte (7-dword) NetSessionSettings block into the leading
// settings portion of g_netSessionConfig (RVA 0x313f28).

struct NetSessionSettings {
    unsigned int words[7];
};

extern "C" {
extern NetSessionSettings g_netSessionConfig; // RVA 0x313f28 (_g_netSessionConfig)

void __fastcall NetSession_SetSettings(const NetSessionSettings *settings);
}

void __fastcall NetSession_SetSettings(const NetSessionSettings *settings) {
    g_netSessionConfig = *settings;
}
