#include "game_report.h"
#include "retail_strings.h"

extern "C" {

__declspec(dllimport) unsigned long __stdcall timeGetTime(void); // RVA 0x368830 (__imp__timeGetTime@0)

int __fastcall NetSession_IsActive(void); // RVA 0x18d400
void __fastcall Orders_QueueQuit(int team, int targetMode, int reason); // RVA 0xd68b0

extern unsigned char igi_3475ff;          // RVA 0x3475ff (quit timer initialized flag)
extern unsigned long g_igiQuitStartTime;  // RVA 0x30e1d8
extern int g_igiQuitTargetMode;           // RVA 0x347600
extern int g_igiQuitReason;               // RVA 0x347604
extern int g_viewTeam;                    // RVA 0x34d664
extern int g_runMode;                     // RVA 0x34e60c

extern const char g_igiEvntReportFileLine1164[]; // RVA 0x1f8b68
extern const char g_igiReportSendingMpQuit[];    // RVA 0x1f8b8c
extern const char g_igiEvntReportFileLine1178[]; // RVA 0x1f8bac
extern const char g_igiReportQuitting[];         // RVA 0x1f8bd0

// Retail RVA 0xad410..0xad4dd (205 bytes), Igievnt.c lines 1164-1178.
void __fastcall IgiEvnt_ConfirmQuitCallback(int confirmed) {
    if (!confirmed) {
        return;
    }

    if (!igi_3475ff) {
        g_igiQuitStartTime = timeGetTime();
        igi_3475ff = 1;
    }

    if (NetSession_IsActive() && (timeGetTime() - g_igiQuitStartTime) < 1000) {
        g_reportFile = DR_STR(g_igiEvntReportFileLine1164, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 1164;
        Game_Report(4, DR_STR(g_igiReportSendingMpQuit, "Sending MP Quit Order [%d, %d]"),
                    g_igiQuitTargetMode, g_igiQuitReason);
        g_igiQuitStartTime = timeGetTime();
        Orders_QueueQuit(g_viewTeam, g_igiQuitTargetMode, g_igiQuitReason);
        return;
    }

    g_reportFile = DR_STR(g_igiEvntReportFileLine1178, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
    g_reportLine = 1178;
    Game_Report(4, DR_STR(g_igiReportQuitting, "Quiting [%d, %d]"),
                g_igiQuitTargetMode, g_igiQuitReason);
    g_runMode = g_igiQuitTargetMode;
}

} // extern "C"
