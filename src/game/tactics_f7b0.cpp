#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {

char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned int capacity); // RVA 0xaafa0

// Retail RVA 0xf7b0 [0xf7b0, 0xf8c0), size 272 bytes (provisional_sub_f7b0).
// Parses a `-<optionName>` or `-<optionName>=<value>` flag from the command line.
int __fastcall Tactics_ParseCommandLineOption(
    const char *commandLine,
    const char *optionName,
    int *outInt,
    char *outString,
    unsigned int outStringCapacity)
{
    char value[256];
    char pattern[256];

    sprintf(pattern, "%s%s", "-", optionName);
    const char *cursor = strstr(commandLine, pattern);
    if (cursor) {
        if (!outString && !outInt) {
            return 1;
        }

        cursor += strlen(pattern);
        int inQuotes = 0;
        value[0] = '\0';

        if (*cursor == '=') {
            char *dst = value;
            cursor++;
            while (*cursor) {
                if (!inQuotes && *cursor == ' ') {
                    break;
                }
                if (*cursor != '"') {
                    *dst++ = *cursor;
                } else {
                    inQuotes = !inQuotes;
                }
                cursor++;
            }
            *dst = '\0';
        }

        if (value[0]) {
            if (outInt) {
                *outInt = atoi(value);
            }
            if (outString) {
                String_CopyBounded(outString, value, outStringCapacity);
            }
            return 1;
        }
        return 0;
    }

    return 0;
}

}
