#include "state_views.h"
// GOG 2.1.0.46 DKREIGN.EXE recovery. Layout gaps preserve unobserved fields;
// semantic names describe observed operations, not recovered original names.
#include "retail_strings.h"
struct MeTool {
    virtual void Activate(int);
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void ResetDisplay();
    virtual void Slot16(); virtual void Invalidate();
};
class MeRectTool : public MeTool { public: void Reset(MeTool *); };
struct MeEditorToolState {
    unsigned char unknownHeader[0x6c];
    MeTool *activeTool;
    unsigned char unknownBeforeTemporary[0x148-0x70];
    MeTool temporaryTool;
    unsigned char unknownTemporaryBody[0x188-0x14c];
    MeTool *savedTool;
    MeRectTool rectangleTool;
    unsigned char unknownBeforeMode[0x29c-0x190];
    int mode;
    int OnTemporaryTool(int sender, int eventCode, int argument);
    int OnRectangleTool(int sender, int eventCode, int argument);
};
// RVA 0xfa6d0, queue provenance provisional_sub_fa6d0. ECX receiver, ret 12.
int MeEditorToolState::OnTemporaryTool(int, int eventCode, int) {
    if (eventCode == 0x12 && (char*)activeTool-(char*)this != 0x148 && mode == 1) {
        savedTool=activeTool; activeTool=&temporaryTool;
        activeTool->Activate(1); activeTool->Invalidate();
    }
    return 0;
}
// RVA 0xfead0, queue provenance provisional_sub_fead0. ECX receiver, ret 12.
int MeEditorToolState::OnRectangleTool(int, int eventCode, int) {
    if (eventCode == 0x12 && (char*)activeTool-(char*)this != 0x18c && mode == 1) {
        rectangleTool.Reset(activeTool); activeTool=&rectangleTool;
        activeTool->Activate(1); activeTool->Invalidate();
    }
    return 0;
}
struct MeDragEvent { int type,x,y; unsigned char unknown[0x14]; int previousX,previousY; };
struct MeMinimap {
    unsigned char unknownHeader[0xb8]; int viewWidth,viewHeight;
    int scrollDispatch,scrollX,scrollY;
    unsigned char unknownCursor[0x10]; unsigned flags;
    void Draw(); void DragViewport(MeDragEvent *);
};
extern "C" int g_mapWidth,g_mapHeight;
// RVA 0x1022e0, queue provenance provisional_sub_1022e0. ECX receiver, ret 4.
void MeMinimap::DragViewport(MeDragEvent *event) {
    if (flags & 1) {
        int x=event->x-event->previousX+scrollX;
        if (x<0) x=0; else { int limit=g_mapWidth-viewWidth; if(limit<x) x=limit; }
        scrollX=x;
        int y=event->y-event->previousY+scrollY;
        if (y<0) y=0; else { int limit=g_mapHeight-viewHeight; if(y>limit) y=limit; }
        scrollY=y; Draw();
    }
}
struct MePoint { const void *dispatch; int x,y; };
extern "C" { extern int g_meMapZoom,g_mapViewX,g_mapViewY,g_mapViewTileX,g_mapViewTileY; extern char pointDispatch[]; }
// RVA 0x102a00, queue provenance provisional_sub_102a00. ECX output, EDX input.
extern "C" MePoint *__fastcall MePoint_FromScreen(MePoint *output, const MePoint *screen) {
    int x,y;
    if(g_meMapZoom>1) { x=screen->x*g_meMapZoom+g_mapViewTileX*24; y=(screen->y-32)*g_meMapZoom+g_mapViewTileY*24; }
    else { x=screen->x+g_mapViewX; y=screen->y+g_mapViewY-32; }
    x=(x+12)/24; output->dispatch=pointDispatch; output->x=x;
    output->y=(y+12)/24; return output;
}
struct MeDisplayGroup {
    unsigned char unknownHeader[0x10]; MeTool *first,*second,*third,*fourth;
    int firstIndex,secondIndex,thirdIndex,fourthIndex;
    unsigned char unknownMiddle[0xc]; int firstCount,secondCount,thirdCount;
    void Reset();
};
// RVA 0x10d1f0, queue provenance provisional_sub_10d1f0. ECX receiver.
void MeDisplayGroup::Reset() {
    firstIndex=-1; secondIndex=-1; thirdIndex=-1; fourthIndex=-1;
    firstCount=0; secondCount=0; thirdCount=0;
    first->ResetDisplay(); second->ResetDisplay(); third->ResetDisplay(); fourth->ResetDisplay();
}
extern "C" {
extern char g_saveDirectory[],g_scenarioBaseName[];
extern int data_20bfd4;
extern const char g_saveEmptyName[],g_shellSaveExtension[],g_saveFirstPart[],g_saveSecondPart[];
void __fastcall Path_JoinParts(char*,const char*,const char*,const char*,const char*,const char*);
// Existing claim identity retained verbatim, despite legacy provisional spelling.
int __fastcall provisional_Save_c_routine_at_0x8f6b0(char*,int);
extern char *g_shellCreditsPrimary,*g_shellCreditsSecondary,*g_shellCreditsExpansion,*g_shellCreditsAlternate;
extern const char data_20e638[],data_20e644[],data_20e654[],data_20e664[];
int __fastcall Shell_ReadCredits(const char*,char**);
}
// RVA 0x17cb30, queue provenance provisional_sub_17cb30. ECX state, EDX name.
extern "C" int __fastcall Shell_SaveNamedGame(int *state,const char *name) {
    char path[260];
    if (*name==*DR_STR(g_saveEmptyName,"")) { *state=0; return 0; }
    Path_JoinParts(path,g_saveDirectory,DR_STR(g_saveSecondPart,""),DR_STR(g_saveFirstPart,""),name,DR_STR(g_shellSaveExtension,".sav"));
    g_scenarioBaseName[0]=0; g_shellPendingTransition=1;
    int result=provisional_Save_c_routine_at_0x8f6b0(path,1);
    g_shellPendingTransition=0; *state=0; data_20bfd4=0; return result;
}
// RVA 0x183ac0, queue provenance provisional_sub_183ac0. Final call is a tail jump.
extern "C" int __fastcall Shell_LoadCreditsFiles() {
    g_shellCreditsPrimary=g_shellCreditsSecondary=g_shellCreditsExpansion=g_shellCreditsAlternate=0;
    Shell_ReadCredits(DR_STR(data_20e638,"credits.txt"),&g_shellCreditsPrimary);
    Shell_ReadCredits(DR_STR(data_20e644,"USAcredt.txt"),&g_shellCreditsSecondary);
    Shell_ReadCredits(DR_STR(data_20e654,"AUScredt.txt"),&g_shellCreditsExpansion);
    return Shell_ReadCredits(DR_STR(data_20e664,"AddCredt.txt"),&g_shellCreditsAlternate);
}
