// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x948d0, 0x9491a) (74 bytes), queue symbol provisional_sub_948d0.
// Source clue: D:\Dev\Projects\DarkReign\Nrutil.c ("allocation failure in NR_Dvector()").
// Profile: vc42-squad.

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
extern char g_nrDvectorAllocFailMsg[]; // RVA 0x1f20ec ("allocation failure in NR_Dvector()")
void *__fastcall Game_Allocate(unsigned size); // RVA 0x26220 (@Game_Allocate@4)
}

static inline void reportRuntimeError(const char *message)
{
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" double *__fastcall NR_Dvector(int first, int last)
{
    double *vector = static_cast<double *>(
        Game_Allocate((last - first + 1) * sizeof(double)));
    if (!vector)
        reportRuntimeError(DR_STR(g_nrDvectorAllocFailMsg, "allocation failure in NR_Dvector()"));
    return vector - first;
}
