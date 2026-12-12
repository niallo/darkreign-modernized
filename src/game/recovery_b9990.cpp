#include "retail_strings.h"

extern "C" {

void __fastcall IgiZone_Invalidate(int zone);
int __fastcall IgiEvnt_HandleButtonEvent(int zone, void *event, int flag);
void __fastcall UnitList_Reset(void *list);
void *__fastcall UnitList_GetFirst(void *list);
void __fastcall provisional_Buildid_064040(void *buildingId);
void __cdecl GameMsg_PostFormatted(void *msgDef, ...);
void __fastcall IgiDisp_UpdateDisplay(void);
void __fastcall Path_JoinParts(char *output, const char *root, const char *subdir1,
                               const char *subdir2, const char *filename, const char *ext);
int __fastcall Save_HasHeaderArgument(const char *path);
int __fastcall Save_LoadGame(const char *path, int flag);
void __fastcall Save_SetLastPath(const char *path);
void __fastcall Gamemsg_Play(void *msgDef);

extern char g_igiSelectedUnits[];
extern void *g_igiSelectedUnit;
extern void *g_igiSelectedBuilding;
extern char g_igiSelectedBuildingId[];
extern char g_igiSaveFilenameBuf[];
extern char g_saveDirectory[];
extern int g_runMode;
extern void *g_msgIgiLoadingGame;
extern void *g_igiQuickLoadErr1Effect;
extern void *g_igiQuickLoadErr3Effect;

extern const char g_igiLoadSaveExt[];
extern const char g_igiLoadSaveEmptySub1[];
extern const char g_igiLoadSaveEmptySub2[];

void __fastcall IgiEvnt_OnLoadButton(void *event) {
    char path[260];
    int done = 0;

    IgiZone_Invalidate(5);
    if (IgiEvnt_HandleButtonEvent(5, event, 0) == 1) {
        UnitList_Reset(g_igiSelectedUnits);
        g_igiSelectedUnit = UnitList_GetFirst(g_igiSelectedUnits);
        provisional_Buildid_064040(g_igiSelectedBuildingId);
        g_igiSelectedBuilding = 0;
        GameMsg_PostFormatted(g_msgIgiLoadingGame, g_igiSaveFilenameBuf);
        IgiDisp_UpdateDisplay();

        char *cursor = g_igiSaveFilenameBuf;
        do {
            if (*cursor == '.') {
                done = 1;
                *cursor = '\0';
            } else if (*cursor == '\0') {
                done = 1;
            } else {
                cursor++;
            }
        } while (!done);

        Path_JoinParts(path, g_saveDirectory,
                       DR_STR(g_igiLoadSaveEmptySub2, ""),
                       DR_STR(g_igiLoadSaveEmptySub1, ""),
                       g_igiSaveFilenameBuf,
                       DR_STR(g_igiLoadSaveExt, ".sav"));

        int result;
        if (Save_HasHeaderArgument(path)) {
            result = 1;
        } else {
            result = Save_LoadGame(path, 0);
        }

        if (result == 2) {
            g_runMode = 7;
            Save_SetLastPath(path);
        } else if (result == 1) {
            Gamemsg_Play(g_igiQuickLoadErr1Effect);
        } else if (result == 3) {
            Gamemsg_Play(g_igiQuickLoadErr3Effect);
        }
    }
}

}
