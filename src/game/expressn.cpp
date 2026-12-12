#include "game_report.h"
#include "parse_value_lookup.h"
#ifndef DR_PORT_NATIVE

extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#endif
typedef char Token[80];

// Names are provisional. All three diagnostics use distinct path copies.
extern "C" {
extern char castFile[], groupFile[], lookupFile[];
extern char castMessage[], groupMessage[], lookupMessage[];


typedef double (__fastcall Parser)(void *, int *, int, int *, double *, Token *,
                                   int *, int *, int *, int *);
Parser Expressn_EvalEquality, provisional_sub_3030;
}

static inline int castType(const char *name)
{
    if (!memcmp(name, "int", sizeof("int"))) return 1;
    if (!memcmp(name, "char", sizeof("char"))) return 1;
    if (!memcmp(name, "long", sizeof("long"))) return 1;
    if (!memcmp(name, "float", sizeof("float"))) return 2;
    if (!memcmp(name, "double", sizeof("double"))) return 2;
    return 0;
}

static inline double readAtom(void *context, int *position, int limit,
    int *integers, double *numbers, Token *tokens, int *types,
    int *outType, int *outInteger, int *error)
{
    // The parser supplies only token types 1, 3 and 4 here. The pinned
    // compiler reproduces the retail fallthrough for other types.
    double atom;

    if (types[*position] == 3) {
        *outInteger = (int)numbers[*position];
        atom = numbers[*position];
        *outType = 0;
    } else if (types[*position] == 1) {
        *outInteger = integers[*position];
        atom = integers[*position];
        *outType = 1;
    } else if (types[*position] == 4) {
        int status;
        atom = ParseIt_GetDouble(context, tokens[*position], &status);
        if (status != -1) {
            *outType = 0;
            *outInteger = (int)atom;
        }
        if (status == -1) {
            atom = ParseIt_GetFloat(context, tokens[*position], &status);
            if (status != -1) {
                *outType = 0;
                *outInteger = (int)atom;
            }
            if (status == -1) {
                *outInteger = ParseIt_GetInt(context, tokens[*position], &status);
                if (status != -1) {
                    *outType = 1;
                    atom = *outInteger;
                }
                if (status == -1) {
                    *error = -1;
                    g_reportFile = lookupFile;
                    g_reportLine = 793;
                    Game_Report(1, lookupMessage, tokens[*position]);
                    return -1.0;
                }
            }
        }
    }
    ++*position;
    return atom;
}

static inline double readPrimary(void *context, int *position, int limit,
    int *integers, double *numbers, Token *tokens, int *types,
    int *outType, int *outInteger, int *error)
{
    double value;
    if (tokens[*position][0] == '(') {
        ++*position;
        int cast = castType(tokens[*position]);
        if (cast) {
            ++*position;
            if (tokens[*position][0] != ')') {
                g_reportFile = castFile;
                g_reportLine = 671;
                Game_Report(1, castMessage);
                return -1.0;
            } else {
                ++*position;
                value = provisional_sub_3030(context, position, limit, integers,
                    numbers, tokens, types, outType, outInteger, error);
                if (cast != 1) {
                    *outType = 0;
                } else {
                    *outType = 1;
                    value = (int)value;
                }
            }
        } else {
            value = Expressn_EvalEquality(context, position, limit, integers,
                numbers, tokens, types, outType, outInteger, error);
            if (tokens[*position][0] != ')') {
                g_reportFile = groupFile;
                g_reportLine = 705;
                Game_Report(1, groupMessage);
                return -1.0;
            } else {
                ++*position;
            }
        }
    } else {
        value = readAtom(context, position, limit, integers, numbers, tokens, types,
            outType, outInteger, error);
    }
    return value;
}

extern "C" double provisional_sub_3030(void *context, int *position, int limit,
    int *integers, double *numbers, Token *tokens, int *types,
    int *outType, int *outInteger, int *error)
{
    int negative = 0;
    if (tokens[*position][0] == '-') {
        negative = 1;
        ++*position;
    }

    double value = readPrimary(context, position, limit, integers, numbers, tokens, types,
            outType, outInteger, error);
    if (*outType) {
        if (negative) *outInteger = -*outInteger;
        return *outInteger;
    }
    if (negative) value = -value;
    *outInteger = (int)value;
    return value;
}

extern "C" {
char castFile[] = "D:\\Dev\\Projects\\DarkReign\\Expressn.c";
char groupFile[] = "D:\\Dev\\Projects\\DarkReign\\Expressn.c";
char lookupFile[] = "D:\\Dev\\Projects\\DarkReign\\Expressn.c";
char castMessage[] = "Unmatched parenthesis in type-casting";
char groupMessage[] = "Unmatched parentheses";
char lookupMessage[] = "Variable %s not declared.";
}
