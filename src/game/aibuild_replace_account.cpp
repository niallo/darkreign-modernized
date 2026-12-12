#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x4f720, 0x4f825) (261 B)
// Queue symbol: provisional_sub_4f720
// Source unit: D:\Dev\Projects\DarkReign\Aibuild.c (lines 5149-5152, plus
// inlined account-free helper at line 5370).
// Replaces the_team->aibuild.construction_program[account_number] with account,
// freeing the previous account's node entry arrays, node array, and struct.

enum {
    AIBUILD_MAX_ACCOUNTS = 32
};

struct AibuildAccountEntry {
    int unknown00;
    int initial;
    int current;
};

struct AibuildAccountNode {
    int unknown00;
    int kind;
    int count;
    AibuildAccountEntry *entries;
};

struct AibuildAccount {
    int count;
    AibuildAccountNode *nodes;
};

struct AibuildTeamState {
    unsigned char unknown00[0xf0];
    AibuildAccount **construction_program;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);

extern const char retail_source_path_001d8c88[];
extern const char retail_source_path_001d8cd4[];
extern const char retail_source_path_001d8d38[];
extern const char retail_source_path_001d8d64[];
extern const char retail_source_path_001d90f4[];

extern const char g_aibuildReplaceAccountAssertTheTeam[];
extern const char g_aibuildReplaceAccountAssertConstructionProgram[];
extern const char g_aibuildReplaceAccountAssertAccountNumberRange[];
extern const char g_aibuildReplaceAccountAssertAccount[];
extern const char g_aibuildReplaceAccountAssertFreeAccount[];

static void __inline Aibuild_FreeAccount(AibuildAccount *account) {
    int i;
    if (!account)
        DR_ASSERT_AT(5370, retail_source_path_001d90f4, g_aibuildReplaceAccountAssertFreeAccount, "account");
    if (account->nodes) {
        for (i = 0; i < account->count; ++i) {
            if (account->nodes[i].entries)
                Game_FreeSlot(&account->nodes[i].entries);
        }
        Game_FreeSlot(&account->nodes);
    }
    Game_FreeSlot(&account);
}

void __fastcall Aibuild_ReplaceAccount(
    AibuildTeamState *the_team,
    int account_number,
    AibuildAccount *account) {
    if (!the_team)
        DR_ASSERT_AT(5149, retail_source_path_001d8c88, g_aibuildReplaceAccountAssertTheTeam, "the_team");
    if (!the_team->construction_program)
        DR_ASSERT_AT(5150, retail_source_path_001d8cd4, g_aibuildReplaceAccountAssertConstructionProgram, "the_team->aibuild.construction_program");
    if (account_number < 0 || account_number >= AIBUILD_MAX_ACCOUNTS)
        DR_ASSERT_AT(5151, retail_source_path_001d8d38, g_aibuildReplaceAccountAssertAccountNumberRange, "(account_number >=0) && (account_number < AIBUILD_MAX_ACCOUNTS)");
    if (!account)
        DR_ASSERT_AT(5152, retail_source_path_001d8d64, g_aibuildReplaceAccountAssertAccount, "account");

    Aibuild_FreeAccount(the_team->construction_program[account_number]);
    the_team->construction_program[account_number] = account;
}
}
