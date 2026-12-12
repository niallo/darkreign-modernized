// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xba680, 0xba6d6).
// Callback registered for zone 0x54 (IGI_MEOBJE).
#include "igievnt_orders.h"
#include "retail_strings.h"

extern "C" {
extern char g_scenarioBaseName[];
extern char g_scenarioTypeDirectory[];
extern const char g_igiObjectivesBriefingPathFormat[];
__declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);
void __fastcall IgiDisp_OpenBriefingFile(const char *path, int mode);

void __fastcall IgiEvnt_OnObjectivesButton(int event)
{
    char briefingPath[256];
    if (IgiEvnt_HandleButtonEvent(0x54, event, 0) == 1) {
        sprintf(briefingPath,
                DR_STR(g_igiObjectivesBriefingPathFormat, "%s\\%s\\%s.brf"),
                g_scenarioTypeDirectory, g_scenarioBaseName, g_scenarioBaseName);
        IgiDisp_OpenBriefingFile(briefingPath, 1);
    }
}
}
