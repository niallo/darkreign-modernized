// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19e2ee, 0x19e373) (133 bytes).
// Retail symbol: _Zlib_InflateTreesFree (zlib 1.0.4 inftrees.c
// inflate_trees_free, __cdecl).
// Reverses the linked list of Huffman decoding tables via each table's
// preceding header entry (table[-1].more.next), then frees each allocation
// base (table - 1) through stream->zfree(stream->opaque, address) and returns
// Z_OK (0).
//
// Callers:
//   - RVA 0x19c207, 0x19c21a (inflate_blocks cleanup)
//   - RVA 0x19d157, 0x19d264, 0x19d274, 0x19d3aa, 0x19d3bd (inflate_blocks)
//   - Zlib_InflateTreesBits    at RVA 0x19d769 (src/zlib_inflate_trees_bits.cpp)
//   - Zlib_HuftBuild           at RVA 0x19dd09 (src/zlib_huft_build.cpp)
//   - Zlib_InflateTreesDynamic at RVA 0x19dff8, 0x19e081, 0x19e0a4
//     (src/zlib_inflate_trees_dynamic.cpp)
// Direct callees: none (indirect call through stream->zfree at +0x24).
// Data references: none.

enum {
    ZLIB_OK = 0
};

struct ZlibInflateHuft {
    union {
        struct {
            unsigned char exop; // number of extra bits or operation
            unsigned char bits; // number of bits in this code or subcode
        } what;
        unsigned int pad;       // pad structure to 8 bytes
    } word;
    union {
        unsigned int base;      // literal, length base, or distance base
        ZlibInflateHuft *next;  // pointer to next level of table
    } more;
};

// Partial layout of zlib 1.0.4 z_stream (zfree at +0x24 and opaque at +0x28
// directly observed in [0x19e2ee, 0x19e373)).
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    void *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
};

extern "C" int __cdecl Zlib_InflateTreesFree(
    ZlibInflateHuft *table,
    ZlibStream *stream) {
    ZlibInflateHuft *reversed = 0;
    ZlibInflateHuft *cursor = table;

    while (cursor != 0) {
        ZlibInflateHuft *nextTable = cursor[-1].more.next;
        cursor[-1].more.next = reversed;
        reversed = cursor;
        cursor = nextTable;
    }

    while (reversed != 0) {
        --reversed;
        cursor = reversed->more.next;
        stream->zfree(stream->opaque, reversed);
        reversed = cursor;
    }

    return ZLIB_OK;
}
