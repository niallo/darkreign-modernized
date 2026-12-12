// GOG 2.1.0.46 DKREIGN.EXE RVA [0x179320, 0x17935e) (62 bytes).
// Queue symbol: provisional_sub_179320 (proposed semantic symbol: @Shell_FindBriefingSection@4).
// Scans g_briefingText (RVA 0x311668) for a '\<digit>' section marker while respecting
// Shift-JIS lead bytes when g_singleByteText (RVA 0x32bfe0) is zero.

extern "C" {
extern char g_briefingText[];
extern int g_singleByteText;

char *__fastcall Shell_FindBriefingSection(int sectionIndex) {
    unsigned char target = static_cast<unsigned char>(sectionIndex + '0');
    char *cursor = g_briefingText;
    unsigned char ch;

    do {
        ch = static_cast<unsigned char>(*cursor++);
        if (!g_singleByteText && ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
            ++cursor;
        }
        if (ch == '\\') {
            ch = static_cast<unsigned char>(*cursor++);
            if (ch == target) {
                return cursor;
            }
        }
    } while (ch != 0);

    return 0;
}
}
