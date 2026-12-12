// LP64 override for src/recovery_186420.cpp (RVA 0x186420, Shell_FreeResourceTree).
// Matches ArchiveNode layout from src/archive_load_182da0.cpp (payload at +0x118 on LP64).

struct ShellResourceNode {
#ifdef DR_PORT_LP64
    unsigned char type;
    unsigned char pad_01[3];
    char *menuItems[32];
    long textStartPos;
    long textLength;
    void *data;
    int childCount;
    ShellResourceNode *children[32];
    ShellResourceNode *parent;
#else
    unsigned char pad00[0x8C];
    void* data;
    int childCount;
    ShellResourceNode* children[1];
#endif
};

extern "C" {
void __fastcall Game_FreeSlot(void* slotPtr);

void __fastcall Shell_FreeResourceTree(ShellResourceNode* node) {
    if (node) {
        if (node->data) {
            Game_FreeSlot(&node->data);
        }
        for (int i = 0; i < node->childCount; ++i) {
            Shell_FreeResourceTree(node->children[i]);
        }
        Game_FreeSlot(&node);
    }
}
}
