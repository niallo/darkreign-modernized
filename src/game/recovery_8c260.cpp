// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x8c260..0x8c312 (178 B).
// Queue symbol: provisional_sub_8c260.
// Registers an AI construction program, its 32 account slots, priority levels, and CP nodes
// for savegame serialization.
#include "save.h"

struct AiCpNode {
    unsigned char raw[0x0c];
};

struct AiCpPriorityLevel {
    int scalar0;
    int scalar4;
    int nodeCount;
    AiCpNode *nodes;
};

struct AiCpAccount {
    int levelCount;
    AiCpPriorityLevel *levels;
};

struct AiConstructionProgram {
    AiCpAccount *accounts[32];
};

extern "C" {
void __fastcall Save_RegisterCpPriorityLevel(AiCpPriorityLevel *level);      // RVA 0x80da0
void __fastcall Save_RegisterCpAccount(AiCpAccount *account);                // RVA 0x80dc0
void __fastcall Save_RegisterConstructionProgram(AiConstructionProgram *cp); // RVA 0x80dd0
}

extern "C" void __fastcall Save_RegisterAiConstructionProgram(AiConstructionProgram *cp) {
    int i;
    int j;

    if (cp) {
        Save_RegisterConstructionProgram(cp);
        Save_RegisterBlock(0, cp, 0x7f, sizeof(AiConstructionProgram));
        for (i = 0; i < 32; i++) {
            AiCpAccount *acct = cp->accounts[i];
            if (acct) {
                Save_RegisterCpAccount(acct);
                Save_RegisterBlock(0, acct, 0x7e, sizeof(AiCpAccount));
                Save_RegisterBlock(0, acct->levels, 0x7d, acct->levelCount * sizeof(AiCpPriorityLevel));
                for (j = 0; j < acct->levelCount; j++) {
                    Save_RegisterCpPriorityLevel(&acct->levels[j]);
                    Save_RegisterBlock(0, acct->levels[j].nodes, 0x87, acct->levels[j].nodeCount * sizeof(AiCpNode));
                }
            }
        }
    }
}
