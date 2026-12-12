// Independent provisional reconstruction from decoded GOG 2.1.0.46.
// Private names identify observed storage, not established original names/types.
#include <string.h>
struct TextReader;
extern "C" {
unsigned __fastcall Tfparse_PeekToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadNamedInteger(TextReader *, const char *, int *);
unsigned __fastcall provisional_sub_492e0(TextReader *, const char *, int *, int *);
unsigned __fastcall provisional_sub_49590(TextReader *, const char *, int *, int *, int *);
int __fastcall NetSession_IsActive();
void __fastcall Tactics_SetGameSpeed(int);
void __fastcall provisional_Team_c_routine_at_0x1eb0(int,int);
void __fastcall provisional_Team_c_routine_at_0x1f00(int,int);
void __fastcall provisional_Team_001f50(int,int);
void __cdecl Tfparse_ReportError(TextReader *, const char *, ...);
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char proposed_lit_1db914[] = "SetHealSpeed";
extern const char proposed_lit_1db924[] = "SetHealSpeed";
extern const char proposed_lit_1db934[] = "SetHealCost";
extern const char proposed_lit_1db940[] = "SetHealCost";
extern const char proposed_lit_1db94c[] = "SetRepairSpeed";
extern const char proposed_lit_1db95c[] = "SetRepairSpeed";
extern const char proposed_lit_1db96c[] = "SetRepairCost";
extern const char proposed_lit_1db97c[] = "SetRepairCost";
extern const char proposed_lit_1db98c[] = "SetRearmSpeed";
extern const char proposed_lit_1db99c[] = "SetRearmSpeed";
extern const char proposed_lit_1db9ac[] = "SetHealthLevels";
extern const char proposed_lit_1db9bc[] = "SetHealthLevels";
extern const char proposed_lit_1db9cc[] = "SetInitialGameSpd";
extern const char proposed_lit_1db9e0[] = "SetInitialGameSpd";
extern const char proposed_lit_1db9f4[] = "SetSfxRadius";
extern const char proposed_lit_1dba04[] = "SetSfxRadius";
extern const char proposed_lit_1dba14[] = "SetTactAI";
extern const char proposed_lit_1dba20[] = "SetTactAI";
extern const char proposed_lit_1dba2c[] = "SetUnitResponseRadius";
extern const char proposed_lit_1dba44[] = "SetUnitResponseRadius";
extern const char proposed_lit_1dba5c[] = "SetBuildingResponseRadius";
extern const char proposed_lit_1dba78[] = "SetBuildingResponseRadius";
extern const char proposed_lit_1dba94[] = "D:\\Dev\\Projects\\DarkReign\\Tfgen.c";
extern const char proposed_lit_1dbab8[] = "Unknown string [%s]";
extern int g_healthLevelLow;
extern int g_healthLevelMedium;
extern int g_igiSoundRadius;
extern int g_healSpeed;
extern int g_healCost;
extern int proposed_data_317930;
extern int g_repairCost;
extern int g_rearmSpeed;
extern int g_unitActRetaliateStep;
extern int proposed_data_1d9620;
}

extern "C" int __fastcall provisional_sub_56fc0(TextReader *reader) {
    char token[64];
    int speed, radius, a, b, c;
    g_healthLevelLow = 33;
    g_healthLevelMedium = 66;
    g_igiSoundRadius = 40;
    while (Tfparse_PeekToken(reader, token, 64)) {
        if (!memcmp(token, proposed_lit_1db914, sizeof(proposed_lit_1db914))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1db924, &g_healSpeed);
        }
        else if (!memcmp(token, proposed_lit_1db934, sizeof(proposed_lit_1db934))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1db940, &g_healCost);
        }
        else if (!memcmp(token, proposed_lit_1db94c, sizeof(proposed_lit_1db94c))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1db95c, &proposed_data_317930);
        }
        else if (!memcmp(token, proposed_lit_1db96c, sizeof(proposed_lit_1db96c))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1db97c, &g_repairCost);
        }
        else if (!memcmp(token, proposed_lit_1db98c, sizeof(proposed_lit_1db98c))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1db99c, &g_rearmSpeed);
        }
        else if (!memcmp(token, proposed_lit_1db9ac, sizeof(proposed_lit_1db9ac))) {
            provisional_sub_492e0(reader, proposed_lit_1db9bc, &g_healthLevelLow, &g_healthLevelMedium);
        }
        else if (!memcmp(token, proposed_lit_1db9cc, sizeof(proposed_lit_1db9cc))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1db9e0, &speed);
            if (NetSession_IsActive()) Tactics_SetGameSpeed(speed);
        }
        else if (!memcmp(token, proposed_lit_1db9f4, sizeof(proposed_lit_1db9f4))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1dba04, &radius);
            g_igiSoundRadius = radius > 1 ? radius : 1;
        }
        else if (!memcmp(token, proposed_lit_1dba14, sizeof(proposed_lit_1dba14))) {
            provisional_sub_49590(reader, proposed_lit_1dba20, &a, &b, &c);
            for (int i = 0; i < 9; ++i) {
                provisional_Team_c_routine_at_0x1eb0(i, a);
                provisional_Team_c_routine_at_0x1f00(i, 2-b);
                provisional_Team_001f50(i, c);
            }
        }
        else if (!memcmp(token, proposed_lit_1dba2c, sizeof(proposed_lit_1dba2c))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1dba44, &g_unitActRetaliateStep);
        }
        else if (!memcmp(token, proposed_lit_1dba5c, sizeof(proposed_lit_1dba5c))) {
            Tfparse_ReadNamedInteger(reader, proposed_lit_1dba78, &proposed_data_1d9620);
        }
        else {
            g_tfparseErrorFile = proposed_lit_1dba94;
            g_tfparseErrorLine = 124;
            Tfparse_ReportError(reader, proposed_lit_1dbab8, token);
        }
    }
    return 1;
}
