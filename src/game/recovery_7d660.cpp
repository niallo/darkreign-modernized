// LP64 override for src/recovery_7d660.cpp (Endcond_DestroyCondition).
// Uses the same LP64 EndcondCriteria union layout as src/ai_7d560.cpp.

#include "genllist_types.h"

struct EndcondCriteria {
    short type;
    short reserved;
    union {
        struct {
            GenList *children;
        } composite;
        struct {
            EndcondCriteria *child;
        } unary;
        struct {
            int firstWord;
            int secondWord;
            char *name;
        } namedCount;
        struct {
            int regionId;
            void *region;
            GenList *ids;
        } moveUnits;
        struct {
            int firstWord;
            int secondWord;
            GenList *ids;
        } idList;
        struct {
            char *name;
        } stealPlan;
    } u;
};

struct EndcondCondition {
    unsigned char header00[0x10];
    EndcondCriteria *payload;
};

extern "C" {
void __fastcall Game_FreeSlot(void **slot);
void __fastcall GLL_Destroy(void *list, void (__fastcall *destructor)(void *));
void __fastcall Endcond_DestroyCriteria(EndcondCriteria *criteria);

void __fastcall Endcond_DestroyCondition(EndcondCondition *condition)
{
    EndcondCriteria *payload = condition->payload;

    if (payload) {
        switch (payload->type) {
        case 0:
        case 1:
            GLL_Destroy(payload->u.composite.children, (void (__fastcall *)(void *))Endcond_DestroyCriteria);
            break;
        case 2:
        case 31:
        case 33:
            Endcond_DestroyCriteria(payload->u.unary.child);
            break;
        case 5:
        case 6:
        case 19:
        case 27:
        case 30:
            Game_FreeSlot((void **)&payload->u.namedCount.name);
            break;
        case 7:
            GLL_Destroy(payload->u.moveUnits.ids, 0);
            break;
        case 8:
        case 9:
        case 10:
        case 35:
        case 36:
            GLL_Destroy(payload->u.idList.ids, 0);
            break;
        case 24:
            Game_FreeSlot((void **)&payload->u.stealPlan.name);
            break;
        default:
            break;
        }

        Game_FreeSlot((void **)&payload);
    }
    Game_FreeSlot((void **)&condition);
}
}
