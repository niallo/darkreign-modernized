/*
 * Retail RVA: 0x9f270 (36 bytes)
 * Provisional queue symbol: provisional_sub_9f270
 * 64-bit split integer addition (*lo += addLo; *hi += addHi + carry).
 * Retail uses inline asm `add [ebx], edx; adc [eax], ecx`.
 */

extern "C" void __fastcall Fixed_Add64(int *hi, unsigned int *lo, int addHi, unsigned int addLo) {
    unsigned int oldLo = *lo;
    unsigned int newLo = oldLo + addLo;
    unsigned int carry = (newLo < oldLo) ? 1U : 0U;
    *lo = newLo;
    *hi = *hi + addHi + (int)carry;
}
