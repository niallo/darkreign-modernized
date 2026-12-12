// Clean-room reconstruction of retail routine at RVA 0x198bf0 (provisional_sub_198bf0)
// Extent: [0x198bf0, 0x198dd2) (482 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 adler32 (adler32.c), compiled __cdecl.
// Caller observed in retail: zlib_read_buf at RVA 0x197370 (calls 0x598bf0 when
// strm->state->noheader == 0).
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_ADLER_BASE = 65521, // largest prime smaller than 65536 (0xfff1)
    ZLIB_ADLER_NMAX = 5552   // largest n such that 255n(n+1)/2 + (n+1)(BASE-1) <= 2^32-1 (0x15b0)
};

#define ZLIB_ADLER_DO1(buf, i)  { s1 += (buf)[i]; s2 += s1; }
#define ZLIB_ADLER_DO2(buf, i)  ZLIB_ADLER_DO1(buf, i); ZLIB_ADLER_DO1(buf, i + 1);
#define ZLIB_ADLER_DO4(buf, i)  ZLIB_ADLER_DO2(buf, i); ZLIB_ADLER_DO2(buf, i + 2);
#define ZLIB_ADLER_DO8(buf, i)  ZLIB_ADLER_DO4(buf, i); ZLIB_ADLER_DO4(buf, i + 4);
#define ZLIB_ADLER_DO16(buf)    ZLIB_ADLER_DO8(buf, 0); ZLIB_ADLER_DO8(buf, 8);

extern "C" unsigned long __cdecl zlib_adler32(
    unsigned long adler,
    const unsigned char *buf,
    unsigned int len) {
    unsigned long s1 = adler & 0xffffUL;
    unsigned long s2 = (adler >> 16) & 0xffffUL;
    int k;

    if (buf == 0) {
        return 1UL;
    }

    while (len > 0) {
        k = len < (unsigned int)ZLIB_ADLER_NMAX ? (int)len : ZLIB_ADLER_NMAX;
        len -= (unsigned int)k;
        while (k >= 16) {
            ZLIB_ADLER_DO16(buf);
            buf += 16;
            k -= 16;
        }
        if (k != 0) {
            do {
                s1 += *buf++;
                s2 += s1;
            } while (--k);
        }
        s1 %= (unsigned long)ZLIB_ADLER_BASE;
        s2 %= (unsigned long)ZLIB_ADLER_BASE;
    }

    return (s2 << 16) | s1;
}
