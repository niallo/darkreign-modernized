// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "game_error.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Grassfire_FreeGrid(int **grid, int firstRow, int lastRow,
                                   int firstColumn, int lastColumn);

extern int g_grassfireInitialised, g_grassfireRows, g_grassfireColumns;
extern int **g_grassfireGrid;
extern int *g_grassfireScratch, *g_grassfireThis, *g_grassfireOther;
extern const char g_initialisedCondition[], g_file116[], g_file133[], g_sizeError[];
extern const char g_thisCondition[], g_file145[], g_otherCondition[], g_file146[];
extern const char g_falseCondition[], g_file234[];
}

extern "C" int __fastcall provisional_sub_62420(int **input, int **output,
    int value, int invert, int outside, int neighbours, int rows, int columns)
{
    int **grid;
    int *scratch;
    int *this_one;
    int *other;

    if (!g_grassfireInitialised)
        Game_Assert(116, g_file116, g_initialisedCondition);
    int limit = columns - 1;
    int border = invert ? (outside ? limit : 0) : (outside ? 0 : limit);

    if (rows == g_grassfireRows && columns == g_grassfireColumns) {
        grid = g_grassfireGrid;
        scratch = g_grassfireScratch;
        this_one = g_grassfireThis;
        other = g_grassfireOther;
    } else {
        // Retail reports a size mismatch before assigning the work pointers.
        // If the diagnostic returns, VC4.2 continues with their stack contents.
        g_errorFile = g_file133;
        g_errorLine = 133;
        Game_Error(4, g_sizeError);
    }
    if (!this_one)
        Game_Assert(145, g_file145, g_thisCondition);
    if (!other)
        Game_Assert(146, g_file146, g_otherCondition);

    int y, x;
    int distance, next;
    for (x = 0; x <= columns + 1; ++x)
        this_one[x] = border;
    other[0] = border;
    other[columns + 1] = border;

    for (y = 0; y <= rows - 1; ++y) {
        int *swap = other;
        other = this_one;
        this_one = swap;
        this_one[0] = border;
        for (x = 0; x < columns; ++x) {
            scratch[x] = input[y][x];
            if ((scratch[x] != value) == invert) {
                this_one[x + 1] = 0;
            } else {
                distance = this_one[x] + 1;
                next = other[x + 1] + 1;
                if (next < distance)
                    distance = next;
                if (neighbours == 8) {
                    next = other[x] + 1;
                    if (next < distance)
                        distance = next;
                    next = other[x + 2] + 1;
                    if (next < distance)
                        distance = next;
                }
                if (distance > limit)
                    distance = limit;
                this_one[x + 1] = distance;
            }
            grid[y][x] = this_one[x + 1];
        }
    }
    for (x = 0; x <= columns; ++x)
        this_one[x] = border;

    for (y = rows - 1; y >= 0; --y) {
        int *swap = other;
        other = this_one;
        this_one = swap;
        for (x = columns - 1; x >= 0; --x) {
            scratch[x] = grid[y][x];
            distance = scratch[x];
            if (!distance) {
                this_one[x + 1] = 0;
            } else {
                next = this_one[x + 2] + 1;
                if (next < distance)
                    distance = next;
                next = other[x + 1] + 1;
                if (next < distance)
                    distance = next;
                if (neighbours == 8) {
                    next = other[x + 2] + 1;
                    if (next < distance)
                        distance = next;
                    next = other[x] + 1;
                    if (next < distance)
                        distance = next;
                }
                if (distance > limit)
                    distance = limit;
                this_one[x + 1] = distance;
            }
            output[y][x] = this_one[x + 1];
        }
    }

    if (rows != g_grassfireRows || columns != g_grassfireColumns) {
        Game_Assert(234, g_file234, g_falseCondition);
        Game_FreeSlot(&scratch);
        Game_FreeSlot(&this_one);
        Game_FreeSlot(&other);
        Grassfire_FreeGrid(grid, 0, rows - 1, 0, limit);
    }
    return 0;
}
