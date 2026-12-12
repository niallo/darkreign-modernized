// Clean-room reconstruction of retail routine at RVA 0x19b538
// Extent: [0x19b538, 0x19b6df) (423 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 _tr_tally (trees.c), compiled __cdecl.
// Callers in deflate_fast / deflate_slow:
//   - 0x197568, 0x1976b6, 0x197cf1, 0x197e76, 0x197f4f
// Referenced data tables (.data / .bss, bound in config/bindings.json):
//   - _zlib_length_code at RVA 0x315af8 (256-byte length-to-code table)
//   - _zlib_dist_code   at RVA 0x315c70 (512-byte distance-to-code table)
//   - _zlib_extra_dbits at RVA 0x211f68 (30-int extra distance bits table)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_LENGTH_CODES  = 29,
    ZLIB_LITERALS      = 256,
    ZLIB_L_CODES       = (ZLIB_LITERALS + 1 + ZLIB_LENGTH_CODES), // 286
    ZLIB_D_CODES       = 30,
    ZLIB_HEAP_SIZE     = (2 * ZLIB_L_CODES + 1),                  // 573
    ZLIB_DIST_CODE_LEN = 512,
    ZLIB_MIN_MATCH     = 3,
    ZLIB_MAX_MATCH     = 258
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

struct deflate_state {
    unsigned char pad_00[0x50];
    long block_start;                             // +0x0050
    unsigned int match_length;                    // +0x0054
    unsigned int prev_match;                      // +0x0058
    int match_available;                          // +0x005c
    unsigned int strstart;                        // +0x0060
    unsigned int match_start;                     // +0x0064
    unsigned int lookahead;                       // +0x0068
    unsigned int prev_length;                     // +0x006c
    unsigned int max_chain_length;                // +0x0070
    unsigned int max_lazy_match;                  // +0x0074
    int level;                                    // +0x0078
    int strategy;                                 // +0x007c
    unsigned int good_match;                      // +0x0080
    int nice_match;                               // +0x0084
    zlib_ct_data dyn_ltree[ZLIB_HEAP_SIZE];       // +0x0088 (0x8f4 bytes)
    zlib_ct_data dyn_dtree[2 * ZLIB_D_CODES + 1]; // +0x097c (0x0f4 bytes)
    unsigned char pad_a70[0xc1c];                 // +0x0a70..0x168b
    unsigned char *l_buf;                         // +0x168c
    unsigned int lit_bufsize;                     // +0x1690
    unsigned int last_lit;                        // +0x1694
    unsigned short *d_buf;                        // +0x1698
    unsigned long opt_len;                        // +0x169c
    unsigned long static_len;                     // +0x16a0
    unsigned long compressed_len;                 // +0x16a4
    unsigned int matches;                         // +0x16a8
};

extern "C" {
    // RVA 0x315af8 (.data BSS, 256 bytes)
    extern unsigned char zlib_length_code[ZLIB_MAX_MATCH - ZLIB_MIN_MATCH + 1];

    // RVA 0x315c70 (.data BSS, 512 bytes)
    extern unsigned char zlib_dist_code[ZLIB_DIST_CODE_LEN];

    // RVA 0x211f68 (.data, 30 ints)
    extern const int zlib_extra_dbits[ZLIB_D_CODES];
}

extern "C" int __cdecl zlib_tr_tally(deflate_state *s, unsigned int dist, unsigned int lc) {
    s->d_buf[s->last_lit] = (unsigned short)dist;
    s->l_buf[s->last_lit++] = (unsigned char)lc;

    if (dist == 0) {
        // lc is the unmatched char
        s->dyn_ltree[lc].fc.freq++;
    } else {
        s->matches++;
        // Here, lc is the match length - MIN_MATCH
        dist--;
        s->dyn_ltree[(unsigned int)zlib_length_code[lc] + ZLIB_LITERALS + 1].fc.freq++;
        unsigned int dcode_idx = (dist < 256)
            ? (unsigned int)zlib_dist_code[dist]
            : (unsigned int)zlib_dist_code[256 + (dist >> 7)];
        s->dyn_dtree[dcode_idx].fc.freq++;
    }

    // Try to guess if it is profitable to stop the current block here
    if (s->level > 2 && (s->last_lit & 0xfff) == 0) {
        // Compute an upper bound for the compressed length
        unsigned long out_length = (unsigned long)s->last_lit * 8UL;
        unsigned long in_length = (unsigned long)((long)s->strstart - s->block_start);
        int dcode;
        for (dcode = 0; dcode < ZLIB_D_CODES; dcode++) {
            out_length += (unsigned long)s->dyn_dtree[dcode].fc.freq *
                          (unsigned long)(5L + zlib_extra_dbits[dcode]);
        }
        out_length >>= 3;
        if (s->matches < s->last_lit / 2 && out_length < in_length / 2) {
            return 1;
        }
    }

    return (s->last_lit == s->lit_bufsize - 1);
}
