// Retail function Mlstring_Close (@Mlstring_Close@0, provisional_sub_40d10)
// GOG 2.1.0.46 DKREIGN.EXE decoded [0x40d10, 0x40dcc) (188 bytes).
// Frees all untagged (tag == 0) MlstringTable entries from g_mlstringTables
// while preserving tagged tables in their original list order.

struct MlstringEntry;

struct MlstringTable {
    int tag;
    int count;
    unsigned char *storage;
    MlstringEntry *entries;
    MlstringTable *next;
};

extern "C" {
extern MlstringTable *g_mlstringTables;
void __fastcall Game_FreeSlot(void *slot);
}

extern "C" void __fastcall Mlstring_Close() {
    if (g_mlstringTables) {
        MlstringTable *table = g_mlstringTables;
        g_mlstringTables = 0;
        while (table) {
            MlstringTable *next = table->next;
            table->next = 0;
            if (table->tag) {
                table->next = g_mlstringTables;
                g_mlstringTables = table;
            } else {
                if (table->storage)
                    Game_FreeSlot(&table->storage);
                if (table->entries)
                    Game_FreeSlot(&table->entries);
                Game_FreeSlot(&table);
            }
            table = next;
        }
        table = g_mlstringTables;
        g_mlstringTables = 0;
        while (table) {
            MlstringTable *next = table->next;
            table->next = g_mlstringTables;
            g_mlstringTables = table;
            table = next;
        }
    }
}
