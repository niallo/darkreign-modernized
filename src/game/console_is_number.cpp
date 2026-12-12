// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x95b40, 0x95b6f), size 47 bytes.
// Queue / binding symbol: @Console_IsNumber@0.
// Observed caller: 0x95ed1.
// Checks whether the global console token buffer (g_consoleToken at RVA 0x30cc68)
// is non-empty and consists solely of ASCII digits ('0'..'9') or '-'.

extern "C" {

extern unsigned char g_consoleToken[]; // RVA 0x30cc68

int __fastcall Console_IsNumber(void) {
    int index = 0;
    if (g_consoleToken[0] == '\0') {
        return 0;
    }

    while (g_consoleToken[index] != '\0') {
        unsigned char ch = g_consoleToken[index++];
        if ((ch >= '0' && ch <= '9') || ch == '-') {
            continue;
        }
        return 0;
    }

    return 1;
}

} // extern "C"
