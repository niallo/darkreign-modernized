// Retail RVA 0x8c1f0 (105 bytes), queue symbol: provisional_sub_8c1f0

struct CpPriorityEntry {
    int words[3];
};

struct CpPriorityLevel {
    int reserved0;
    int reserved1;
    int entryCount;
    CpPriorityEntry *entries;
};

struct CpAccount {
    int levelCount;
    CpPriorityLevel *levels;
};

extern "C" {
void __fastcall Save_RegisterCpAccount(CpAccount *account);
void __fastcall Save_RegisterCpPriorityLevel(CpPriorityLevel *level);
void __fastcall Save_RegisterBlock(int flags, void *data, int blockType, int byteSize);
}

extern "C" void __fastcall Save_RegisterCpAccountTree(CpAccount *account) {
    int index = 0;

    if (account == 0) {
        return;
    }

    Save_RegisterCpAccount(account);
    Save_RegisterBlock(0, account, 0x7e, sizeof(CpAccount));
    Save_RegisterBlock(0, account->levels, 0x7d, account->levelCount * (int)sizeof(CpPriorityLevel));

    while (index < account->levelCount) {
        CpPriorityLevel *level = &account->levels[index];
        index++;
        Save_RegisterCpPriorityLevel(level);
        Save_RegisterBlock(0, level->entries, 0x87, level->entryCount * (int)sizeof(CpPriorityEntry));
    }
}
