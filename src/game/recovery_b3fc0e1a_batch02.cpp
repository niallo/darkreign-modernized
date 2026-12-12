#include <stdio.h>
#include <string.h>

#include "retail_strings.h"

extern "C" {

// Shared engine/CRT/middleware externs (reusing existing bindings)
void *__fastcall Game_Allocate(int size);                                        // RVA 0x26220 (@Game_Allocate@4)
void __fastcall Game_FreeSlot(void *slot);                                       // RVA 0x262e0 (@Game_FreeSlot@4)
int __fastcall MapTile_IsVisible(int tileX, int tileY, int teamIndex);           // RVA 0x1d020 (@MapTile_IsVisible@12)

struct MapBuildingType {
    unsigned char pad00[0x27c];
    unsigned int flags;
};

struct MapBuilding {
    MapBuildingType *type;
};

MapBuilding *__fastcall Build_GetAtPixel(int pixelX, int pixelY);                // RVA 0xc58d0 (@Build_GetAtPixel@8)

// Fog shutdown globals (0x1a110)
struct FogTileVariation {
    void *data;
    unsigned char pad04[0x140];
};

extern unsigned char fogReady;                                                   // RVA 0x1c9ea0 (_fogReady)
extern int variationCount;                                                       // RVA 0x1cd90c (_variationCount)
extern unsigned short **g_teamVisibleTiles[9], **g_teamHighVisibilityTiles[9];                                          // RVA 0x3425c0 (_g_teamVisibleTiles)
extern FogTileVariation fogtiles[];                                              // RVA 0x3427d0 (_fogtiles)

// _dr_dup_MapView_FindBuildingAtPixel globals (0x28c80)
extern int g_viewTeam;                                                             // RVA 0x34d664 (_d_34d664)
extern unsigned char g_igiSelectionHasNonState2;                                 // RVA 0x343da5 (_g_igiSelectionHasNonState2)
extern int g_igiActionMode;                                                      // RVA 0x343ce4 (_g_igiActionMode)

// SaveFile_OpenWrite globals (0x326f0)
extern char g_saveFileModeWriteText[];                                           // RVA 0x1d1734 ("w")
extern char g_saveFileModeWriteBinary[];                                         // RVA 0x1d1738 ("wb")

// SavePtr_Next globals (0x32b20)
struct SavePointerPage {
    void *entries[256];
    SavePointerPage *next;
};

extern int g_savePointerIterRemaining;                                           // RVA 0x2180c0 (_g_savePointerIterRemaining)
SavePointerPage *g_savePointerIterPage = {};                                   // RVA 0x2180c4 (_g_savePointerIterPage)
extern int g_savePointerIterIndex;                                               // RVA 0x2180e0 (_g_savePointerIterIndex)

// Sound_StopState globals and Miles imports (0x33290)
// Matches canonical 32-byte LP64 SoundChannel (sample +0x00, effect +0x08, owner +0x10,
// priority +0x14, field10/stateId +0x18, reserved +0x1c) and packed 16-byte SoundRecord
// (+0x00 int16_t serial, +0x02 int16_t volume, +0x04 int32_t loopCount, +0x08 void *sfx).
struct SoundChannel {
    void *sample;
    unsigned char pad08[0x10];
    int stateId;
    unsigned char pad1c[4];
};
static_assert(sizeof(SoundChannel) == 32, "LP64 SoundChannel stride");

struct SoundState {
    short serial;
    short volume;
};

extern int g_soundChannelCount;                                                  // RVA 0x218a6c (_g_soundChannelCount)
extern SoundChannel g_soundChannels[];                                           // RVA 0x218ea8 (_g_soundChannels)
__declspec(dllimport) unsigned int __stdcall AIL_sample_status(void *sample);    // RVA 0x3688b4 (__imp__AIL_sample_status@4)
__declspec(dllimport) void __stdcall AIL_end_sample(void *sample);               // RVA 0x36891c (__imp__AIL_end_sample@4)

// 1. RVA 0x1a110 (117 B) - provisional_sub_1a110
void __fastcall Fog_Shutdown(void) {
    if (!fogReady) {
        return;
    }

    for (int team = 0; team < 9; team++) {
        for (int layer = 0; layer < 2; layer++) {
            Game_FreeSlot((layer ? g_teamHighVisibilityTiles : g_teamVisibleTiles)[team]);
            Game_FreeSlot(&(layer ? g_teamHighVisibilityTiles : g_teamVisibleTiles)[team]);
        }
    }

    for (int i = 0; i < variationCount; i++) {
        if (fogtiles[i].data != 0) {
            Game_FreeSlot(&fogtiles[i].data);
            fogtiles[i].data = 0;
        }
    }

    fogReady = 0;
}

// 2. RVA 0x209e0 (113 B) - ParseIt_CreateSymbol (provisional_sub_209e0)
struct ParseSymbol {
    int type;
    char *name;
    void *valueList;
    int pad0c;
    int pad10;
    int pad14;
    void *firstChild;
    void *lastChild;
    void *nextSibling;
    void *prevSibling;
};

ParseSymbol *__fastcall ParseIt_CreateSymbol(int type, const char *name) {
    ParseSymbol *sym = (ParseSymbol *)Game_Allocate(sizeof(ParseSymbol));
    char *nameCopy = (char *)Game_Allocate(strlen(name) + 1);
    strcpy(nameCopy, name);
    sym->name = nameCopy;
    sym->type = type;
    sym->firstChild = 0;
    sym->valueList = 0;
    sym->nextSibling = 0;
    sym->prevSibling = 0;
    sym->lastChild = 0;
    return sym;
}

// 3. RVA 0x215a0 (103 B) - ParseIt_CreateField
struct ParseField {
    int type;
    char *name;
    int pad08;
    ParseField *next;
};

ParseField *__fastcall ParseIt_CreateField(int type, const char *name) {
    ParseField *field = (ParseField *)Game_Allocate(sizeof(ParseField));
    char *nameCopy = (char *)Game_Allocate(strlen(name) + 1);
    strcpy(nameCopy, name);
    field->name = nameCopy;
    field->type = type;
    field->next = 0;
    return field;
}

// 4. RVA 0x28c80 (107 B) - _dr_dup_MapView_FindBuildingAtPixel
MapBuilding *__fastcall _dr_dup_MapView_FindBuildingAtPixel(int pixelX, int pixelY) {
    if (!MapTile_IsVisible((pixelX + 12) / 24, (pixelY + 12) / 24, g_viewTeam)) {
        return 0;
    }

    MapBuilding *building = Build_GetAtPixel(pixelX, pixelY);
    if (building != 0 &&
        (building->type->flags & 0x100) != 0 &&
        g_igiSelectionHasNonState2 != 0 &&
        g_igiActionMode == 0) {
        return 0;
    }

    return building;
}

// 5. RVA 0x326f0 (88 B) - provisional_sub_326f0
struct SaveFileHandle {
    FILE *stream;
    const char *filename;
    int pad08;
    int pad0c;
    int pad10;
    int isTextMode;
};


// 6. RVA 0x32b20 (95 B) - provisional_SavePtr_Next_32b20
void **__fastcall SavePtr_Next(void) {
    if (g_savePointerIterRemaining == 0) {
        return 0;
    }

    g_savePointerIterRemaining--;
    if (g_savePointerIterIndex == 256) {
        g_savePointerIterPage = g_savePointerIterPage->next;
        g_savePointerIterIndex = 0;
    }

    if (g_savePointerIterPage == 0) {
        return 0;
    }

    return &g_savePointerIterPage->entries[g_savePointerIterIndex++];
}

// 7. RVA 0x33290 (89 B) - Sound_StopState
unsigned char __fastcall Sound_StopState(SoundState *state) {
    unsigned char stopped = 0;
    if (!state) {
        return 0;
    }
    short targetSerial = 0;
    memcpy(&targetSerial, state, sizeof(targetSerial));
    for (int i = 0; i < g_soundChannelCount; i++) {
        if (AIL_sample_status(g_soundChannels[i].sample) != 2 &&
            g_soundChannels[i].stateId == static_cast<int>(targetSerial)) {
            AIL_end_sample(g_soundChannels[i].sample);
            stopped = 1;
        }
    }
    return stopped;
}

} // extern "C"
