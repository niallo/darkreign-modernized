// Clean-room reconstruction of retail routine at RVA 0x196e46 (provisional_sub_196e46)
// Extent: [0x196e46, 0x196f47) (257 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 lm_init (deflate.c), compiled __cdecl.
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).
//
// Direct callees: none (inline memset / rep stos).
// Data references:
//   - _zlib_configuration_table (RVA 0x211d40, bound; 10x12-byte config table)

#include <string.h>

enum {
    ZLIB_MIN_MATCH = 3
};

struct ZlibStream;

struct ZlibDeflateState {
    ZlibStream *stream;             // +0x00
    int status;                     // +0x04
    unsigned char *pendingBuf;      // +0x08
    unsigned char *pendingOut;      // +0x0c
    int pending;                    // +0x10
    int noheader;                   // +0x14
    unsigned char dataType;         // +0x18
    unsigned char method;           // +0x19
    int lastFlush;                  // +0x1c
    unsigned int windowBitsSize;    // +0x20 (w_size)
    unsigned int windowBits;        // +0x24 (w_bits)
    unsigned int windowMask;        // +0x28 (w_mask)
    unsigned char *window;          // +0x2c
    unsigned long windowSize;       // +0x30 (window_size)
    unsigned short *prev;           // +0x34
    unsigned short *head;           // +0x38
    unsigned int insHash;           // +0x3c (ins_h)
    unsigned int hashSize;          // +0x40 (hash_size)
    unsigned int hashBits;          // +0x44 (hash_bits)
    unsigned int hashMask;          // +0x48 (hash_mask)
    unsigned int hashShift;         // +0x4c (hash_shift)
    long blockStart;                // +0x50 (block_start)
    unsigned int matchLength;       // +0x54 (match_length)
    unsigned int prevMatch;         // +0x58 (prev_match)
    int matchAvailable;             // +0x5c (match_available)
    unsigned int strStart;          // +0x60 (strstart)
    unsigned int matchStart;        // +0x64 (match_start)
    unsigned int lookahead;         // +0x68
    unsigned int prevLength;        // +0x6c (prev_length)
    unsigned int maxChainLength;    // +0x70 (max_chain_length)
    unsigned int maxLazyMatch;      // +0x74 (max_lazy_match)
    int level;                      // +0x78
    int strategy;                   // +0x7c
    unsigned int goodMatch;         // +0x80 (good_match)
    int niceMatch;                  // +0x84 (nice_match)
};

typedef int (__cdecl *ZlibCompressFunc)(ZlibDeflateState *state, int flush);

struct ZlibDeflateConfig {
    unsigned short goodLength;      // +0x00
    unsigned short maxLazy;         // +0x02
    unsigned short niceLength;      // +0x04
    unsigned short maxChain;        // +0x06
    ZlibCompressFunc func;          // +0x08
};

extern "C" {
    extern const ZlibDeflateConfig zlib_configuration_table[10];
}

extern "C" void __cdecl zlib_lm_init(ZlibDeflateState *state) {
    state->windowSize = (unsigned long)2 * state->windowBitsSize;

    state->head[state->hashSize - 1] = 0;
    memset(state->head, 0, (unsigned int)(state->hashSize - 1) * sizeof(*state->head));

    state->maxLazyMatch = zlib_configuration_table[state->level].maxLazy;
    state->goodMatch = zlib_configuration_table[state->level].goodLength;
    state->niceMatch = zlib_configuration_table[state->level].niceLength;
    state->maxChainLength = zlib_configuration_table[state->level].maxChain;

    state->strStart = 0;
    state->blockStart = 0L;
    state->lookahead = 0;
    state->matchLength = state->prevLength = ZLIB_MIN_MATCH - 1;
    state->matchAvailable = 0;
    state->insHash = 0;
}
