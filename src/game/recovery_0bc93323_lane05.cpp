// GOG 2.1.0.46 DKREIGN.EXE. Semantic names describe observed operations;
// original names and unused argument types remain unknown. See lane handoff.
#include "unit_part.h"
#include "explosion.h"
#include "sortdisp.h"
#include "save_condition.h"
#include "retail_strings.h"

// Gamemsg.c byte property; the meaning of the property is not established.
struct GamemsgByteProperty { unsigned char precedingProperties[0x50]; unsigned char value; };
// Intrusive list nodes carry two links before the user payload.
struct PayloadListNode { PayloadListNode *next, *previous; };
// Parts.c tracked explosion view, at the offset used by the adjacent health path.
struct PartExplosionState { unsigned char precedingState[0xa8]; ExplosionId trackedExplosion; };
struct EndcondStateTransitions { GenList *transitions; };
// CONDTREE save descriptor: tag 0x40, size 0x14. Fields not registered are scalars.
struct ConditionTreeRecord { void *root; unsigned scalarState[3]; void *text; };
extern "C" {
extern UnitPart *g_freePart;
extern unsigned g_allocatedPartCount;
extern unsigned g_gameTick;
extern int g_endcondCriticalDestroyCount;
extern const char *g_errorFile;
extern int g_errorLine;
extern const char g_displayAllocateFile[], g_displayAllocateCondition[];
extern const char g_endcondCriteriaFile[], g_endcondCriteriaCondition[];
void __fastcall Game_FreeSlot(void *slot);
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size);
void __cdecl Game_Error(int severity, const char *condition, ...);
int __fastcall ExplosionId_Validate(ExplosionId *id);
void __fastcall Explosion_RequestStop(ExplosionId *id);
int __fastcall GLL_Visit(GenList *, int (__fastcall *)(int, int));
int __fastcall Endcond_MarkTransitionCriticalDestroyTargets(int, int);

// RVA 0x5b4c0, formerly provisional_sub_5b4c0: empty region hook.
void __fastcall Region_NoopHook(void) {}
// RVA 0x62b30, formerly provisional_sub_62b30: writes exactly one byte.
void __fastcall Gamemsg_SetByteProperty(GamemsgByteProperty *message, unsigned char value) { message->value = value; }
// RVA 0x64a60, formerly provisional_sub_64a60: guard list and node, expose payload.
void *__fastcall PayloadList_GetNodeData(void *list, PayloadListNode *node) {
    if (list && node) return node + 1;
    return 0;
}
// RVA 0x67680, formerly provisional_sub_67680.
void __fastcall Parts_FreeUnusedNodes(void) {
    while (g_freePart) {
        UnitPart *next = g_freePart->next;
        Game_FreeSlot(&g_freePart);
        g_freePart = next;
        --g_allocatedPartCount;
    }
}
// RVA 0x69d50, formerly provisional_sub_69d50.
void __fastcall Parts_StopTrackedExplosion(PartExplosionState *part) {
    ExplosionId *id = &part->trackedExplosion;
    if (ExplosionId_Validate(id) && id->explosion->tracksPart) Explosion_RequestStop(id);
}
// RVA 0x70c10, formerly provisional_sub_70c10: empty edit-character hook.
void __fastcall EditChars_NoopHook(void) {}
// RVA 0x71bc0, formerly provisional_sub_71bc0. Unsigned wrap is intentional.
int __fastcall Game_IsOutsideTickInterval(unsigned start, unsigned duration) {
    unsigned elapsed = g_gameTick - start;
    if (elapsed < duration && g_gameTick >= start) return 0;
    return 1;
}
// RVA 0x7bb20, formerly provisional_sub_7bb20, Sortdisp.c line 54.
SortDisplayElement *__fastcall SortDisplay_AllocateElement(void) {
    SortDisplayElement *element = (SortDisplayElement *)Game_AllocateZeroed(1, sizeof(SortDisplayElement));
    if (!element) {
        g_errorFile = DR_STR(g_displayAllocateFile, "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c");
        g_errorLine = 54;
        Game_Error(3, DR_STR(g_displayAllocateCondition, "displayelement"));
    }
    return element;
}
// RVA 0x7d380, formerly provisional_sub_7d380.
void __fastcall Endcond_MarkStateCriticalDestroyTargets(EndcondStateTransitions *state) {
    g_endcondCriticalDestroyCount = 0;
    if (state->transitions) GLL_Visit(state->transitions, Endcond_MarkTransitionCriticalDestroyTargets);
}
// RVA 0x7d780: existing bound callback, argument intentionally unused.
void __fastcall Endcond_NoopDestroyItem(void *item) {}
// RVA 0x7d9e0, formerly provisional_sub_7d9e0. Allocator leaves remaining fields untouched.
CriteriaNode *__fastcall Endcond_AllocateCriteria(void) {
    CriteriaNode *criteria = (CriteriaNode *)Game_Allocate(sizeof(CriteriaNode));
    if (criteria) { criteria->kind = 37; return criteria; }
    g_errorFile = DR_STR(g_endcondCriteriaFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
    g_errorLine = 476;
    Game_Error(3, DR_STR(g_endcondCriteriaCondition, "criteria"));
    return criteria;
}
// RVA 0x81550, existing @provisional_81550@4 requires parent semantic rename.
void __fastcall Save_RegisterConditionTreePointers(ConditionTreeRecord *tree) {
    Save_RegisterPointer(&tree->root, tree->root, 0x41);
    Save_RegisterPointer(&tree->text, tree->text, 1);
}
}
