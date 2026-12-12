// LP64 override for src/recovery_195930.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Retail RVA: 0x195930 (41 bytes, [0x195930, 0x195959))
// Provisional queue symbol: provisional_sub_195930
// Semantic role: Resets the network server list poll timer/interval and reinitializes g_netServerList.

struct ActivList {
    void* head;
    void* tail;
    int count;
};

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void __fastcall ActivList_Clear(ActivList* list);
void __fastcall ActivList_Init(ActivList* list);

ActivList g_netIgnoreList{};
ActivList g_netSessionEnumList{};
ActivList g_netSessionEnumPlayerList{};
ActivList g_netSessionPlayerList{};
ActivList g_netServerList = {};
extern unsigned int g_netServerLastPollTime;
extern unsigned int g_netServerPollInterval;
}

extern "C" void __cdecl NetServerList_Reset(void) {
    g_netServerLastPollTime = timeGetTime();
    g_netServerPollInterval = 2000;
    ActivList_Clear(&g_netServerList);
    ActivList_Init(&g_netServerList);
}
