// Independent research candidate for decoded GOG 2.1.0.46 DKREIGN.EXE.
// RVA [0xef60, 0xefd7). Original name and source-level return type unknown.
// No receiver or incoming argument is consumed. Fastcall is a provisional ABI
// spelling; with no parameters the entry alone cannot distinguish conventions.
// External scalar slots describe observed access widths, not storage ownership.
extern "C" {
void __fastcall Team_SetDefaults();
void __fastcall Palette_BuildPlayerRemaps();
int __fastcall provisional_sub_67270(int index);
void __fastcall Mouse_SetClipBounds(int minimumX, int minimumY, int maximumX, int maximumY);
void __fastcall Mouse_SetPosition(int x, int y);
void __fastcall Mouse_ShowCursor();
void __fastcall Ai_ResetTeamFsms(); // return value, original name unknown
extern unsigned int g_viewTeam;
extern unsigned char g_mpFogOfWarDisabled;
extern unsigned char g_mpShroudDisabled;
extern unsigned char g_mpCratesDisabled;
extern unsigned char g_mpOptionDisabled;
extern unsigned char g_teamLockRelationships;
extern unsigned char g_mpUseThreeRigs;
extern unsigned char slot_34f178;
extern unsigned char slot_34f179;
extern unsigned char g_suppressDisplayState;
extern unsigned char slot_34f16f;

void __fastcall provisional_Tactics_c_routine_at_0xef60()
{
    Team_SetDefaults();
    Palette_BuildPlayerRemaps();
    provisional_sub_67270(0);
    Mouse_SetClipBounds(0, 0, 639, 479);
    Mouse_SetPosition(320, 240);
    Mouse_ShowCursor();
    Ai_ResetTeamFsms();
    g_viewTeam = 0;
    g_mpFogOfWarDisabled = 0;
    g_mpShroudDisabled = 0;
    g_mpCratesDisabled = 0;
    g_mpOptionDisabled = 0;
    g_teamLockRelationships = 0;
    g_mpUseThreeRigs = 0;
    slot_34f178 = 0;
    slot_34f179 = 0;
    g_suppressDisplayState = 0;
    slot_34f16f = 0;
}
}
