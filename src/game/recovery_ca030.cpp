// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xca030, 0xca079) (73 bytes).
// Queue symbol: provisional_sub_ca030.
// Source evidence: D:\Dev\Projects\DarkReign\Build.c line 4277 (Game_Assert "bhold").

#include "retail_strings.h"

struct BuildHoldQueue {
    unsigned char reserved[0x118];
    unsigned char unitList[4];
};

extern "C" {
extern char g_buildDestroyAllAssertCond[]; // RVA 0x1fb534 ("bhold")
extern char g_buildDestroyAllAssertFile[]; // RVA 0x1fb53c ("D:\\Dev\\Projects\\DarkReign\\Build.c")

void __fastcall Game_Assert(int line, const char *file, const char *cond); // RVA 0x28740
void __fastcall provisional_sub_6b7d0(void *iter, void *list);             // RVA 0x6b7d0
void *__fastcall provisional_Iterate_06b7e0(void *iter);                   // RVA 0x6b7e0
void __fastcall Unit_Destroy(void *unit);                                  // RVA 0x735e0

void __fastcall Build_DestroyAllQueuedUnits(BuildHoldQueue *bhold)
{
    unsigned char iter[0x40];
    void *unit;

    if (!bhold) {
        DR_ASSERT_FILE_AT(4277, g_buildDestroyAllAssertFile, "D:\\Dev\\Projects\\DarkReign\\Build.c", g_buildDestroyAllAssertCond, "bhold");
    }

    provisional_sub_6b7d0(iter, bhold->unitList);
    while ((unit = provisional_Iterate_06b7e0(iter)) != 0) {
        Unit_Destroy(unit);
    }
}
}
