// Clean-room reconstruction of retail routine at RVA 0x197370
// Extent: [0x197370, 0x197418) (168 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 read_buf (deflate.c), compiled __cdecl.
// Existing binding: _zlib_read_buf -> 0x00197370.
// Caller: zlib_fill_window at RVA 0x19713d (src/zlib_fill_window.cpp).
// Direct callee: zlib_adler32 at RVA 0x198bf0 (src/zlib_compress_helper.cpp).
// Retail static-library codegen is unoptimized VC4.2 /Od (168 B, leave; ret);
// vc42-squad compiles with /O2.

#include <string.h>

struct deflate_state;

struct z_stream_s {
    unsigned char *next_in;     // +0x00
    unsigned int avail_in;      // +0x04
    unsigned long total_in;     // +0x08
    unsigned char *next_out;    // +0x0c
    unsigned int avail_out;     // +0x10
    unsigned long total_out;    // +0x14
    char *msg;                  // +0x18
    deflate_state *state;       // +0x1c
    void *zalloc;               // +0x20
    void *zfree;                // +0x24
    void *opaque;               // +0x28
    int data_type;              // +0x2c
    unsigned long adler;        // +0x30
    unsigned long reserved;     // +0x34
};

struct deflate_state {
    z_stream_s *strm;           // +0x00
    int status;                 // +0x04
    unsigned char *pending_buf; // +0x08
    unsigned char *pending_out; // +0x0c
    int pending;                // +0x10
    int noheader;               // +0x14
};

extern "C" {
    unsigned long __cdecl zlib_adler32(
        unsigned long adler,
        const unsigned char *buf,
        unsigned int len);
}

extern "C" int __cdecl zlib_read_buf(
    z_stream_s *strm,
    unsigned char *buf,
    unsigned int size) {
    unsigned int len = strm->avail_in;

    if (len > size) {
        len = size;
    }
    if (len == 0) {
        return 0;
    }

    strm->avail_in -= len;

    if (!strm->state->noheader) {
        strm->adler = zlib_adler32(strm->adler, strm->next_in, len);
    }
    memcpy(buf, strm->next_in, len);
    strm->next_in += len;
    strm->total_in += len;

    return (int)len;
}
