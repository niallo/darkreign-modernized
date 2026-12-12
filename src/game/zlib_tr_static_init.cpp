// Clean-room reconstruction of retail routine at RVA 0x198e89 (provisional sub_198e89)
// Extent: [0x198e89, 0x199129) (672 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 tr_static_init (trees.c), compiled __cdecl.
// Caller: _tr_init at RVA 0x198de0 (direct call at RVA 0x198de6).
// Direct callees:
//   - zlib_gen_codes  at RVA 0x19920e (zlib 1.0.4 gen_codes, trees.c)
//   - zlib_bi_reverse at RVA 0x19bf1a (zlib 1.0.4 bi_reverse, trees.c)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_LENGTH_CODES = 29,
    ZLIB_LITERALS     = 256,
    ZLIB_L_CODES      = (ZLIB_LITERALS + 1 + ZLIB_LENGTH_CODES), // 286
    ZLIB_D_CODES      = 30,
    ZLIB_MAX_BITS     = 15,
    ZLIB_DIST_CODE_LEN = 512,
    ZLIB_MIN_MATCH    = 3,
    ZLIB_MAX_MATCH    = 258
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

extern "C" {
    // RVA 0x21208c (.data, initialized 0)
    extern int zlib_tr_static_init_done;

    // RVA 0x211ef0 (.data, 29 ints)
    extern const int zlib_extra_lbits[ZLIB_LENGTH_CODES];

    // RVA 0x211f68 (.data, 30 ints)
    extern const int zlib_extra_dbits[ZLIB_D_CODES];

    // RVA 0x315af8 (.data BSS, 256 bytes)
    extern unsigned char zlib_length_code[ZLIB_MAX_MATCH - ZLIB_MIN_MATCH + 1];

    // RVA 0x315bf8 (.data BSS, 29 ints)
    extern int zlib_base_length[ZLIB_LENGTH_CODES];

    // RVA 0x315c70 (.data BSS, 512 bytes)
    extern unsigned char zlib_dist_code[ZLIB_DIST_CODE_LEN];

    // RVA 0x315e70 (.data BSS, 288 ct_data entries)
    extern zlib_ct_data zlib_static_ltree[ZLIB_L_CODES + 2];

    // RVA 0x3162f0 (.data BSS, 30 ct_data entries)
    zlib_ct_data zlib_static_dtree[ZLIB_D_CODES] = {};

    // RVA 0x316368 (.data BSS, 30 ints)
    extern int zlib_base_dist[ZLIB_D_CODES];

    // RVA 0x19920e (zlib 1.0.4 gen_codes, __cdecl)
    void __cdecl zlib_gen_codes(zlib_ct_data *tree, int max_code, unsigned short *bl_count);

    // RVA 0x19bf1a (zlib 1.0.4 bi_reverse, __cdecl)
    unsigned int __cdecl zlib_bi_reverse(unsigned int code, int len);
}

extern "C" void __cdecl zlib_tr_static_init(void) {
    int n;
    int bits;
    int length;
    int code;
    int dist;
    unsigned short bl_count[ZLIB_MAX_BITS + 1];

    if (zlib_tr_static_init_done) {
        return;
    }

    // Initialize the mapping length (0..255) -> length code (0..28)
    length = 0;
    for (code = 0; code < ZLIB_LENGTH_CODES - 1; code++) {
        zlib_base_length[code] = length;
        for (n = 0; n < (1 << zlib_extra_lbits[code]); n++) {
            zlib_length_code[length++] = (unsigned char)code;
        }
    }
    // Note that the length 255 (match length 258) can be represented in two
    // different ways: code 284 + 5 bits or code 285, so we overwrite
    // length_code[255] to use the best encoding:
    zlib_length_code[length - 1] = (unsigned char)code;

    // Initialize the mapping dist (0..32K) -> dist code (0..29)
    dist = 0;
    for (code = 0; code < 16; code++) {
        zlib_base_dist[code] = dist;
        for (n = 0; n < (1 << zlib_extra_dbits[code]); n++) {
            zlib_dist_code[dist++] = (unsigned char)code;
        }
    }
    dist >>= 7; // from now on, all distances are divided by 128
    for (; code < ZLIB_D_CODES; code++) {
        zlib_base_dist[code] = dist << 7;
        for (n = 0; n < (1 << (zlib_extra_dbits[code] - 7)); n++) {
            zlib_dist_code[256 + dist++] = (unsigned char)code;
        }
    }

    // Construct the codes of the static literal tree
    for (bits = 0; bits <= ZLIB_MAX_BITS; bits++) {
        bl_count[bits] = 0;
    }
    n = 0;
    while (n <= 143) {
        zlib_static_ltree[n++].dl.len = 8;
        bl_count[8]++;
    }
    while (n <= 255) {
        zlib_static_ltree[n++].dl.len = 9;
        bl_count[9]++;
    }
    while (n <= 279) {
        zlib_static_ltree[n++].dl.len = 7;
        bl_count[7]++;
    }
    while (n <= 287) {
        zlib_static_ltree[n++].dl.len = 8;
        bl_count[8]++;
    }
    // Codes 286 and 287 do not exist, but we must include them in the
    // tree construction to get a canonical Huffman tree (longest code
    // all ones).
    zlib_gen_codes(zlib_static_ltree, ZLIB_L_CODES + 1, bl_count);

    // The static distance tree is trivial:
    for (n = 0; n < ZLIB_D_CODES; n++) {
        zlib_static_dtree[n].dl.len = 5;
        zlib_static_dtree[n].fc.code = (unsigned short)zlib_bi_reverse((unsigned int)n, 5);
    }

    zlib_tr_static_init_done = 1;
}
