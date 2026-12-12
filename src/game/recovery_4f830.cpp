// GOG 2.1.0.46 DKREIGN.EXE [0x4f830, 0x4f899) (105 bytes).
// Aibuild_ClearAccount (provisional_sub_4f830, Aibuild.c).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Profile: vc42-squad

#include "retail_strings.h"

enum {
    AIBUILD_MAX_ACCOUNTS = 32
};

struct AibuildConstructionProgram {
    void *accounts[AIBUILD_MAX_ACCOUNTS];
};

struct AibuildTeam {
    unsigned char unknown00[0xf0];
    AibuildConstructionProgram *constructionProgram; // +0xf0
};

extern "C" {
extern const char g_aibuildClearAccountAssertTeam[];    // RVA 0x1d8d88 ("the_team")
extern const char g_aibuildClearAccountFile1[];         // RVA 0x1d8d94 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildClearAccountAssertProgram[]; // RVA 0x1d8db8 ("the_team->aibuild.construction_program")
extern const char g_aibuildClearAccountFile2[];         // RVA 0x1d8de0 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildClearAccountAssertRange[];   // RVA 0x1d8e04 ("(account_number >=0) && (account_number < AIBUILD_MAX_ACCOUNTS)")
extern const char g_aibuildClearAccountFile3[];         // RVA 0x1d8e44 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740

void __fastcall Aibuild_ClearAccount(AibuildTeam *theTeam, int accountNumber) {
    if (!theTeam) {
        DR_ASSERT_AT(5177, g_aibuildClearAccountFile1, g_aibuildClearAccountAssertTeam, "the_team");
    }
    if (!theTeam->constructionProgram) {
        DR_ASSERT_AT(
            5178,
            g_aibuildClearAccountFile2,
            g_aibuildClearAccountAssertProgram,
            "the_team->aibuild.construction_program");
    }
    if (accountNumber < 0 || accountNumber >= AIBUILD_MAX_ACCOUNTS) {
        DR_ASSERT_AT(
            5179,
            g_aibuildClearAccountFile3,
            g_aibuildClearAccountAssertRange,
            "(account_number >=0) && (account_number < AIBUILD_MAX_ACCOUNTS)");
    }

    theTeam->constructionProgram->accounts[accountNumber] = 0;
}
}
