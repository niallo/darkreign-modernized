// Provisional reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x4f8a0.
// The 128-byte allocation is observed; its original type and name are unknown.
#include <string.h>
struct AibuildProgram {
    void *accounts[32];
};
extern "C" void *__fastcall Game_Allocate(unsigned size);
extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" const char provisional_condition_1d8e68[];
extern "C" const char provisional_path_1d8e80[];
extern "C" void *provisional_Aibuild_04f8a0()
{
    void *construction_program = Game_Allocate(sizeof(AibuildProgram));
    if (!construction_program)
        Game_Assert(5210, provisional_path_1d8e80, provisional_condition_1d8e68);
    memset(construction_program, 0, sizeof(AibuildProgram));
    return construction_program;
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x4fb30. Names/layout provisional.
extern "C" void * __fastcall Game_Allocate(unsigned int);
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
extern "C" {
extern char condition_1d904c[], file_1d9060[], condition_1d9084[];
extern char file_1d908c[], condition_1d90b0[], file_1d90c8[];
}
struct AllocatedAccountLevelView { int field_0, field_4, field_8; void *field_c; };
struct AllocatedAccountView { int priority_levels; AllocatedAccountLevelView *priority_level; };
extern "C" AllocatedAccountView * __fastcall provisional_sub_4fb30(int priority_levels)
{
    if (priority_levels <= 0) Game_Assert(5335, file_1d9060, condition_1d904c);
    AllocatedAccountView *account = (AllocatedAccountView *)Game_Allocate(sizeof(AllocatedAccountView));
    if (!account) Game_Assert(5339, file_1d908c, condition_1d9084);
    account->priority_levels = priority_levels;
    account->priority_level = (AllocatedAccountLevelView *)Game_Allocate(priority_levels * sizeof(AllocatedAccountLevelView));
    if (!account->priority_level) Game_Assert(5346, file_1d90c8, condition_1d90b0);
    for (int i=0; i<priority_levels; ++i) {
        account->priority_level[i].field_8 = 0;
        account->priority_level[i].field_c = 0;
        account->priority_level[i].field_0 = 0;
        account->priority_level[i].field_4 = 0;
    }
    return account;
}
