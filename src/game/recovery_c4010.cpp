// Retail RVA 0xc4010 (39 bytes), queue symbol: provisional_sub_c4010
// Source clue: D:\Dev\Projects\DarkReign\Build.c line 861, condition "b"

#include "retail_strings.h"

struct BuildNode {
    unsigned char padding0[0x58];
    int timerRemaining;
    int timerDuration;
};

extern "C" {
extern char g_buildSetTimerAssertCond[];
extern char g_buildSetTimerAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

extern "C" void __fastcall Build_SetTimer(BuildNode *building, int timerValue) {
    if (building == 0) {
        DR_ASSERT_FILE_AT(
            861,
            g_buildSetTimerAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetTimerAssertCond,
            "b"
        );
    }

    building->timerDuration = timerValue;
    building->timerRemaining = timerValue;
}
