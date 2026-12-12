// GOG 2.1.0.46 DKREIGN.EXE [0x4fbd0, 0x4fc43) (115 bytes).
// Aibuild_FreeAccount (provisional_sub_4fbd0, Aibuild.c).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Profile: vc42-squad

#include "retail_strings.h"

struct AibuildAccountEntry {
    int unknown00;
    int unknown04;
    int unknown08;
    void *payload; // +0x0c
};

struct AibuildAccount {
    int entryCount;               // +0x00
    AibuildAccountEntry *entries; // +0x04
};

extern "C" {
extern const char g_aibuildReplaceAccountAssertFreeAccount[]; // RVA 0x1d90ec ("account")
extern const char retail_source_path_001d90f4[];              // RVA 0x1d90f4 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall Game_FreeSlot(void **slot);                                // RVA 0x262e0

void __fastcall Aibuild_FreeAccount(AibuildAccount *account) {
    if (!account) {
        DR_ASSERT_AT(5370, retail_source_path_001d90f4, g_aibuildReplaceAccountAssertFreeAccount, "account");
    }

    if (account->entries) {
        for (int index = 0; index < account->entryCount; ++index) {
            if (account->entries[index].payload) {
                Game_FreeSlot(&account->entries[index].payload);
            }
        }
        Game_FreeSlot((void **)&account->entries);
    }

    Game_FreeSlot((void **)&account);
}
}
