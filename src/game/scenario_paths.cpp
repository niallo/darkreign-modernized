#include "scenario_paths_inline.h"
#include <string.h>

extern "C" {
int g_scenarioDirectoryKind;
char g_scenarioBaseName[260];
char g_scenarioRoot[260];
char g_scenarioTypeDirectory[260];
char g_scenarioDirectory[260];
char g_scenarioDescriptorPath[260];
char g_scenarioMapPath[260];
char g_scenarioMinimapPath[260];
extern const char g_scenarioKindNames[4][13] = { "FIXED", "SINGLE", "MULTI", "MISSION" };
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                              const char *second, const char *name, const char *extension);

char g_scenarioNoKindSecond[] = "";
char g_scenarioNoKindName[] = "";
char g_scenarioNoKindExtension[] = "";
char g_scenarioNoDirectorySecond[] = "";
char g_scenarioNoDirectoryName[] = "";
char g_scenarioNoDirectoryExtension[] = "";
char g_scenarioNoDescriptorFirst[] = "";
char g_scenarioNoDescriptorSecond[] = "";
char g_scenarioDescriptorExtension[] = ".scn";
char g_scenarioNoMapFirst[] = "";
char g_scenarioNoMapSecond[] = "";
char g_scenarioMapExtension[] = ".map";
char g_scenarioNoMinimapFirst[] = "";
char g_scenarioNoMinimapSecond[] = "";
char g_scenarioMinimapExtension[] = ".mm";
char g_scenarioMinimapName[] = "tactics";

void __fastcall Scenario_SetDirectoryKind(int kind)
{
    g_scenarioDirectoryKind = kind;
    char saved[260];

    strcpy(saved, g_scenarioBaseName);
    Path_JoinParts(g_scenarioTypeDirectory, g_scenarioRoot, g_scenarioKindNames[kind],
                   g_scenarioNoKindSecond, g_scenarioNoKindName, g_scenarioNoKindExtension);
    strcpy(g_scenarioBaseName, saved);

    buildScenarioPaths(g_scenarioTypeDirectory);
}

void __fastcall Tactics_SetScenarioPaths(const char *scenarioName)
{
    strcpy(g_scenarioBaseName, scenarioName);
    buildScenarioPaths(g_scenarioTypeDirectory);
}

}
