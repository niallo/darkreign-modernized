// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81b10, 0x81c39) (297 bytes).
// Original source unit: D:\Dev\Projects\DarkReign\saveget.c (line 644).
// Queue symbol: @provisional_81b10@4.
// Semantic name: SaveGet_RegisterCriteriaPointers (@SaveGet_RegisterCriteriaPointers@4).
// Save type 0x58 (CRITERIA, 28 bytes) pointer registration callback.

#include "game_error.h"
#include "retail_strings.h"

struct EndcondCriteriaNode {
    short kind;         // +0x00: endcondition criteria node type (0..36)
    short reserved;     // +0x02
    void *childSlot;    // +0x04: CNBOOLGLLHEADER (0x65), CRITERIA (0x58), or VOID (0x01)
    void *regionSlot;   // +0x08: REGION (0x5a)
    void *payloadSlot;  // +0x0c: REGION (0x5a), CNDESTITEMGLLHEADER (0x67), or VOID (0x01)
    int reserved10[3];  // +0x10..+0x1b (total CRITERIA size = 0x1c / 28 bytes)
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// Retail .data strings in saveget.c:
extern const char g_saveGetCriteriaErrorFile[];     // RVA 0x1eb02c: "D:\\Dev\\Projects\\DarkReign\\saveget.c"
extern const char g_saveGetInvalidEndcondFormat[];  // RVA 0x1eb050: "Endcondition node type %d invalid - cannot be saved."
}

extern "C" void __fastcall SaveGet_RegisterCriteriaPointers(EndcondCriteriaNode *node)
{
    int kind = node->kind;

    switch (kind) {
    case 0:
    case 1:
        Save_RegisterPointer(&node->childSlot, node->childSlot, 0x65);
        break;

    case 2:
    case 31:
    case 33:
        Save_RegisterPointer(&node->childSlot, node->childSlot, 0x58);
        break;

    case 3:
    case 4:
    case 25:
    case 26:
    case 29:
        Save_RegisterPointer(&node->payloadSlot, node->payloadSlot, 0x5a);
        break;

    case 5:
    case 6:
    case 19:
    case 27:
    case 30:
        Save_RegisterPointer(&node->regionSlot, node->regionSlot, 0x5a);
        Save_RegisterPointer(&node->payloadSlot, node->payloadSlot, 0x01);
        break;

    case 7:
    case 8:
    case 9:
    case 10:
    case 35:
    case 36:
        Save_RegisterPointer(&node->regionSlot, node->regionSlot, 0x5a);
        Save_RegisterPointer(&node->payloadSlot, node->payloadSlot, 0x67);
        break;

    case 24:
        Save_RegisterPointer(&node->childSlot, node->childSlot, 0x01);
        break;

    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
    case 22:
    case 23:
    case 28:
    case 32:
    case 34:
        break;

    default:
        g_errorFile = DR_STR(g_saveGetCriteriaErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 644;
        Game_Error(
            4,
            DR_STR(g_saveGetInvalidEndcondFormat, "Endcondition node type %d invalid - cannot be saved."),
            kind);
        break;
    }
}
