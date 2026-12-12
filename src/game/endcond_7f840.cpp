#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x7f840 (Endcond.c routine at 0x7f840).
// Names and struct layouts are provisional pending full Endcond.c / AI recovery.
#include "genllist_types.h"

extern "C" {

// Existing claims / bindings
extern int __fastcall GLL_Visit(GenList *gll, int (__fastcall *visit)(int, int));
extern void __fastcall provisional_sub_6ac30(GenList *gll);
extern void *__fastcall GLL_GetCurrentReference(GenList *gll);
extern void __fastcall provisional_sub_6ae90(GenList *gll);
extern void *__fastcall Ai_FindSpecialForces(int sf_id);
extern void *__fastcall provisional_Unitinit_c_routine_at_0x72810(const char *unit_name);
extern void __cdecl Game_Report(int level, const char *fmt, ...);
extern void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int amount);
extern void *__fastcall provisional_sub_638b0(void *msg_name);
extern void __fastcall Gamemsg_Play(void *msg_def);
extern void __fastcall Team_SetRelationship(int team, int other_team, int relation);
extern const char *g_reportFile;
extern int g_reportLine;
extern const char retail_source_path_001ea9d8[];
extern const char retail_source_path_001eaa04[];
extern const char retail_source_path_001eaa28[];
extern const char retail_source_path_001eaa80[];
extern const char retail_source_path_001eaaac[];
extern const char retail_source_path_001eaad8[];
extern const char retail_source_path_001eab04[];
extern const char retail_source_path_001eab30[];
extern const char retail_source_path_001eab74[];
extern const char retail_source_path_001eabc0[];

// Unbound callees and globals (recorded in missing_bindings for parent review)
extern int __fastcall Endcond_ResetTimerNode(int data, int index);
extern void __fastcall provisional_sub_8a010(void *sfptr, void *unit_type, int count);
extern void __fastcall Ai_GiveSpecialForces(void *sfptr, int value);
extern void *__fastcall Region_FindById(int region_id);
extern void __fastcall Ai_TriggerSpecialForces(void *sfptr, int x1, int y1, int x2, int y2);
extern void __fastcall Ai_ReleaseSpecialForces(void *sfptr);
extern void __fastcall AiBuild_AdjustTeamCredits(int team, int amount);
extern void __fastcall Sound_StopAllSamples(void);
extern void __fastcall AI_RegionTweak(int team, int a2, int a3, int a4, int x1, int y1, int x2, int y2);
extern void __fastcall Ai_SwitchAip(int team, void *value);
extern int g_endcondBitMasks_1ea3b0[8];
extern unsigned char g_endcondFlags_319258[];

typedef struct EndcondSfHave {
    int sf_id;
    char unit_name[64];
    void *unit_type;
    int count;
} EndcondSfHave;

typedef struct EndcondSfGive {
    int sf_id;
    int value;
} EndcondSfGive;

typedef struct EndcondSfTrig {
    int sf_id;
    int region_id;
} EndcondSfTrig;

typedef struct EndcondRegion {
    int pad_00;
    unsigned char type;
    unsigned char pad_05[3];
    int x1;
    int y1;
    int x2;
    int y2;
} EndcondRegion;

typedef struct EndcondTeamFunds {
    int team;
    int amount;
} EndcondTeamFunds;

typedef struct EndcondFlagOp {
    int index;
    int value;
} EndcondFlagOp;

typedef struct EndcondRegionAction {
    EndcondRegion *region_ptr;
    int pad_04;
    int arg_08;
    int arg_0c;
    int arg_10;
} EndcondRegionAction;

typedef struct EndcondAction {
    GenList *list_00;
    GenList *region_actions;
    GenList *flag_ops;
    GenList *sfhave_list;
    GenList *sftrig_list;
    GenList *sfclear_list;
    GenList *sfgive_list;
    GenList *funds_list;
    GenList *msg_list;
    int pad_24[4];
    void *field_34;
    int pad_38[4];
    int *relations;
    int trigger_332f0;
} EndcondAction;

#define RT_RECTANGLE 0

void __fastcall provisional_sub_7f840(EndcondAction *action, int team, int unused_flag)
{
    (void)unused_flag;

    if (action->list_00) {
        GLL_Visit(action->list_00, Endcond_ResetTimerNode);
    }

    if (action->sfhave_list) {
        provisional_sub_6ac30(action->sfhave_list);
        while (!GLL_OffRight(action->sfhave_list)) {
            EndcondSfHave *sfhave = (EndcondSfHave *)GLL_GetCurrentReference(action->sfhave_list);
            if (!sfhave) {
                Game_Assert(1945, retail_source_path_001ea9d8, "sfhave");
            }
            void *sfptr = Ai_FindSpecialForces(sfhave->sf_id);
            if (!sfptr) {
                Game_Assert(1950, retail_source_path_001eaa04, "sfptr");
            }
            if (!sfhave->unit_type) {
                sfhave->unit_type = provisional_Unitinit_c_routine_at_0x72810(sfhave->unit_name);
            }
            if (!sfhave->unit_type) {
                g_reportFile = retail_source_path_001eaa28;
                g_reportLine = 1961;
                Game_Report(1, "No such unit type special forces have [%s]", sfhave->unit_name);
            } else {
                provisional_sub_8a010(sfptr, sfhave->unit_type, sfhave->count);
            }
            provisional_sub_6ae90(action->sfhave_list);
        }
    }

    if (action->sfgive_list) {
        provisional_sub_6ac30(action->sfgive_list);
        while (!GLL_OffRight(action->sfgive_list)) {
            EndcondSfGive *sfgive = (EndcondSfGive *)GLL_GetCurrentReference(action->sfgive_list);
            if (!sfgive) {
                Game_Assert(1979, retail_source_path_001eaa80, "sfgive");
            }
            void *sfptr = Ai_FindSpecialForces(sfgive->sf_id);
            if (!sfptr) {
                Game_Assert(1984, retail_source_path_001eaaac, "sfptr");
            }
            Ai_GiveSpecialForces(sfptr, sfgive->value);
            provisional_sub_6ae90(action->sfgive_list);
        }
    }

    if (action->sftrig_list) {
        provisional_sub_6ac30(action->sftrig_list);
        while (!GLL_OffRight(action->sftrig_list)) {
            EndcondSfTrig *sftrig = (EndcondSfTrig *)GLL_GetCurrentReference(action->sftrig_list);
            if (!sftrig) {
                Game_Assert(2005, retail_source_path_001eaad8, "sftrig");
            }
            void *sfptr = Ai_FindSpecialForces(sftrig->sf_id);
            if (!sfptr) {
                Game_Assert(2010, retail_source_path_001eab04, "sfptr");
            }
            EndcondRegion *region = (EndcondRegion *)Region_FindById(sftrig->region_id);
            if (!region) {
                Game_Assert(2014, retail_source_path_001eab30, "region");
            }
            if (region->type != RT_RECTANGLE) {
                Game_Assert(2015, retail_source_path_001eab74, "region->type == RT_RECTANGLE");
            }
            Ai_TriggerSpecialForces(
                sfptr,
                region->x1 / 24,
                region->y1 / 24,
                region->x2 / 24,
                region->y2 / 24);
            provisional_sub_6ae90(action->sftrig_list);
        }
    }

    if (action->sfclear_list) {
        provisional_sub_6ac30(action->sfclear_list);
        while (!GLL_OffRight(action->sfclear_list)) {
            int sf_id = (dr_iptr)GLL_GetCurrentReference(action->sfclear_list);
            void *sfptr = Ai_FindSpecialForces(sf_id);
            if (sfptr) {
                Ai_ReleaseSpecialForces(sfptr);
            }
            provisional_sub_6ae90(action->sfclear_list);
        }
    }

    if (action->funds_list) {
        provisional_sub_6ac30(action->funds_list);
        while (!GLL_OffRight(action->funds_list)) {
            EndcondTeamFunds *entry = (EndcondTeamFunds *)GLL_GetCurrentReference(action->funds_list);
            provisional_Team_c_routine_at_0x1ca0(entry->team, entry->amount);
            AiBuild_AdjustTeamCredits(entry->team, entry->amount);
            provisional_sub_6ae90(action->funds_list);
        }
    }

    if (action->flag_ops) {
        provisional_sub_6ac30(action->flag_ops);
        while (!GLL_OffRight(action->flag_ops)) {
            EndcondFlagOp *op = (EndcondFlagOp *)GLL_GetCurrentReference(action->flag_ops);
            int byte_idx = op->index / 8;
            int bit_idx = op->index % 8;
            unsigned char mask = (unsigned char)g_endcondBitMasks_1ea3b0[bit_idx];
            g_endcondFlags_319258[byte_idx] &= (unsigned char)(255 - mask);
            if (op->value) {
                g_endcondFlags_319258[byte_idx] |= mask;
            }
            provisional_sub_6ae90(action->flag_ops);
        }
    }

    if (action->trigger_332f0) {
        Sound_StopAllSamples();
    }

    if (action->msg_list) {
        provisional_sub_6ac30(action->msg_list);
        while (!GLL_OffRight(action->msg_list)) {
            void *msg_name = GLL_GetCurrentReference(action->msg_list);
            if (msg_name) {
                void *msg_def = provisional_sub_638b0(msg_name);
                if (msg_def) {
                    Gamemsg_Play(msg_def);
                }
            }
            provisional_sub_6ae90(action->msg_list);
        }
    }

    if (action->relations) {
        for (int i = 0; i < 8; i++) {
            if (team != i) {
                Team_SetRelationship(team, i, action->relations[i]);
            }
        }
    }

    if (action->region_actions) {
        provisional_sub_6ac30(action->region_actions);
        while (!GLL_OffRight(action->region_actions)) {
            EndcondRegionAction *ra = (EndcondRegionAction *)GLL_GetCurrentReference(action->region_actions);
            if (ra->region_ptr->type != RT_RECTANGLE) {
                Game_Assert(2122, retail_source_path_001eabc0, "ra->region.ptr->type == RT_RECTANGLE");
            }
            AI_RegionTweak(
                team,
                ra->arg_08,
                ra->arg_0c,
                ra->arg_10,
                ra->region_ptr->x1 / 24,
                ra->region_ptr->y1 / 24,
                ra->region_ptr->x2 / 24,
                ra->region_ptr->y2 / 24);
            provisional_sub_6ae90(action->region_actions);
        }
    }

    if (action->field_34) {
        Ai_SwitchAip(team, action->field_34);
    }
}

}
