/*
 * Retail RVA: 0x9f2a0 (60 bytes)
 * Provisional queue symbol: provisional_sub_9f2a0
 * Computes 16.16 fixed-point quotient ((int64)numerator << 16) / divisor (unsigned div),
 * storing high 16 bits in *outInt and low 16 bits shifted left 16 in *outFrac.
 * Retail uses inline asm `shl eax, 16; sar edx, 16; div ecx`.
 */

extern "C" void __fastcall Fixed_Div16(unsigned int *outInt, unsigned int *outFrac, int numerator, unsigned int divisor) {
    unsigned int hi = (unsigned int)(numerator >> 16);
    unsigned int lo = ((unsigned int)numerator) << 16;
    unsigned int quotient = 0;
    int bit;

    if (divisor == 0 || hi >= divisor) {
        volatile unsigned int zero = 0;
        quotient = 1U / zero;
    }

    for (bit = 0; bit < 32; bit++) {
        unsigned int carry = (hi >> 31) & 1U;
        hi = (hi << 1) | (lo >> 31);
        lo <<= 1;
        quotient <<= 1;
        if (carry || hi >= divisor) {
            hi -= divisor;
            quotient |= 1U;
        }
    }

    *outInt = quotient >> 16;
    *outFrac = quotient << 16;
}
