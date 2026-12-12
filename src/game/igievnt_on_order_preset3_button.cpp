#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xb7040,0xb7152).
// Existing descriptive alias IgiEvnt_OnOrderPreset3Button; original spelling unknown.
#include "team_data_full.h"
#include "unitlist_layout.h"
#include <stddef.h>
DR_I386_SIZE_CHECK(TeamSizeControl, sizeof(TeamData) == 628);
DR_I386_SIZE_CHECK(TeamDefaultControl, offsetof(TeamData, defaultTenacity) == 0x258);
struct SquadMember;
struct GameMessage;
extern "C" {
int __fastcall IgiEvnt_HandleButtonEvent(int zone, int event, int action);
void __fastcall provisional_Orders_c_routine_at_0xd3590(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd33d0(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd3210(int owner, UnitList *selection, int value);
void __fastcall Gamemsg_Play(GameMessage *message);
extern SquadMember *g_igiSelectedUnit;
extern int g_viewTeam;
extern UnitList g_igiSelectedUnits;
extern GameMessage *g_igiTrailErrorEffect;
}
static inline int IgiEvnt_ClampBehavior(int value) {
    if (value >= 2) value = 2;
    if (value <= 0) value = 0;
    return value;
}
extern "C" void __fastcall IgiEvnt_OnOrderPreset3Button(int event) {
    if (IgiEvnt_HandleButtonEvent(0x34, event, 0) != 1) return;
    if (!g_igiSelectedUnit) {
        Gamemsg_Play(g_igiTrailErrorEffect);
        return;
    }
    int value = g_teamData[g_viewTeam].defaultTenacity;
    if (g_igiSelectedUnit)
        provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, IgiEvnt_ClampBehavior(value));
    else Gamemsg_Play(g_igiTrailErrorEffect);
    value = g_teamData[g_viewTeam].defaultSelfPreservation;
    if (g_igiSelectedUnit)
        provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, IgiEvnt_ClampBehavior(value));
    else Gamemsg_Play(g_igiTrailErrorEffect);
    value = g_teamData[g_viewTeam].defaultAutonomy;
    if (g_igiSelectedUnit)
        provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, IgiEvnt_ClampBehavior(value));
    else Gamemsg_Play(g_igiTrailErrorEffect);
}
