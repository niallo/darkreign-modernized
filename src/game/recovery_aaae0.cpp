/*
 * Retail RVA: 0xaaae0 (49 bytes)
 * Provisional queue symbol: provisional_sub_aaae0
 * Copies bytes from src to dst until NUL in src, stopChar in dst, or maxLen bytes.
 */

extern "C" void __fastcall Str_CopyUntilDelimiter(char *dst, const char *src, char stopChar, unsigned int maxLen) {
    unsigned int count = 1;
    if (maxLen == 0) {
        return;
    }
    do {
        char ch = *src;
        if (ch == '\0' || *dst == stopChar) {
            break;
        }
        *dst = ch;
        dst++;
        src++;
    } while (maxLen > count++);
}
