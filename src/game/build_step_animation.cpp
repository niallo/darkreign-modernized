// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc3d20, 0xc3ddc) (188 bytes).
// Source unit: Build.c (Game_Assert at line 740, file 0x1fab18, condition 0x1fab14 "b").
// Queue provenance: provisional_sub_c3d20. Proposed semantic name: Build_StepAnimation.

#include "retail_strings.h"
#include "team.h"

struct Overlay;

struct BuildingAnimView {
    void *definition;
    Overlay *groundOverlay;
    Overlay *baseOverlay;
    Overlay *animOverlay;
    unsigned char unknown10[0x40];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[56];
#endif
    int team;
    int state;
};

extern "C" {

extern int g_viewTeam;  // RVA 0x34d664 (_g_viewTeam)

// Missing from config/bindings.json (COFF underscore symbols):
//   0x1fab14: "b"
//   0x1fab18: "D:\\Dev\\Projects\\DarkReign\\Build.c" (non-underscore key retail_source_path_001fab18 exists)
extern const char g_buildStepAnimAssertCond[];
extern const char g_buildStepAnimAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Ovl_AdvanceAnimation(Overlay *overlay);  // RVA 0x75d80
int __fastcall provisional_Ovl_c_routine_at_0x75580(Overlay *overlay);        // RVA 0x75580
int __fastcall Build_UpdateAnimation(BuildingAnimView *b, int animtype, int mode);  // RVA 0xc3930

void __fastcall Build_StepAnimation(BuildingAnimView *b) {
    int animFinished = 1;

    if (!b) {
        DR_ASSERT_FILE_AT(
            740,
            g_buildStepAnimAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildStepAnimAssertCond,
            "b");
    }

    if (b->animOverlay) {
        if ((b->state >= 9 && b->state <= 10) &&
            Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
            animFinished = 0;
        } else {
            animFinished = Ovl_AdvanceAnimation(b->animOverlay);
        }
    }

    if (animFinished) {
        if (provisional_Ovl_c_routine_at_0x75580(b->groundOverlay) == 2) {
            Build_UpdateAnimation(b, 2, 1);
            return;
        }

        switch (b->state) {
        case 2:
        case 3:
            Build_UpdateAnimation(b, 0, 1);
            break;
        case 7:
            Build_UpdateAnimation(b, 3, 1);
            break;
        default:
            Build_UpdateAnimation(b, 1, 1);
            break;
        }
    }
}

}  // extern "C"
