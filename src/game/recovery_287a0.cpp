// Retail RVA: 0x287a0 (size 52 B)
// Queue symbol: @provisional_sub_287a0@0

#include "retail_strings.h"

extern "C" void* g_msgMessage;
extern "C" char g_strCheatDebugMode[];
extern "C" void __cdecl GameMsg_PostFormatted(void* msgContext, const char* senderName, const char* messageText);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* first, const char* second);
extern "C" void __cdecl IgiEvnt_EnableDebugMode(void);

extern "C" void __fastcall Chat_PostMessageAndCheckCheat(void* unusedContext, const char* senderName, const char* messageText) {
    (void)unusedContext;
    GameMsg_PostFormatted(g_msgMessage, senderName, messageText);
    if (_stricmp(messageText, DR_STR(g_strCheatDebugMode, "thisisnotalovesong")) == 0) {
        IgiEvnt_EnableDebugMode();
    }
}
