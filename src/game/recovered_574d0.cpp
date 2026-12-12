// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x574d0,0x57546).
// Provisional ABI/layout: only the observed list links are described.
struct provisional_node_21b830 {
    provisional_node_21b830 *previous;
    provisional_node_21b830 *next;
};
extern "C" {
extern int provisional_global_21b82c;
extern int provisional_global_21b828;
provisional_node_21b830 *provisional_global_21b830 = {};
void __fastcall Save_RegisterBlock(int, void *, int, int);
void __fastcall Save_RegisterPointer(void *, void *, int);
void __fastcall Save_RegisterPointerPair(provisional_node_21b830 *);

void __fastcall provisional_sub_574d0() {
    Save_RegisterBlock(1, &provisional_global_21b82c, 3, 4);
    Save_RegisterBlock(1, &provisional_global_21b828, 3, 4);
    Save_RegisterPointer(&provisional_global_21b830,
                          provisional_global_21b830, 0x2e);
    Save_RegisterBlock(1, &provisional_global_21b830, 1, 4);
    provisional_node_21b830 *node = provisional_global_21b830;
    while (node) {
        Save_RegisterPointerPair(node);
        Save_RegisterBlock(0, node, 0x2e, 0x604);
        node = node->next;
    }
}
}
