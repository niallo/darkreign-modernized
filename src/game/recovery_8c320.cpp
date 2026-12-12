// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8c320..0x8c489.
// Queue provenance: provisional_sub_8c320. Registers loaded AIP save blocks.
// Local partial record layouts follow retail accesses and the adjacent AI save walker.
#include "linklist.h"
#include "save.h"

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

struct AiFsmEntry {
    char *names[3];
    int activeSlot;
};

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

struct AiAipRecord {
    unsigned char header[0x8c];
    AiConstructionProgram *constructionProgram;
    unsigned long *accountWeights;
    unsigned long *accountLimits;
    unsigned char trailing[0x1360 - 0x98];
};

extern "C" {
LinkList g_aiLoadedAips = {};
void __fastcall Save_RegisterCpPriorityLevel(AiCpPriorityLevel *level);
void __fastcall Save_RegisterCpAccount(AiCpAccount *account);
void __fastcall Save_RegisterConstructionProgram(AiConstructionProgram *program);
void __fastcall Save_RegisterAipCllNode(ListCell *node);
void __fastcall Save_RegisterAipCllHeader(LinkList *list);
void __fastcall Save_RegisterAipStruct(AiAipRecord *aip);
}

extern "C" void __fastcall Save_RegisterLoadedAips() {
    int i;
    int j;
    ListCell *node;

    Save_RegisterAipCllHeader(&g_aiLoadedAips);
    Save_RegisterBlock(1, &g_aiLoadedAips, 0x80, sizeof(g_aiLoadedAips));
    for (node = g_aiLoadedAips.head; node != 0; node = node->next) {
        AiAipRecord *aip;
        AiConstructionProgram *cp;

        Save_RegisterAipCllNode(node);
        Save_RegisterBlock(0, node, 0x81, sizeof(ListCell));

        aip = (AiAipRecord *)node->data;
        Save_RegisterAipStruct(aip);
        Save_RegisterBlock(0, aip, 0x56, sizeof(AiAipRecord));

        cp = aip->constructionProgram;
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

        if (aip->accountWeights) {
            Save_RegisterBlock(0, aip->accountWeights, 0x03, 0x80);
        }
        if (aip->accountLimits) {
            Save_RegisterBlock(0, aip->accountLimits, 0x03, 0x80);
        }
    }

}
