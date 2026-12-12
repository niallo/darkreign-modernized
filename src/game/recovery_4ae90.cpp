/*
 * Retail RVA: 0x4ae90, size 29 bytes (queue symbol: provisional_sub_4ae90).
 * Initializes the two build lists embedded at offset 0x2c4 in the AI build
 * team state structure.
 */
struct AiBuildList {
    unsigned char data[0x14];
};

struct AiBuildTeamState {
    unsigned char pad000[0x2c4];
    AiBuildList buildLists[2];
};

extern "C" {

void __fastcall List_Init(void *list); /* 0x15980 */

void __fastcall Aibuild_InitBuildLists(AiBuildTeamState *teamState)
{
    int index;

    for (index = 0; index < 2; index++) {
        List_Init(&teamState->buildLists[index]);
    }
}

}
