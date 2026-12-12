/*
 * Clean-room reconstruction of RVA 0x4f990 (86 B, queue provisional_sub_4f990)
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 */

struct TableEntry {
    int id;
    int defaultValue;
    int currentValue;
};

struct TableResetContext {
    int reserved0;
    int mode;
    int count;
    TableEntry *entries;
};

extern "C" void __fastcall Table_ResetEntryValues(TableResetContext *ctx)
{
    int i;

    switch (ctx->mode) {
    case 1:
        for (i = 0; i < ctx->count; ++i) {
            ctx->entries[i].currentValue = ctx->entries[i].defaultValue;
        }
        break;
    case 2:
        for (i = 0; i < ctx->count; ++i) {
            ctx->entries[i].currentValue = 0;
        }
        break;
    }
}
