// GOG 2.1.0.46 DKREIGN.EXE RVA 0x10000; search-path callback routine, original name unknown.
#include "game_error.h"
#include "game_report.h"

extern "C" {
extern const char scenarioExt[];
extern const char scenarioSecond[];
extern const char scenarioFirst[];
extern const char alternateExt[];
extern const char scenarioSearchAlternateSecond[];
extern const char scenarioSearchAlternateFirst[];
extern const char defaultExt[];
extern const char defaultSecond[];
extern const char defaultFirst[];
extern const char failureFile[];
extern const char failureMessage[];
extern const char defaultFile[];
extern const char defaultMessage[];
extern const char packedFile[];
extern const char packedMessage[];
extern const char scenarioFile[];
extern const char scenarioMessage[];
extern const char addExtension[];
extern const char addAlternateExt[];
extern const char addAlternateSecond[];
extern const char addAlternateFirst[];
extern const char addAlternateFile[];
extern const char addAlternateMessage[];
extern const char addPackedFile[];
extern const char addPackedMessage[];
extern const char addScenarioExt[];
extern const char addScenarioSecond[];
extern const char addScenarioFirst[];
extern const char addScenarioFile[];
extern const char addScenarioMessage[];
extern const char pluralSuffix[];
extern const char summaryFile[];
extern const char singularSuffix[];
extern const char summaryMessage[];
extern char g_scenarioDirectory[];
extern char alternateRoot[];
extern const char *g_defaultTextDirectory;
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
void __fastcall Path_ReplaceExtension(char *, const char *);

typedef int (__fastcall *ReadFile)(const char *, int);

inline void reportRead(const char *file, int line, const char *format, const char *path)
{
    g_reportFile = file;
    g_reportLine = line;
    Game_Report(4, format, path);
}

void __fastcall provisional_sub_10000(const char *name, int extensions, ReadFile read)
{
    char path[260];
    char extensionName[260];
    int found = 0;
    Path_JoinParts(path, g_scenarioDirectory, scenarioFirst, scenarioSecond, name, scenarioExt);
    if (!read(path, 0)) {
        if (!read(name, 1)) {
            Path_JoinParts(path, alternateRoot, scenarioSearchAlternateFirst, scenarioSearchAlternateSecond, name, alternateExt);
            if (!read(path, 0)) {
                Path_JoinParts(path, g_defaultTextDirectory, defaultFirst, defaultSecond, name, defaultExt);
                if (!read(path, 0)) {
                    g_errorFile = failureFile;
                    g_errorLine = 2230;
                    Game_Error(4, failureMessage, name);
                } else {
                    reportRead(defaultFile, 2233, defaultMessage, path);
                }
            }
        } else {
            reportRead(packedFile, 2238, packedMessage, name);
        }
    } else {
        reportRead(scenarioFile, 2242, scenarioMessage, path);
    }

    if (extensions) {
        String_CopyBounded(extensionName, name, sizeof(extensionName));
        Path_ReplaceExtension(extensionName, addExtension);
        Path_JoinParts(path, alternateRoot, addAlternateFirst, addAlternateSecond, extensionName, addAlternateExt);
        if (read(path, 0)) {
            reportRead(addAlternateFile, 2256, addAlternateMessage, path);
            ++found;
        }
        if (read(extensionName, 1)) {
            reportRead(addPackedFile, 2263, addPackedMessage, path);
            ++found;
        }
        Path_JoinParts(path, g_scenarioDirectory, addScenarioFirst, addScenarioSecond, extensionName, addScenarioExt);
        if (read(path, 0)) {
            reportRead(addScenarioFile, 2271, addScenarioMessage, path);
            ++found;
        }
        if (found) {
            g_reportFile = summaryFile;
            g_reportLine = 2277;
            Game_Report(8, summaryMessage, found, found > 1 ? pluralSuffix : singularSuffix, name);
        }
    }
}
}
