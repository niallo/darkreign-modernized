#include <stdarg.h>
#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern const char retail_source_path_001f8424[];
extern const char g_strAppendNoTerminatorError[];

/* GOG 2.1.0.46 RVA 0xaab50, previously provisional_sub_aab50.
 * Str.c line 373: append a NULL-terminated variadic string list to an
 * existing destination. Capacity includes its terminator. The caller must
 * provide a non-NULL first string and a valid destination within capacity.
 * The signed length arithmetic and CRT intrinsics use the pinned VC4.2 ABI.
 */
void __cdecl Str_AppendStrings(int capacity, char *destination,
                               const char *first, ...)
{
    va_list strings;
    int length;
    int count = 0;
    const char *current = first;
    --capacity;
    va_start(strings, first);
    length = (int)strlen(destination);
    do {
        if ((int)(length + strlen(current)) > capacity) {
            strncat(destination, current, capacity - length);
            current = 0;
        } else {
            strcat(destination, current);
            length = (int)strlen(destination);
            current = va_arg(strings, const char *);
        }
        if (++count > 100) {
            g_reportFile = DR_STR(retail_source_path_001f8424,
                                  "D:\\Dev\\Projects\\DarkReign\\Str.c");
            g_reportLine = 373;
            Game_Report(1, DR_STR(g_strAppendNoTerminatorError,
                                  "No NULL to terminate string concatenation"));
        }
    } while (current);
    va_end(strings);
}
}
