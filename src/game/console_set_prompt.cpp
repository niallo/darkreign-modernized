// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x95290, 0x952a2) (18 bytes)
// Legacy binding: @credits_helper_08@4
// Semantic symbol: @Console_SetPrompt@4
// Compiler profile: vc42-squad (Visual C++ 4.2)
//
// Copies up to 10 characters from promptText into g_consolePrompt
// (RVA 0x30cd38) via MSVCRT strncpy (__imp__strncpy at RVA 0x3686e4).

#include <string.h>

extern "C" {
extern char g_consolePrompt[10]; // RVA 0x30cd38 (_g_consolePrompt)

void __fastcall Console_SetPrompt(const char *promptText);
}

void __fastcall Console_SetPrompt(const char *promptText) {
    strncpy(g_consolePrompt, promptText, 10);
}
