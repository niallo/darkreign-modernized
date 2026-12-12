/*
 * Recovery of 0x25240 (27 B, [0x25240, 0x2525b))
 * Queue symbol: @Input_IsScanCodeDown@4
 */

extern "C" {
    extern unsigned char g_keyRawState[256];
}

extern "C" int __fastcall Input_IsScanCodeDown(int scanCode) {
    if (scanCode < 0 || scanCode >= 256) {
        return 0;
    }
    return g_keyRawState[scanCode] & 0x80;
}
