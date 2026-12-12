// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE [0x4f8e0, 0x4f981) (161 bytes).
// Aibuild.c routine (line 5228); original function name (provisional_sub_4f8e0)
// and complete struct layouts remain provisional.
// Account / PriorityLevel / AccountNode views agree with src/aibuild_allocate_program.cpp
// and src/aibuild_init_priority_level.cpp.

#include "retail_strings.h"

enum {
    AIBUILD_MAX_ACCOUNTS = 32
};

struct AibuildAccountNode {
    unsigned short item;
    int amount;
    int current;
};

struct AibuildPriorityLevel {
    int priority;
    int build_type;
    int number_of_nodes;
    AibuildAccountNode *node;
};

struct AibuildAccount {
    int priority_levels;
    AibuildPriorityLevel *priority_level;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);

extern const char g_aibuildAssertConstructionProgram[];
extern const char g_aibuildFreeProgramFile[];

void __fastcall Aibuild_FreeConstructionProgram(AibuildAccount **construction_program)
{
    int i;
    int j;

    if (!construction_program) {
        DR_ASSERT_FILE_AT(
            5228,
            g_aibuildFreeProgramFile,
            "D:\\Dev\\Projects\\DarkReign\\Aibuild.c",
            g_aibuildAssertConstructionProgram,
            "construction_program");
    }

    for (i = 0; i < AIBUILD_MAX_ACCOUNTS; ++i) {
        if (construction_program[i]) {
            AibuildAccount *account = construction_program[i];
            if (account->priority_level) {
                for (j = 0; j < account->priority_levels; ++j) {
                    if (account->priority_level[j].node) {
                        Game_FreeSlot(&account->priority_level[j].node);
                    }
                }
                Game_FreeSlot(&account->priority_level);
            }
            Game_FreeSlot(&account);
            construction_program[i] = 0;
        }
    }

    Game_FreeSlot(&construction_program);
}
}
