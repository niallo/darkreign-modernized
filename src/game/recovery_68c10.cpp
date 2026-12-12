// LP64 override for src/recovery_68c10.cpp (Parts_SetFacingImmediate / provisional_sub_68c10).
// Uses canonical LP64 UnitPart layout.

#include "retail_strings.h"
#include "unit_part.h"

struct PartMotionState {
    int mode;
    int targetFacing;
    unsigned char reserved08[0x24 - 0x08];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Report(int level, const char *format, ...);

extern const char *g_reportFile;
extern int g_reportLine;

extern const char retail_source_path_001e4968[];
extern const char retail_source_path_001e4b00[];
extern const char retail_source_path_001e4b24[];

extern const char partsFacingAssertPart[];
extern const char partsFacingAssertState[];
extern const char partsFacingUnhandledCase[];
}

static inline void setPartStateFacing(PartMotionState *state, int facing) {
    if (!state) {
        DR_ASSERT_AT(1504, retail_source_path_001e4968, partsFacingAssertState, "state");
    }
    state->mode = 3;
    state->targetFacing = (facing & 0xff) << 16;
}

extern "C" void __fastcall Parts_SetFacingImmediate(UnitPart *p, int facing) {
    if (!p) {
        DR_ASSERT_AT(1648, retail_source_path_001e4b00, partsFacingAssertPart, "p");
    }

    PartMotionState *primary = reinterpret_cast<PartMotionState *>(&p->kind);
    PartMotionState *secondary = reinterpret_cast<PartMotionState *>(&p->motionState);

    switch (primary->mode) {
    case 0:
    case 1:
    case 3:
    case 4:
        setPartStateFacing(primary, facing);
        secondary->mode = 0;
        break;

    case 2:
        setPartStateFacing(secondary, facing);
        break;

    default:
        g_reportFile = DR_STR(retail_source_path_001e4b24, "D:\\Dev\\Projects\\DarkReign\\Parts.c");
        g_reportLine = 1664;
        Game_Report(1, DR_STR(partsFacingUnhandledCase, "Unhandled case"));
        break;
    }
}
