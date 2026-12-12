// Native LP64 override for src/ai_team_release.cpp (replaces raw (char*)team+0x.. pointer arithmetic).
#include "aibuild_team_lp64.h"
#include "dr_types.h"
#include "linklist.h"
#include <stddef.h>

struct AiTeamReleaseView {
    int teamNumber;                     // +0x00
    int field04;                        // +0x04
    LinkList list08;                    // +0x08 (LP64: 8..47)
    LinkList unassignedSquads;                    // +0x1c (LP64: 48..87)
    LinkList activeSquads;                    // +0x30 (LP64: 88..127)
    int nextSquadId;                    // +0x44 (LP64: 128)
    void *field48;                      // +0x48 (LP64: 136..143)
    unsigned char pad4c[208 - 144];
    int gridRows;                       // +0x84 (LP64: 208)
    int gridCols;                       // +0x88 (LP64: 212)
    void ***grid;                       // +0x8c (LP64: 216..223)
    unsigned char pad90[AITEAM_LP64_SQUAD_GRID - 224];
    void *auxMatrix;                    // +0x1020 (LP64: 4552)
};
static_assert(offsetof(AiTeamReleaseView, gridRows) == 208, "gridRows offset");
static_assert(offsetof(AiTeamReleaseView, auxMatrix) == AITEAM_LP64_SQUAD_GRID, "auxMatrix offset");

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern const char data_1e86b4[], data_1e86d8[], data_1e86f0[], data_1e86fc[];
extern const char data_1e8720[], data_1e8744[], data_1e876c[], data_1e8790[];
extern const char data_1e87d0[], data_1e87f4[], data_1e8830[], data_1e8854[];
extern const char data_1e8878[], data_1e889c[], data_1e88cc[], data_1e88f0[];
extern const char data_1e8910[], data_1e8934[], data_1e8968[], data_1e898c[];

void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall provisional_sub_4f460(void *);
void __fastcall provisional_src_ai_match_cpp_routine_at_0x5baf0(void *);
void __fastcall provisional_Aibuild_c_routine_at_0x4f6f0(void *);
void __fastcall Squad_Delete(void *);
void *__fastcall List_At(LinkList *, int);
void __fastcall List_Clear(LinkList *);
void __fastcall Game_FreeSlot(void *);
void __fastcall AiSquadPlan_Cleanup(void *);
void __fastcall NR_FreeMatrix(void *, int, int, int, int);
void __cdecl Game_Report(int, const char *, ...);
}

static inline void trace(const char *file, int line, const char *msg) {
    g_reportFile = file;
    g_reportLine = line;
    Game_Report(4, msg);
}

static inline void release_auxiliary(AiTeamReleaseView *team) {
    for (int i = 0; i < team->gridRows; ++i) {
        for (int j = 0; j < team->gridCols; ++j) {
            void *entry = team->grid[i][j];
            Game_FreeSlot(&entry);
        }
    }
    NR_FreeMatrix(team->grid, 0, team->gridRows - 1, 0, team->gridCols - 1);
}

extern "C" void __fastcall provisional_Ai_team_c_routine_at_0x77960(AiTeamReleaseView *team) {
    trace(data_1e86b4, 435, data_1e86d8);
    NR_FreeMatrix(team->auxMatrix, 0, team->gridRows - 1, 0, team->gridCols - 1);
    if (!team) Game_Assert(442, data_1e86fc, data_1e86f0);
    provisional_sub_4f460(team);
    provisional_src_ai_match_cpp_routine_at_0x5baf0(team);
    AiSquadPlan_Cleanup(team);
    provisional_Aibuild_c_routine_at_0x4f6f0(team);
    if (team->field48) team->field48 = 0;
    trace(data_1e8720, 466, data_1e8744);
    // GroupUnassignedUnitsIntoSquads indexes a subset of the squads created
    // by Squad_Create. Plan cleanup can already have deleted those entries.
    trace(data_1e876c, 476, data_1e8790);
    List_Clear(&team->unassignedSquads);
    trace(data_1e87d0, 478, data_1e87f4);
    List_Clear(&team->list08);
    trace(data_1e8830, 483, data_1e8854);
    trace(data_1e8878, 487, data_1e889c);
    // Squad_Delete removes itself from activeSquads and detaches its grid
    // partner. Keep the grid alive until the owning list has drained.
    while (team->activeSquads.count) {
        Squad_Delete(List_At(&team->activeSquads, 0));
        g_reportFile = data_1e88cc;
        g_reportLine = 491;
        Game_Report(4, data_1e88f0, team->teamNumber);
    }
    release_auxiliary(team);
    trace(data_1e8910, 496, data_1e8934);
    void *teamPtr = team;
    Game_FreeSlot(&teamPtr);
    trace(data_1e8968, 499, data_1e898c);
}
