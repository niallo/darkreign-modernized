// LP64 override for src/recovery_68830.cpp (Parts_SetTurnTarget / provisional_sub_68830, RVA 0x68830).
// Matches canonical LP64 UnitPartUpdateView offsets (current at 44, pending at 80, stateTimer at 152, direction at 176).

#include "retail_strings.h"

struct PartState {
    int kind;                         // +0x00
    unsigned int targetDirection;     // +0x04
    unsigned int payload[7];          // +0x08..+0x23 (total 0x24 bytes = 9 dwords)
};

struct PartRecord {
    void *type;                       // 0..7
    int id;                           // 8..11
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_current[32]; // 12..43
    PartState currentState;           // 44..79
    PartState nextState;              // 80..115
    unsigned char unknown50[36];      // 116..151
    int stateTimer;                   // 152..155
    unsigned char unknown6c[20];      // 156..175
    unsigned int direction;           // 176..179
#else
    PartState currentState;           // +0x08..+0x2b
    PartState nextState;              // +0x2c..+0x4f
    unsigned char unknown50[0x18];    // +0x50..+0x67
    int stateTimer;                   // +0x68
    unsigned char unknown6c[0x14];    // +0x6c..+0x7f
    unsigned int direction;           // +0x80
#endif
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Report(int level, const char *message, ...);

extern const char *g_reportFile;
extern int g_reportLine;

extern const char g_partsTurnTargetCondP[];
extern const char retail_source_path_001e4990[];
extern const char retail_source_path_001e49b4[];
extern const char g_partsTurnTargetUnhandledCase[];
extern const char g_partsTurnStateCondState[];
extern const char retail_source_path_001e4394[];
}

static inline void initTurnState(PartState *state, unsigned char direction) {
    if (!state) {
        DR_ASSERT_FILE_AT(
            944,
            retail_source_path_001e4394,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_partsTurnStateCondState,
            "state"
        );
    }
    state->kind = 1;
    state->targetDirection = static_cast<unsigned int>(direction) << 16;
}

extern "C" void __fastcall Parts_SetTurnTarget(PartRecord *p, int direction) {
    if (!p) {
        DR_ASSERT_FILE_AT(
            1540,
            retail_source_path_001e4990,
            "D:\\Dev\\Projects\\DarkReign\\Parts.c",
            g_partsTurnTargetCondP,
            "p"
        );
    }

    switch (p->currentState.kind) {
        case 0:
        case 1:
        case 3:
        case 4:
            initTurnState(&p->currentState, direction);
            p->nextState.kind = 0;
            if (p->direction == p->currentState.targetDirection) {
                p->currentState = p->nextState;
                p->nextState.kind = 0;
                p->stateTimer = 0;
            }
            break;

        case 2:
            initTurnState(&p->nextState, direction);
            break;

        default:
            g_reportFile = DR_STR(retail_source_path_001e49b4, "D:\\Dev\\Projects\\DarkReign\\Parts.c");
            g_reportLine = 1560;
            Game_Report(1, DR_STR(g_partsTurnTargetUnhandledCase, "Unhandled case"));
            break;
    }
}
