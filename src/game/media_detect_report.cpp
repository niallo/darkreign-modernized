// Independent complete TU; original routine name and nominal return type unknown.
// No arguments observed at callers; EAX returns integer 0/1.


extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
unsigned char __cdecl Game_Report(int, const char *, ...);
}

extern "C" {
int __fastcall Media_DetectCd();
extern char g_mcDiffFile[];
extern char g_mcDiffMsg[];
extern char g_mcOrigFile[];
extern char g_mcOrigMsg[];
extern char g_mcExpFile[];
extern char g_mcExpMsg[];
extern char g_mcUnkFile[];
extern char g_mcUnkMsg[];

static inline int detectMediaLogged() {
    int media = Media_DetectCd();
    switch (media) {
    case 0:
        g_reportFile = g_mcDiffFile;
        g_reportLine = 350;
        Game_Report(4, g_mcDiffMsg);
        break;
    case 1:
        g_reportFile = g_mcOrigFile;
        g_reportLine = 354;
        Game_Report(4, g_mcOrigMsg);
        break;
    case 2:
        g_reportFile = g_mcExpFile;
        g_reportLine = 358;
        Game_Report(4, g_mcExpMsg);
        break;
    default:
        g_reportFile = g_mcUnkFile;
        g_reportLine = 362;
        Game_Report(4, g_mcUnkMsg);
        break;
    }
    return media;
}
}

extern "C" {
extern int g_hasOriginalCd, g_hasExpansionCd;
int __fastcall provisional_sub_d100() {
 int media = detectMediaLogged();
 if (media == 1 && g_hasOriginalCd) return 1;
 if (media == 2 && g_hasExpansionCd) return 1;
 return 0;
}
}
