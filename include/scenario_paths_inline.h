#pragma once

extern "C" {
extern char g_scenarioBaseName[260];
extern char g_scenarioDirectory[260];
extern char g_scenarioDescriptorPath[260];
extern char g_scenarioMapPath[260];
extern char g_scenarioMinimapPath[260];
extern char g_scenarioNoDirectorySecond[];
extern char g_scenarioNoDirectoryName[];
extern char g_scenarioNoDirectoryExtension[];
extern char g_scenarioNoDescriptorFirst[];
extern char g_scenarioNoDescriptorSecond[];
extern char g_scenarioDescriptorExtension[];
extern char g_scenarioNoMapFirst[];
extern char g_scenarioNoMapSecond[];
extern char g_scenarioMapExtension[];
extern char g_scenarioNoMinimapFirst[];
extern char g_scenarioNoMinimapSecond[];
extern char g_scenarioMinimapExtension[];
extern char g_scenarioMinimapName[];
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);

static inline void buildScenarioPaths(const char *typeDirectory)
{
    Path_JoinParts(g_scenarioDirectory, typeDirectory, g_scenarioBaseName,
                   g_scenarioNoDirectorySecond, g_scenarioNoDirectoryName, g_scenarioNoDirectoryExtension);
    Path_JoinParts(g_scenarioDescriptorPath, g_scenarioDirectory, g_scenarioNoDescriptorFirst,
                   g_scenarioNoDescriptorSecond, g_scenarioBaseName, g_scenarioDescriptorExtension);
    Path_JoinParts(g_scenarioMapPath, g_scenarioDirectory, g_scenarioNoMapFirst,
                   g_scenarioNoMapSecond, g_scenarioBaseName, g_scenarioMapExtension);
    Path_JoinParts(g_scenarioMinimapPath, g_scenarioDirectory, g_scenarioNoMinimapFirst,
                   g_scenarioNoMinimapSecond, g_scenarioMinimapName, g_scenarioMinimapExtension);
}
}
