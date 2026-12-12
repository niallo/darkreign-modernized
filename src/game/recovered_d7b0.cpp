// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA 0xd7b0.
// Original name and TU identity are unproven. Data declarations below propose
// addresses only; storage ownership, capacities and original names remain open.
#include "packman.h"

extern "C" {
unsigned __fastcall Packman_DetachClassArchives(const PackClass *);
unsigned __fastcall Packman_LoadConfig(const char *, const char *);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
void __fastcall sub_40610(const char *, int, int);
extern PackClass sounds, soundsEx, sprites, spritesEx, textfiles;
extern char g_gameDirectory[];
extern char alternateRoot[];
extern char g_scenarioDirectory[];
extern char g_stringFile[];
extern char data_1c58f4[];
extern char data_1c58f8[];
extern char data_1c58fc[];
extern char data_1c5900[];
extern char data_1c5904[];
extern char data_1c5908[];
extern char data_1c590c[];
extern char data_1c5918[];
extern char data_1c5924[];
extern char data_1c5930[];
extern char data_1c5940[];
extern char data_1c5950[];
}

extern "C" void __fastcall provisional_Tactics_c_routine_at_0xd7b0()
{
    char path[260];
    Packman_DetachClassArchives(&sounds);
    Packman_DetachClassArchives(&soundsEx);
    Packman_DetachClassArchives(&sprites);
    Packman_DetachClassArchives(&spritesEx);
    Packman_DetachClassArchives(&textfiles);
    Packman_LoadConfig(g_gameDirectory, data_1c590c);
    Packman_LoadConfig(alternateRoot, data_1c5918);
    Packman_LoadConfig(g_scenarioDirectory, data_1c5924);
    Packman_LoadConfig(g_gameDirectory, data_1c5930);
    Packman_LoadConfig(alternateRoot, data_1c5940);
    Packman_LoadConfig(g_scenarioDirectory, data_1c5950);
    Path_JoinParts(path, alternateRoot, data_1c58fc, data_1c58f8, g_stringFile, data_1c58f4);
    sub_40610(path, 0, 0);
    sub_40610(path, 1, 0);
    Path_JoinParts(path, g_scenarioDirectory, data_1c5908, data_1c5904, g_stringFile, data_1c5900);
    sub_40610(path, 0, 0);
}
