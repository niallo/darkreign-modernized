// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x53c10. Provisional ABI and field names.
struct UnitInsertNode { void *value; unsigned id; UnitInsertNode *next; };
struct UnitInsertList { unsigned count; UnitInsertNode *head; UnitInsertNode *tail; };
extern "C" {
extern UnitInsertNode *g_unitListFreeList;
extern unsigned g_unitListAllocatedCount;
extern const char g_unitListAllocFile[];
extern const char g_unitListAllocCondition[];
extern const char *g_errorFile;
extern int g_errorLine;
void *__fastcall Unit_FindByIdAndTeam(unsigned, int);
void *__fastcall Game_Allocate(unsigned);
void __cdecl Game_Error(int, const char *, ...);
void __fastcall provisional_ListInsert(UnitInsertList *list, void *value, unsigned id, int group) {
    if (!value) {
        value = Unit_FindByIdAndTeam(id, group);
        if (!value) return;
    }
    UnitInsertNode *node;
    if (g_unitListFreeList) {
        node = g_unitListFreeList;
        g_unitListFreeList = node->next;
    } else {
        node = (UnitInsertNode *)Game_Allocate(sizeof(UnitInsertNode));
        if (!node) {
            g_errorFile = g_unitListAllocFile;
            g_errorLine = 31;
            Game_Error(3, g_unitListAllocCondition);
        }
        ++g_unitListAllocatedCount;
    }
    node->id = id;
    node->value = value;
    node->next = list->head;
    list->head = node;
    if (!list->tail) list->tail = node;
    ++list->count;
}
}
