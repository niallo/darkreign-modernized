// GOG 2.1.0.46 decoded RVA [0x4a4f0, 0x4a556).
// Provisional free-function identity; original name and array extents unknown.
extern "C" {
extern int *g_aibuildConstructionCounts[];
extern int proposed_counts[];
extern const char pendingCondition[], pendingFile[];
extern const char buildingCondition[], buildingFile[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Prereq_IsBuilding(unsigned short id);

void __fastcall Aibuild_CompletePendingUnit(int team, int prereq_type)
{
    if (g_aibuildConstructionCounts[team][prereq_type] <= 0)
        Game_Assert(575, pendingFile, pendingCondition);
    --g_aibuildConstructionCounts[team][prereq_type];
    if (Prereq_IsBuilding((unsigned short)prereq_type)) {
        if (proposed_counts[team] <= 0)
            Game_Assert(579, buildingFile, buildingCondition);
        --proposed_counts[team];
    }
}
}

// Independent reconstruction: GOG 2.1.0.46 decoded [0x4a560,0x4a5cb).
// No original identifier or return contract is established. EAX is incidental
// (report result or allocated pointer); this source makes no semantic return claim.
extern "C" {
extern int ownerClearStates[];
extern int g_gridBuildingTypeCount;
extern const char text_1d74e0[], text_1d7504[];
extern const char *g_reportFile;
extern int g_reportLine;
unsigned char __cdecl Game_Report(int category, const char *format, ...);
int __fastcall Units_UnitTypeCount();
void *__fastcall Game_AllocateZeroed(int count, int width);
void __fastcall provisional_Aibuild_c_routine_at_0x4a560(int team)
{
    if (ownerClearStates[team]) {
        g_reportFile = text_1d74e0;
        g_reportLine = 609;
        Game_Report(1, text_1d7504);
    } else {
        int *counts = (int *)Game_AllocateZeroed(
            g_gridBuildingTypeCount + Units_UnitTypeCount() + 1, 4);
        proposed_counts[team] = 0;
        ownerClearStates[team] = 1;
        g_aibuildConstructionCounts[team] = counts;
    }
}
}
