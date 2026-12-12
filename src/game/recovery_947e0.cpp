// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x947e0, 0x94823) (67 bytes), queue symbol provisional_sub_947e0.
// Source clue: D:\Dev\Projects\DarkReign\Nrutil.c ("allocation failure in NR_Cvector()").
// Profile: vc42-squad.

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
extern char g_nrCvectorAllocFailMsg[]; // RVA 0x1f2080 ("allocation failure in NR_Cvector()")
void *__fastcall Game_Allocate(unsigned size); // RVA 0x26220 (@Game_Allocate@4)
}

static inline void reportRuntimeError(const char *message)
{
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" unsigned char *__fastcall NR_Cvector(int first, int last)
{
    unsigned char *vector = static_cast<unsigned char *>(
        Game_Allocate((last - first + 1) * sizeof(unsigned char)));
    if (!vector)
        reportRuntimeError(DR_STR(g_nrCvectorAllocFailMsg, "allocation failure in NR_Cvector()"));
    return vector - first;
}
