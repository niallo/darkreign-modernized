// Clean-room reconstruction of retail routine at RVA 0x199c7f (provisional sub_199c7f)
// Extent: [0x199c7f, 0x199fd8) (857 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 build_tree (trees.c), compiled __cdecl.
// Callers:
//   - RVA 0x1998f3 (_zlib_tr_flush_block -> l_desc)
//   - RVA 0x199908 (_zlib_tr_flush_block -> d_desc)
//   - RVA 0x19a4bf (build_bl_tree -> bl_desc)
// Direct callees:
//   - zlib_pqdownheap at RVA 0x199fd8 (zlib 1.0.4 pqdownheap, unbound)
//   - zlib_gen_bitlen at RVA 0x19a189 (zlib 1.0.4 gen_bitlen, unbound)
//   - zlib_gen_codes  at RVA 0x19920e (zlib 1.0.4 gen_codes, bound as _zlib_gen_codes)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_L_CODES = 286,
    ZLIB_D_CODES = 30,
    ZLIB_BL_CODES = 19,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS = 15,
    ZLIB_SMALLEST = 1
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
    unsigned char pad_00[0x88];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_136_0[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_136_1[16];
#endif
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

extern "C" {
    // RVA 0x199fd8 (zlib 1.0.4 pqdownheap, unbound)
    void __cdecl zlib_pqdownheap(deflate_state *s, ct_data *tree, int k);
    // RVA 0x19a189 (zlib 1.0.4 gen_bitlen, unbound)
    void __cdecl zlib_gen_bitlen(deflate_state *s, tree_desc *desc);
    // RVA 0x19920e (zlib 1.0.4 gen_codes, bound as _zlib_gen_codes)
    void __cdecl zlib_gen_codes(ct_data *tree, int max_code, unsigned short *bl_count);
}

extern "C" void __cdecl zlib_build_tree(deflate_state *s, tree_desc *desc) {
    ct_data *tree = desc->dyn_tree;
    const ct_data *stree = desc->stat_desc->static_tree;
    int elems = desc->stat_desc->elems;
    int n, m;
    int max_code = -1;
    int node;

    s->heap_len = 0;
    s->heap_max = ZLIB_HEAP_SIZE;

    for (n = 0; n < elems; n++) {
        if (tree[n].fc.freq != 0) {
            s->heap[++(s->heap_len)] = max_code = n;
            s->depth[n] = 0;
        } else {
            tree[n].dl.len = 0;
        }
    }

    while (s->heap_len < 2) {
        node = s->heap[++(s->heap_len)] = (max_code < 2 ? ++max_code : 0);
        tree[node].fc.freq = 1;
        s->depth[node] = 0;
        s->opt_len--;
        if (stree) {
            s->static_len -= stree[node].dl.len;
        }
    }
    desc->max_code = max_code;

    for (n = s->heap_len / 2; n >= 1; n--) {
        zlib_pqdownheap(s, tree, n);
    }

    node = elems;
    do {
        n = s->heap[ZLIB_SMALLEST];
        s->heap[ZLIB_SMALLEST] = s->heap[s->heap_len--];
        zlib_pqdownheap(s, tree, ZLIB_SMALLEST);

        m = s->heap[ZLIB_SMALLEST];

        s->heap[--(s->heap_max)] = n;
        s->heap[--(s->heap_max)] = m;

        tree[node].fc.freq = (unsigned short)(tree[n].fc.freq + tree[m].fc.freq);
        s->depth[node] = (unsigned char)((s->depth[n] > s->depth[m] ? s->depth[n] : s->depth[m]) + 1);
        tree[n].dl.dad = tree[m].dl.dad = (unsigned short)node;

        s->heap[ZLIB_SMALLEST] = node++;
        zlib_pqdownheap(s, tree, ZLIB_SMALLEST);
    } while (s->heap_len >= 2);

    s->heap[--(s->heap_max)] = s->heap[ZLIB_SMALLEST];

    zlib_gen_bitlen(s, desc);
    zlib_gen_codes(tree, max_code, s->bl_count);
}
