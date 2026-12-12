#include <stdio.h>
#include "game_report.h"

extern "C" {
extern char g_scenarioDirectory[];
extern char g_briefingText[];
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);

extern const char brfExtension[] = ".brf";
extern const char brfSecond[] = "";
extern const char brfFirst[] = "";
extern const char brfMode[] = "rb";
extern const char brfSource[] = "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c";
extern const char brfMissing[] = "Briefing file [%s] not found";
extern const char txtExtension[] = ".txt";
extern const char txtSecond[] = "";
extern const char txtFirst[] = "";
extern const char txtMode[] = "rb";
extern const char txtSource[] = "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c";
extern const char txtMissing[] = "Briefing file [%s] not found";

void __fastcall Shell_ReadBriefing(const char *name) {
    char path[256];
    unsigned count = 0;
    Path_JoinParts(path, g_scenarioDirectory, brfFirst, brfSecond, name, brfExtension);
    FILE *file = fopen(path, brfMode);
    if (!file) {
        g_reportFile = brfSource;
        g_reportLine = 693;
        Game_Report(2, brfMissing, path);
        Path_JoinParts(path, g_scenarioDirectory, txtFirst, txtSecond, name, txtExtension);
        file = fopen(path, txtMode);
        if (!file) {
            g_reportFile = txtSource;
            g_reportLine = 697;
            Game_Report(2, txtMissing, path);
        }
    }
    if (file) {
        count = fread(g_briefingText, 1, 4996, file);
        fclose(file);
    }
    g_briefingText[count++] = 0;
    g_briefingText[count++] = 0;
    g_briefingText[count++] = 0;
    g_briefingText[count++] = 0;
}
}
