// GOG 2.1.0.46 DKREIGN.EXE RVA [0x4f9f0,0x4fad7).
// Names and views are provisional. Only the accessed fields have evidence.
// Caller RVA 0x11f93 passes the slots in ECX, signed index in EDX,
// and account on the stack. The routine ends in RET 4.
struct EntryView {
    int unknown;
    int initial;
    int current;
};
struct NodeView {
    int unknown;
    int kind;
    int count;
    EntryView *entries;
};
struct AccountView {
    int count;
    NodeView *nodes;
};
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char slotsCondition[] = "construction_program";
extern const char accountCondition[] = "account";
extern const char indexCondition[] = "(account_number >=0) && (account_number < AIBUILD_MAX_ACCOUNTS)";
extern const char slotsFile[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char accountFile[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char indexFile[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";

void __fastcall provisional_sub_4f9f0(AccountView **construction_program,
                                     int account_number, AccountView *account) {
    int i, j;
    NodeView *node;
    if (!construction_program)
        Game_Assert(5281, slotsFile, slotsCondition);
    if (!account)
        Game_Assert(5282, accountFile, accountCondition);
    if (account_number < 0 || account_number >= 32)
        Game_Assert(5283, indexFile, indexCondition);
    construction_program[account_number] = account;
    for (i = 0; i < account->count; ++i) {
        node = &account->nodes[i];
        switch (node->kind) {
        case 1: {
            for (j = 0; j < node->count; ++j)
                node->entries[j].current = node->entries[j].initial;
            break;
        }
        case 2: {
            for (j = 0; j < node->count; ++j)
                node->entries[j].current = 0;
            break;
        }
        }
    }
}
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x4fae0,0x4fb25).
// Provisional name and void return; no direct retail caller found.
// The neighboring admitted routine supplies the pointer-slot view.
extern "C" {
extern const char clearSlotsCondition[] = "construction_program";
extern const char clearIndexCondition[] = "(account_number >=0) && (account_number < AIBUILD_MAX_ACCOUNTS)";
extern const char retail_source_path_001d8fc4[];
extern const char retail_source_path_001d9028[];
void __fastcall provisional_sub_4fae0(AccountView **construction_program,
                                     int account_number) {
    if (!construction_program)
        Game_Assert(5306, retail_source_path_001d8fc4, clearSlotsCondition);
    if (account_number < 0 || account_number >= 32)
        Game_Assert(5307, retail_source_path_001d9028, clearIndexCondition);
    construction_program[account_number] = 0;
}
}
