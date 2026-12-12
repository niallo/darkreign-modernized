#include "game_report.h"
#include "game_error.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned);
extern const char g_parseItFile186[];
extern const char g_parseItFormat186[];
extern const char g_parseItFile191[];
extern const char g_parseItFormat191[];
extern const char g_parseItFile196[];
extern const char g_parseItFormat196[];
extern const char g_parseItFile201[];
extern const char g_parseItFormat201[];
void *__fastcall Game_Reallocate(void *, unsigned);
void __fastcall Game_FreeSlot(void *);
void __fastcall provisional_sub_1ef70(const char *, int);
char g_parseItGrowQuoted[] = "YUCK. Bad. Puke.";
char g_parseItGrowText[] = "YUCK. Bad. Puke.";
}

static inline void diagnostic(int level, const char *message) {
    switch (level) {
    case 0:
        g_reportFile = g_parseItFile186;
        g_reportLine = 186;
        Game_Report(2, g_parseItFormat186, message);
        break;
    case 1:
        g_reportFile = g_parseItFile191;
        g_reportLine = 191;
        Game_Report(1, g_parseItFormat191, message);
        break;
    case 2:
        g_errorFile = g_parseItFile196;
        g_errorLine = 196;
        Game_Error(4, g_parseItFormat196, message);
        break;
    default:
        g_reportFile = g_parseItFile201;
        g_reportLine = 201;
        Game_Report(4, g_parseItFormat201, message);
    }
}

typedef int (__fastcall *ClassifyChar)(char);

extern "C" void __fastcall ParseIt_Normalize(char **text, ClassifyChar classify) {
    int input = 0;
    int length = 0;
    char *output = (char *)Game_Allocate(1);
    *output = 0;
    for (; (*text)[input]; ++input) {
        int kind = classify((*text)[input]);
        if (kind == 1) {
            if ((*text)[input] != ' ' || (length && output[length - 1] != ' ')) {
                output[length++] = (*text)[input];
                output = (char *)Game_Reallocate(output, length + 1);
                if (!output)
                    provisional_sub_1ef70(g_parseItGrowText, 1);
            }
        } else if (kind == 2) {
            if ((*text)[input] == '"') {
                output[length++] = (*text)[input];
                output = (char *)Game_Reallocate(output, length + 1);
                if (!output)
                    provisional_sub_1ef70(g_parseItGrowQuoted, 1);
                ++input;
                while ((*text)[input]) {
                    if ((*text)[input] == '"')
                        break;
                    output[length++] = (*text)[input];
                    output = (char *)Game_Reallocate(output, length + 1);
                    if (!output)
                        diagnostic(1, g_parseItGrowQuoted);
                    ++input;
                }
                if ((*text)[input] == '"') {
                    output[length++] = (*text)[input];
                    output = (char *)Game_Reallocate(output, length + 1);
                    if (!output)
                        provisional_sub_1ef70(g_parseItGrowQuoted, 1);
                }
            } else {
                if (length && output[length - 1] != ' ') {
                    output[length++] = ' ';
                    output = (char *)Game_Reallocate(output, length + 1);
                    if (!output)
                        provisional_sub_1ef70(g_parseItGrowText, 1);
                }
                if ((*text)[input] != ' ' || (length && output[length - 1] != ' ')) {
                    output[length++] = (*text)[input];
                    output = (char *)Game_Reallocate(output, length + 1);
                    if (!output)
                        diagnostic(1, g_parseItGrowText);
                }
                if (length && output[length - 1] != ' ') {
                    output[length++] = ' ';
                    output = (char *)Game_Reallocate(output, length + 1);
                    if (!output)
                        provisional_sub_1ef70(g_parseItGrowText, 1);
                }
            }
        } else if (length && output[length - 1] != ' ') {
            output[length++] = ' ';
            output = (char *)Game_Reallocate(output, length + 1);
            if (!output)
                provisional_sub_1ef70(g_parseItGrowText, 1);
        }
    }
    output = (char *)Game_Reallocate(output, length + 1);
    output[length] = 0;
    char *old = *text;
    *text = output;
    Game_FreeSlot(&old);
}
