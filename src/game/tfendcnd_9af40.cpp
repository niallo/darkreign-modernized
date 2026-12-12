#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x9af40..0x9b32f
// (Tfendcnd.c conditional state text writer).
// Names describe observed roles; original names and complete owner types remain provisional.
#include "genllist_types.h"
#include <stdio.h>

struct ProvisionalCondStateContainer {
    GenList *states;
};

struct ProvisionalCondition {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    void *criteria;
    char name[1];
};

struct ProvisionalIntPair {
    int first;
    int second;
};

struct ProvisionalRegionPri {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
};

struct ProvisionalCondState {
    GenList *conditions;             // +0x00
    GenList *adjustRegionPri;        // +0x04
    GenList *flags;                  // +0x08
    GenList *haveSpecial;            // +0x0c
    GenList *triggerSpecialForces;   // +0x10
    GenList *releaseSpecialForces;   // +0x14
    GenList *giveSpecialForces;      // +0x18
    GenList *bonusCredits;           // +0x1c
    GenList *triggerMessages;        // +0x20
    char aipFile[13];                // +0x24
    int aipAuxiliary;                // +0x34
    char messageFile[13];            // +0x38
    int *alliances;                  // +0x48
    int stopMessages;                // +0x4c
};

extern "C" {
void __fastcall provisional_sub_6ac30(GenList *gll);
void *__fastcall GLL_GetCurrentReference(GenList *gll);
void __fastcall provisional_sub_6ae90(GenList *gll);
int __fastcall Tfendcnd_WriteCriteria(FILE *fp, void *criteria, int indent);

// Distinct non-pooled .data string literals in retail Tfendcnd.c (RVA 0x1f34e4..0x1f3684):
extern const char provisional_data_1f34e4[]; // "  ;\n  ; Conditional State #%d\n  ;\n"
extern const char provisional_data_1f3508[]; // "DefineCondState"
extern const char provisional_data_1f3518[]; // "  %s()\n  {\n"
extern const char provisional_data_1f3524[]; // "DefineCondition"
extern const char provisional_data_1f3534[]; // "    %s(%d %d %d %d \"%s\")\n    {\n"
extern const char provisional_data_1f3554[]; // "    }\n"
extern const char provisional_data_1f355c[]; // "TriggerSpecialForces"
extern const char provisional_data_1f3574[]; // "    %s(%d %d)\n"
extern const char provisional_data_1f3584[]; // "ReleaseSpecialForces"
extern const char provisional_data_1f359c[]; // "    %s(%d)\n"
extern const char provisional_data_1f35a8[]; // "GiveSpecialForces"
extern const char provisional_data_1f35bc[]; // "    %s(%d %d)\n"
extern const char provisional_data_1f35cc[]; // "BonusCredits"
extern const char provisional_data_1f35dc[]; // "    %s(%d %d)\n"
extern const char provisional_data_1f35ec[]; // "TriggerMessage"
extern const char provisional_data_1f35fc[]; // "    %s(%s)\n"
extern const char provisional_data_1f3608[]; // "SetAlliance"
extern const char provisional_data_1f3614[]; // "    %s("
extern const char provisional_data_1f361c[]; // " "
extern const char provisional_data_1f3620[]; // "%d"
extern const char provisional_data_1f3624[]; // ")\n"
extern const char provisional_data_1f3628[]; // "AdjustRegionPri"
extern const char provisional_data_1f3638[]; // "    %s(%d %d %d %d)\n"
extern const char provisional_data_1f3650[]; // "SetAIPFile"
extern const char provisional_data_1f365c[]; // "    %s(%s)\n"
extern const char provisional_data_1f3668[]; // "SetMessageFile"
extern const char provisional_data_1f3678[]; // "    %s(%s)\n"
extern const char provisional_data_1f3684[]; // "  }\n"

void __fastcall provisional_sub_9af40(FILE *fp, ProvisionalCondStateContainer *container)
{
    if (container->states) {
        provisional_sub_6ac30(container->states);
        while (!GLL_OffRight(container->states)) {
            ProvisionalCondState *state = (ProvisionalCondState *)GLL_GetCurrentReference(container->states);

            fprintf(fp, provisional_data_1f34e4, container->states->pos);
            fprintf(fp, provisional_data_1f3518, provisional_data_1f3508);

            if (state->conditions) {
                provisional_sub_6ac30(state->conditions);
                while (!GLL_OffRight(state->conditions)) {
                    ProvisionalCondition *cond = (ProvisionalCondition *)GLL_GetCurrentReference(state->conditions);
                    fprintf(
                        fp,
                        provisional_data_1f3534,
                        provisional_data_1f3524,
                        cond->field_00,
                        cond->field_08,
                        cond->field_04,
                        cond->field_0c,
                        cond->name);
                    Tfendcnd_WriteCriteria(fp, cond->criteria, 6);
                    fprintf(fp, provisional_data_1f3554);
                    provisional_sub_6ae90(state->conditions);
                }
            }

            if (state->triggerSpecialForces) {
                provisional_sub_6ac30(state->triggerSpecialForces);
                while (!GLL_OffRight(state->triggerSpecialForces)) {
                    ProvisionalIntPair *item = (ProvisionalIntPair *)GLL_GetCurrentReference(state->triggerSpecialForces);
                    fprintf(fp, provisional_data_1f3574, provisional_data_1f355c, item->first, item->second);
                    provisional_sub_6ae90(state->triggerSpecialForces);
                }
            }

            if (state->releaseSpecialForces) {
                provisional_sub_6ac30(state->releaseSpecialForces);
                while (!GLL_OffRight(state->releaseSpecialForces)) {
                    int val = (dr_iptr)GLL_GetCurrentReference(state->releaseSpecialForces);
                    fprintf(fp, provisional_data_1f359c, provisional_data_1f3584, val);
                    provisional_sub_6ae90(state->releaseSpecialForces);
                }
            }

            if (state->giveSpecialForces) {
                provisional_sub_6ac30(state->giveSpecialForces);
                while (!GLL_OffRight(state->giveSpecialForces)) {
                    ProvisionalIntPair *item = (ProvisionalIntPair *)GLL_GetCurrentReference(state->giveSpecialForces);
                    fprintf(fp, provisional_data_1f35bc, provisional_data_1f35a8, item->first, item->second);
                    provisional_sub_6ae90(state->giveSpecialForces);
                }
            }

            if (state->bonusCredits) {
                provisional_sub_6ac30(state->bonusCredits);
                while (!GLL_OffRight(state->bonusCredits)) {
                    ProvisionalIntPair *item = (ProvisionalIntPair *)GLL_GetCurrentReference(state->bonusCredits);
                    fprintf(fp, provisional_data_1f35dc, provisional_data_1f35cc, item->first, item->second);
                    provisional_sub_6ae90(state->bonusCredits);
                }
            }

            if (state->triggerMessages) {
                provisional_sub_6ac30(state->triggerMessages);
                while (!GLL_OffRight(state->triggerMessages)) {
                    const char *msg = (const char *)GLL_GetCurrentReference(state->triggerMessages);
                    fprintf(fp, provisional_data_1f35fc, provisional_data_1f35ec, msg);
                    provisional_sub_6ae90(state->triggerMessages);
                }
            }

            if (state->alliances) {
                int i;
                fprintf(fp, provisional_data_1f3614, provisional_data_1f3608);
                for (i = 0; i < 8; i++) {
                    int code;
                    if (i != 0) {
                        fprintf(fp, provisional_data_1f361c);
                    }
                    switch (state->alliances[i]) {
                        case 2:
                            code = 1;
                            break;
                        case 4:
                            code = 2;
                            break;
                        default:
                            code = 0;
                            break;
                    }
                    fprintf(fp, provisional_data_1f3620, code);
                }
                fprintf(fp, provisional_data_1f3624);
            }

            if (state->adjustRegionPri) {
                provisional_sub_6ac30(state->adjustRegionPri);
                while (!GLL_OffRight(state->adjustRegionPri)) {
                    ProvisionalRegionPri *item = (ProvisionalRegionPri *)GLL_GetCurrentReference(state->adjustRegionPri);
                    fprintf(
                        fp,
                        provisional_data_1f3638,
                        provisional_data_1f3628,
                        item->field_04,
                        item->field_08,
                        item->field_0c,
                        item->field_10);
                    provisional_sub_6ae90(state->adjustRegionPri);
                }
            }

            if (state->aipFile[0] != '\0') {
                fprintf(fp, provisional_data_1f365c, provisional_data_1f3650, state->aipFile);
            }

            if (state->messageFile[0] != '\0') {
                fprintf(fp, provisional_data_1f3678, provisional_data_1f3668, state->messageFile);
            }

            fprintf(fp, provisional_data_1f3684);
            provisional_sub_6ae90(container->states);
        }
    }
}
}
