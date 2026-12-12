#include <stdarg.h>
#include <string.h>

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern const char g_strEmptyString[];
extern const char g_strSourcePath[];
extern const char g_strConcatNoNullError[];

/*
 * Str_Concatenate (retail RVA 0xaac40, size 236 B; provisional_sub_aac40)
 * Origin: D:\Dev\Projects\DarkReign\Str.c (line 430 report)
 *
 * Concatenates a NULL-terminated variadic list of C strings into dest,
 * truncating at maxLength - 1 characters and ensuring NUL-termination.
 * Reports a fatal error via Game_Report if more than 100 strings are
 * processed without encountering a NULL terminator.
 */
void __cdecl Str_Concatenate(int maxLength, char *dest, const char *first, ...)
{
    va_list args;
    const char *current;
    int currentLength;
    int count;

    currentLength = 0;
    count = 0;
    va_start(args, first);
    current = first;
    maxLength--;
    dest[0] = DR_STR(g_strEmptyString, "")[0];

    do {
        if ((int)(currentLength + strlen(current)) > maxLength) {
            strncat(dest, current, maxLength - currentLength);
            dest[maxLength] = '\0';
            current = NULL;
        } else {
            strcat(dest, current);
            currentLength = (int)strlen(dest);
            current = va_arg(args, const char *);
        }

        if (++count > 100) {
            g_reportFile = DR_STR(g_strSourcePath, "D:\\Dev\\Projects\\DarkReign\\Str.c");
            g_reportLine = 430;
            Game_Report(1, DR_STR(g_strConcatNoNullError, "No NULL to terminate string concatenation"));
        }
    } while (current != NULL);

    va_end(args);
}
}
