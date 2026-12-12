// Retail RVA: 0x18a100 (60 bytes, [0x18a100, 0x18a13c))
// Note: [0x18a080, 0x18a0f1) is the switch index table for Redwin_TextControlProc
// (0x189db0), followed by 15 bytes of alignment padding [0x18a0f1, 0x18a100).
// Queue provisional symbol: provisional_sub_18a080 (sub-function at 0x18a100).
// Profile: vc42-squad

extern "C" int __fastcall Redwin_CompareStrings(const char* lhs, const char* rhs) {
    if (lhs == 0 || rhs == 0) {
        return 0;
    }

    for (;;) {
        if (*lhs == '\0') {
            return (*rhs != '\0') ? 1 : 0;
        }
        if (*rhs == '\0') {
            return -1;
        }
        int diff = (unsigned char)*rhs++ - (unsigned char)*lhs++;
        if (diff != 0) {
            return diff;
        }
    }
}
