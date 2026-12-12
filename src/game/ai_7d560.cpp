// LP64 override for src/ai_7d560.cpp (Endcond_DestroyCriteria).
// Separates CRIT_MOVE_UNITS_TO_REGION (u.moveUnits: int + void* + GenList*)
// from destroy/capture list criteria (u.idList: int + int + GenList*) to match
// Tfendcnd_ReadCriteria (src/tfendcnd_99190.cpp) on LP64.
#include "genllist_types.h"

enum EndcondCriteriaType {
    CRIT_OR                    = 0x00,
    CRIT_AND                   = 0x01,
    CRIT_NOT                   = 0x02,
    CRIT_BUILD_BUILDING        = 0x05,
    CRIT_BUILD_UNIT            = 0x06,
    CRIT_MOVE_UNITS_TO_REGION  = 0x07,
    CRIT_DESTROY_BUILDING      = 0x08,
    CRIT_DESTROY_UNIT          = 0x09,
    CRIT_CAPTURE_UNIT          = 0x0a,
    CRIT_DESTROY_BUILDING_TYPE = 0x13,
    CRIT_STEAL_PLAN            = 0x18,
    CRIT_BEGIN_BUILD_BUILDING  = 0x1b,
    CRIT_KILL_UNIT_TYPE        = 0x1e,
    CRIT_ONCE                  = 0x1f,
    CRIT_EVAL_TEAM             = 0x21,
    CRIT_TEAM_DESTROY_BUILDING = 0x23,
    CRIT_TEAM_DESTROY_UNIT     = 0x24
};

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

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
void __fastcall GLL_Destroy(GenList *gll, void (__fastcall *destroy)(void *));
void __fastcall Endcond_DestroyCriteria(EndcondCriteria *criteria);
}

extern "C" void __fastcall Endcond_DestroyCriteria(EndcondCriteria *criteria)
{
    switch (criteria->type) {
    case CRIT_OR:
    case CRIT_AND:
        GLL_Destroy(criteria->u.composite.children, (void (__fastcall *)(void *))Endcond_DestroyCriteria);
        break;
    case CRIT_NOT:
    case CRIT_ONCE:
    case CRIT_EVAL_TEAM:
        Endcond_DestroyCriteria(criteria->u.unary.child);
        break;
    case CRIT_BUILD_BUILDING:
    case CRIT_BUILD_UNIT:
    case CRIT_DESTROY_BUILDING_TYPE:
    case CRIT_BEGIN_BUILD_BUILDING:
    case CRIT_KILL_UNIT_TYPE:
        Game_FreeSlot(&criteria->u.namedCount.name);
        break;
    case CRIT_MOVE_UNITS_TO_REGION:
        GLL_Destroy(criteria->u.moveUnits.ids, 0);
        break;
    case CRIT_DESTROY_BUILDING:
    case CRIT_DESTROY_UNIT:
    case CRIT_CAPTURE_UNIT:
    case CRIT_TEAM_DESTROY_BUILDING:
    case CRIT_TEAM_DESTROY_UNIT:
        GLL_Destroy(criteria->u.idList.ids, 0);
        break;
    case CRIT_STEAL_PLAN:
        Game_FreeSlot(&criteria->u.stealPlan.name);
        break;
    default:
        break;
    }
    Game_FreeSlot(&criteria);
}
