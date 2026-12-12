// Clean-room reconstruction of retail routine at RVA 0x199fd8 (provisional sub_199fd8)
// Extent: [0x199fd8, 0x19a189) (433 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 pqdownheap (trees.c), compiled __cdecl.
// No external callees or data relocations (0 relocations).
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave; ret).

enum {
    ZLIB_L_CODES   = 286,
    ZLIB_D_CODES   = 30,
    ZLIB_BL_CODES  = 19,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS  = 15
};

struct zlib_ct_data {
    union {
        unsigned short freq;
        unsigned short code;
    } fc;
    union {
        unsigned short dad;
        unsigned short len;
    } dl;
};

struct zlib_static_tree_desc {
    const zlib_ct_data *static_tree;
    const int *extra_bits;
    int extra_base;
    int elems;
    int max_length;
    int max_code;
};

struct zlib_tree_desc {
    zlib_ct_data *dyn_tree;
    int max_code;
    zlib_static_tree_desc *stat_desc;
};

struct deflate_state {
    unsigned char pad_00[0x88];
    zlib_ct_data dyn_ltree[ZLIB_HEAP_SIZE];         // +0x0088 (0x8f4 bytes)
    zlib_ct_data dyn_dtree[2 * ZLIB_D_CODES + 1];   // +0x097c (0x0f4 bytes)
    zlib_ct_data bl_tree[2 * ZLIB_BL_CODES + 1];    // +0x0a70 (0x09c bytes)
    zlib_tree_desc l_desc;                          // +0x0b0c (0x00c bytes)
    zlib_tree_desc d_desc;                          // +0x0b18 (0x00c bytes)
    zlib_tree_desc bl_desc;                         // +0x0b24 (0x00c bytes)
    unsigned short bl_count[ZLIB_MAX_BITS + 1];     // +0x0b30 (0x020 bytes)
    int heap[ZLIB_HEAP_SIZE];                       // +0x0b50 (0x8f4 bytes)
    int heap_len;                                   // +0x1444
    int heap_max;                                   // +0x1448
    unsigned char depth[ZLIB_HEAP_SIZE];            // +0x144c (0x23d bytes)
};

#define ZLIB_SMALLER(tree, n, m, depth) \
    ((tree)[n].fc.freq < (tree)[m].fc.freq || \
     ((tree)[n].fc.freq == (tree)[m].fc.freq && (depth)[n] <= (depth)[m]))

extern "C" void __cdecl zlib_pqdownheap(deflate_state *s, zlib_ct_data *tree, int k) {
    int v = s->heap[k];
    int j = k << 1; // left son of k

    while (j <= s->heap_len) {
        // Set j to the smallest of the two sons
        if (j < s->heap_len &&
            ZLIB_SMALLER(tree, s->heap[j + 1], s->heap[j], s->depth)) {
            j++;
        }
        // Exit if v is smaller than both sons
        if (ZLIB_SMALLER(tree, v, s->heap[j], s->depth)) {
            break;
        }

        // Exchange v with the smallest son
        s->heap[k] = s->heap[j];
        k = j;

        // And continue down the tree, setting j to the left son of k
        j <<= 1;
    }
    s->heap[k] = v;
}
