// Complete control retained from commit 2b09a0e1d39a4dbd24903796f07ed2edc7dbf657.
// The provenance paragraph below describes that earlier independent recovery.
// C linkage and the report prototype agree with the current shared owner ABI.
// VC4.2 i386 bitfield layout and unsigned 32-bit keys are required.
extern "C" {
/* Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE,
   RVA [0x65780,0x65a34). Names and helper boundaries are provisional.
   Complete standalone C TU; VC4.2 i386 bitfield layout is required.
   No retained control body was available. See evidence.md for provenance. */
typedef struct SaveNode SaveNode;
struct SaveNode {
    unsigned key;
    unsigned handle;
    unsigned size : 20;
    unsigned tag : 8;
    unsigned mode : 2;
    unsigned color : 2;
    SaveNode *next;
    SaveNode *left;
    SaveNode *right;
    unsigned unknown18;
};
extern SaveNode *g_saveTreeHead, *g_saveTreeNil;
extern unsigned g_saveTreeCount;
extern const char *g_reportFile;
extern int g_reportLine;
extern char g_saveIndexSource[];
extern char g_saveDuplicatePointer[];
extern unsigned char __cdecl Game_Report(int category, const char *format, ...);

/* Rotations reload the key after writes because nodes may alias. */
#define SB_ROTATE(key_, parent_, result_) do { \
    SaveNode *child_; \
    if ((key_) < (parent_)->key) child_ = (parent_)->left; \
    else child_ = (parent_)->right; \
    if ((key_) < child_->key) { \
        (result_) = child_->left; \
        child_->left = (result_)->right; \
        (result_)->right = child_; \
    } else { \
        (result_) = child_->right; \
        child_->right = (result_)->left; \
        (result_)->left = child_; \
    } \
    if ((key_) < (parent_)->key) (parent_)->left = (result_); \
    else (parent_)->right = (result_); \
} while (0)

#define SB_SPLIT() do { \
    x->color = 1; \
    x->left->color = 0; \
    x->right->color = 0; \
    if (p->color) { \
        g->color = 1; \
        if ((block->key < p->key) != (block->key < g->key)) { \
            SB_ROTATE(block->key, g, x); \
        } \
        SB_ROTATE(block->key, gg, x); \
        x->color = 0; \
    } \
    g_saveTreeHead->right->color = 0; \
} while (0)

SaveNode *__fastcall SaveBlock_Index(SaveNode *block)
{
    SaveNode *x, *p, *g, *gg;
    block->color = 0;
    x = p = g = g_saveTreeHead;
    do {
        gg = g;
        g = p;
        p = x;
        if (block->key < x->key) x = x->left;
        else if (block->key > x->key) x = x->right;
        else {
            g_reportFile = g_saveIndexSource;
            g_reportLine = 209;
            Game_Report(128, g_saveDuplicatePointer);
            return 0;
        }
        if (x->left->color && x->right->color) SB_SPLIT();
    } while (x != g_saveTreeNil);
    block->right = g_saveTreeNil;
    block->left = g_saveTreeNil;
    if (block->key < p->key) p->left = block;
    else p->right = block;
    /* Retail keeps x == nil here; assigning x = block changes behavior. */
    SB_SPLIT();
    ++g_saveTreeCount;
    return block;
}

}
