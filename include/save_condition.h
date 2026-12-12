#ifndef DR_SAVE_CONDITION_H
#define DR_SAVE_CONDITION_H

#include "dr_types.h"
// Shared CONDITION / CRITERIA savegame registration declarations recovered
// from GOG 2.1.0.46 DKREIGN.EXE (Save.c).
//
// Additive header: existing Save translation units remain untouched to preserve
// their reviewed VC4.2 object digests.
//
// Save-type table evidence (./dr save-types):
//   0x44 CONDITIONGLLHEADER  size 0x14  handler 0x81680
//   0x45 CONDITIONGLLNODE    size 0x0c  handler 0x816b0
//   0x46 CONDITION           size 0x50  handler 0x816e0 (registers +0x10 as tag 0x58)
//   0x58 CRITERIA            size 0x1c  handler 0x81b10

#include "genllist_types.h"
#include "save.h"

#ifdef __cplusplus
extern "C" {
#endif

// 28-byte CRITERIA / endcondition node record (save tag 0x58, nominal size 0x1c).
// Shared by SaveGet_RegisterCriteriaPointers (0x81b10) and
// SaveGet_RegisterEndConditionNode (0x84e50).
typedef struct CriteriaNode {
    short kind;         // +0x00: endcondition criteria node type (0..36)
    short reserved;     // +0x02
    void *childSlot;    // +0x04: CNBOOLGLLHEADER (0x65), CRITERIA (0x58), or VOID/text (0x01)
    void *regionSlot;   // +0x08: REGION (0x5a)
    void *payloadSlot;  // +0x0c: REGION (0x5a), CNDESTITEMGLLHEADER (0x67 / 0x6b), or VOID/text (0x01)
    int reserved10[3];  // +0x10..+0x1b (total CRITERIA size = 0x1c / 28 bytes)
} CriteriaNode;

typedef CriteriaNode EndcondCriteriaNode;
DR_I386_SIZE_CHECK(darkreign_assert_criteria_node_size, (sizeof(CriteriaNode) == 0x1c));

// 80-byte CONDITION record (save tag 0x46, nominal size 0x50).
// Pointer-registration handler 0x816e0 registers only the CRITERIA pointer at +0x10.
typedef struct ConditionRecord {
    unsigned char header[0x10];   // +0x00..+0x0f
    struct CriteriaNode *criteria; // +0x10 (4 B): save tag 0x58 (CRITERIA)
    unsigned char payload[0x3c];  // +0x14..+0x4f
} ConditionRecord;

// RVA 0x1eb200 ("D:\\Dev\\Projects\\DarkReign\\saveget.c") and
// RVA 0x1eb224 ("Endcondition node type %d invalid - cannot be saved.").
extern const char g_saveGetEndCondErrorFile[];
extern const char g_saveGetEndCondErrorFormat[];

// RVA 0x8e250 (claimed in src/save.cpp).
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// RVA 0x81b10 (claimed in src/save_81b10.cpp): registers pointer slots inside a
// CRITERIA node (tag 0x58, nominal size 0x1c) according to node->kind.
void __fastcall SaveGet_RegisterCriteriaPointers(struct CriteriaNode *node);

// RVA 0x84e50: walks a CRITERIA linked list/tree (tag 0x58, nominal size 0x1c),
// registering pointers via 0x81b10 and blocks via Save_RegisterBlock.
void __fastcall SaveGet_RegisterEndConditionNode(struct CriteriaNode *criteria);

// RVA 0x85060 (156 B, [0x85060, 0x850fc)): registers a CONDITIONGLLHEADER
// (0x44), its CONDITIONGLLNODE entries (0x45), each 80-byte CONDITION (0x46),
// its +0x10 CRITERIA pointer (0x58), and calls SaveGet_RegisterEndConditionNode.
void __fastcall Save_RegisterConditionList(GenList *list);

#ifdef __cplusplus
}
#endif

#endif // DR_SAVE_CONDITION_H
