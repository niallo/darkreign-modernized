// Clean-room reconstruction of retail routine at RVA 0x19a189 (_zlib_gen_bitlen)
// Extent: [0x19a189, 0x19a46b) (738 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 gen_bitlen (trees.c), compiled __cdecl.
// Caller:
//   - RVA 0x199fb2 (_zlib_build_tree)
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
    unsigned char state_prefix[0x88];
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
    unsigned char depth[ZLIB_HEAP_SIZE];            // +0x144c (0x23d bytes + 3 pad -> 0x168c)
    unsigned char *l_buf;                           // +0x168c
    unsigned int lit_bufsize;                       // +0x1690
    unsigned int last_lit;                          // +0x1694
    unsigned short *d_buf;                          // +0x1698
    unsigned long opt_len;                          // +0x169c
    unsigned long static_len;                       // +0x16a0
};

extern "C" void __cdecl zlib_gen_bitlen(deflate_state *s, zlib_tree_desc *desc) {
    zlib_ct_data *tree = desc->dyn_tree;
    int max_code = desc->max_code;
    const zlib_ct_data *stree = desc->stat_desc->static_tree;
    const int *extra = desc->stat_desc->extra_bits;
    int base = desc->stat_desc->extra_base;
    int max_length = desc->stat_desc->max_length;
    int h;
    int n, m;
    int bits;
    int xbits;
    unsigned short f;
    int overflow = 0;

    for (bits = 0; bits <= ZLIB_MAX_BITS; bits++) {
        s->bl_count[bits] = 0;
    }

    // In a first pass, compute the optimal bit lengths (which may overflow in the case of the bit length tree).
    tree[s->heap[s->heap_max]].dl.len = 0;

    for (h = s->heap_max + 1; h < ZLIB_HEAP_SIZE; h++) {
        n = s->heap[h];
        bits = tree[tree[n].dl.dad].dl.len + 1;
        if (bits > max_length) {
            bits = max_length;
            overflow++;
        }
        tree[n].dl.len = (unsigned short)bits;

        if (n > max_code) {
            continue;
        }

        s->bl_count[bits]++;
        xbits = 0;
        if (n >= base) {
            xbits = extra[n - base];
        }
        f = tree[n].fc.freq;
        s->opt_len += (unsigned long)f * (bits + xbits);
        if (stree) {
            s->static_len += (unsigned long)f * (stree[n].dl.len + xbits);
        }
    }

    if (overflow == 0) {
        return;
    }

    // Find the first bit length which could increase:
    do {
        bits = max_length - 1;
        while (s->bl_count[bits] == 0) {
            bits--;
        }
        s->bl_count[bits]--;
        s->bl_count[bits + 1] += 2;
        s->bl_count[max_length]--;
        overflow -= 2;
    } while (overflow > 0);

    // Recompute all bit lengths, scanning in increasing frequency.
    for (bits = max_length; bits != 0; bits--) {
        n = s->bl_count[bits];
        while (n != 0) {
            m = s->heap[--h];
            if (m > max_code) {
                continue;
            }
            if ((unsigned int)tree[m].dl.len != (unsigned int)bits) {
                s->opt_len += ((long)bits - (long)tree[m].dl.len) * (long)tree[m].fc.freq;
                tree[m].dl.len = (unsigned short)bits;
            }
            n--;
        }
    }
}
