// Clean-room reconstruction of retail routine at RVA 0x199129 (_zlib_init_block)
// Extent: [0x199129, 0x19920e) (229 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 init_block (trees.c), compiled __cdecl.
// Caller: RVA 0x198e7c (_zlib_tr_init), RVA 0x19975a (_zlib_tr_flush_block).
// Leaf function: no direct callees or global data references.

enum {
    ZLIB_L_CODES = 286,
    ZLIB_D_CODES = 30,
    ZLIB_BL_CODES = 19,
    ZLIB_END_BLOCK = 256,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS = 15
};

struct ct_data {
    union {
        unsigned short freq;
        unsigned short code;
    } fc;
    union {
        unsigned short dad;
        unsigned short len;
    } dl;
};

struct static_tree_desc {
    const ct_data *static_tree;
    const int *extra_bits;
    int extra_base;
    int elems;
    int max_length;
    int max_code;
};

struct tree_desc {
    ct_data *dyn_tree;
    int max_code;
    static_tree_desc *stat_desc;
};

struct deflate_state {
    unsigned char header_reserved[0x88];
    ct_data dyn_ltree[ZLIB_HEAP_SIZE];         // +0x0088 (0x8f4 bytes)
    ct_data dyn_dtree[2 * ZLIB_D_CODES + 1];   // +0x097c (0x0f4 bytes)
    ct_data bl_tree[2 * ZLIB_BL_CODES + 1];    // +0x0a70 (0x09c bytes)
    tree_desc l_desc;                          // +0x0b0c (0x00c bytes)
    tree_desc d_desc;                          // +0x0b18 (0x00c bytes)
    tree_desc bl_desc;                         // +0x0b24 (0x00c bytes)
    unsigned short bl_count[ZLIB_MAX_BITS + 1];// +0x0b30 (0x020 bytes)
    int heap[ZLIB_HEAP_SIZE];                  // +0x0b50 (0x8f4 bytes)
    int heap_len;                              // +0x1444
    int heap_max;                              // +0x1448
    unsigned char depth[ZLIB_HEAP_SIZE];       // +0x144c (0x23d bytes + 3 pad -> 0x168c)
    unsigned char *l_buf;                      // +0x168c
    unsigned int lit_bufsize;                  // +0x1690
    unsigned int last_lit;                     // +0x1694
    unsigned short *d_buf;                     // +0x1698
    unsigned long opt_len;                     // +0x169c
    unsigned long static_len;                  // +0x16a0
    unsigned long compressed_len;              // +0x16a4
    unsigned int matches;                      // +0x16a8
    int last_eob_len;                          // +0x16ac
    unsigned short bi_buf;                     // +0x16b0
    int bi_valid;                              // +0x16b4
};

extern "C" void __cdecl zlib_init_block(deflate_state *s) {
    int n;

    for (n = 0; n < ZLIB_L_CODES; n++) {
        s->dyn_ltree[n].fc.freq = 0;
    }
    for (n = 0; n < ZLIB_D_CODES; n++) {
        s->dyn_dtree[n].fc.freq = 0;
    }
    for (n = 0; n < ZLIB_BL_CODES; n++) {
        s->bl_tree[n].fc.freq = 0;
    }

    s->dyn_ltree[ZLIB_END_BLOCK].fc.freq = 1;
    s->opt_len = s->static_len = 0L;
    s->last_lit = s->matches = 0;
}
