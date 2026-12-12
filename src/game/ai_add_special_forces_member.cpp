// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x8a370, 0x8a3b8) (72 bytes)
// Queue symbol: @Ai_AddSpecialForcesMember@8 (bound at RVA 0x8a370)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Legacy string bindings to rename in config/bindings.json:
// - _provisional_str_1eca90 -> _g_aiSpecialForcesInitExpr (RVA 0x1eca90)
// - _provisional_str_1ecaac -> _g_aiSpecialForcesInitAssertFile (RVA 0x1ecaac)
// - _provisional_str_1ecacc -> _g_aiSpecialForcesPtrExpr (RVA 0x1ecacc)
// - _provisional_str_1ecad0 -> _g_aiSpecialForcesPtrAssertFile (RVA 0x1ecad0)

#include "linklist.h"
#include "retail_strings.h"

struct AiSpecialForce {
    int unknownHeader;  // +0x00
    LinkList members;   // +0x04
};

extern "C" {
extern int g_aiSpecialForcesActive;                  // RVA 0x1eb7ec
extern const char g_aiSpecialForcesInitExpr[];       // RVA 0x1eca90
extern const char g_aiSpecialForcesInitAssertFile[]; // RVA 0x1ecaac
extern const char g_aiSpecialForcesPtrExpr[];        // RVA 0x1ecacc
extern const char g_aiSpecialForcesPtrAssertFile[];  // RVA 0x1ecad0

void __fastcall Game_Assert(int line, const char *file, const char *expression); // RVA 0x28740

void __fastcall Ai_AddSpecialForcesMember(AiSpecialForce *sf, void *member) {
    if (!g_aiSpecialForcesActive) {
        DR_ASSERT_FILE_AT(
            1723,
            g_aiSpecialForcesInitAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForcesInitExpr,
            "special_forces_initialised"
        );
    }

    if (!sf) {
        DR_ASSERT_FILE_AT(
            1724,
            g_aiSpecialForcesPtrAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForcesPtrExpr,
            "sf"
        );
    }

    List_Prepend(&sf->members, member);
}
}
