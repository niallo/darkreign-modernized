// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x76040, 0x7640e) (974 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (line 577 assert "op", plus inlined
// Ovl_UpdateOverlayVisibility / Ovl_Remove / Ovl_ApplyFrame at lines 71, 72, 462, 463).
// Queue symbol: @Ovl_CreateAtPixels@36.

#include <string.h>
#include "overlay.h"
#include "retail_strings.h"
#include "sprite.h"

struct SpriteSectionInfo {
    int startFrame;
    int frameCount;
    int step;
    int variants;
};

extern "C" {
extern int g_viewTeam;

extern const char ovl_condition_577[];
extern const char ovl_file_577[];
extern const char ovl_condition_71[];
extern const char ovl_file_71[];
extern const char ovl_condition_72[];
extern const char ovl_file_72[];
extern const char ovl_condition_462[];
extern const char ovl_file_462[];
extern const char ovl_condition_463[];
extern const char ovl_file_463[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
SortDisplayElement *__fastcall SortDisplay_Create(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y, unsigned layer, unsigned sublayer);
void __fastcall SortDisplay_Hide(SortDisplayElement *element);
void __fastcall SortDisplay_Show(SortDisplayElement *element);
void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *left, int *top, int *right, int *bottom);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
void __fastcall AnimIterator_Clear(AnimIterator *iterator);
int __fastcall AnimIterator_Initialize(AnimIterator *iterator, AnimType *type);
void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int index, SpriteSectionInfo *info);
void __fastcall Mapgrid_AddOverlay(Overlay *overlay);
void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay);
int __fastcall Fog_IsRectVisible(int left, int top, int right, int bottom, int team);
void __fastcall Game_FreeSlot(void *slot);
}

static inline void ovlRemoveInline(Overlay *overlay) {
    if (!overlay) {
        DR_ASSERT_AT(71, ovl_file_71, ovl_condition_71, "overlay");
    }
    if (!statsEntryHead) {
        DR_ASSERT_AT(72, ovl_file_72, ovl_condition_72, "overlays");
    }
    Mapgrid_UnlinkOverlay(overlay);
    int typeIndex = overlay->typeIndex;
    if (typeIndex >= 0) {
        --g_overlayTypes[typeIndex].liveCount;
    }
    SortDisplay_RemoveAndFree(overlay->display);
    if (overlay->secondaryDisplay) {
        SortDisplay_RemoveAndFree(overlay->secondaryDisplay);
    }
    if (overlay->next) {
        overlay->next->previous = overlay->previous;
    }
    if (overlay->previous) {
        overlay->previous->next = overlay->next;
    } else {
        statsEntryHead = statsEntryHead->next;
    }
    Game_FreeSlot(&overlay);
}

static inline void Ovl_ApplyFrame(Overlay *ovl, int frame) {
    if (!ovl) {
        DR_ASSERT_AT(462, ovl_file_462, ovl_condition_462, "ovl");
    }
    if (!ovl->display) {
        DR_ASSERT_AT(463, ovl_file_463, ovl_condition_463, "ovl->display");
    }
    if (!ovl->markedForRemoval && !ovl->hiddenByFog) {
        SortDisplay_SetFrame(ovl->display, (unsigned)frame);
    }
}

static inline int Ovl_IsVisible(Overlay *overlay) {
    int left, top, right, bottom;
    SortDisplay_GetBounds(overlay->display, &left, &top, &right, &bottom);
    return Fog_IsRectVisible(left, top, right, bottom, g_viewTeam);
}

static inline void Ovl_UpdateOverlayVisibility(Overlay *overlay) {
    if (Ovl_IsVisible(overlay)) {
        if (overlay->markedForRemoval) {
            ovlRemoveInline(overlay);
            return;
        }
        overlay->hiddenByFog = 0;
    } else {
        overlay->hiddenByFog = 1;
    }
    if (!overlay->hiddenByFog) {
        SortDisplay_Show(overlay->display);
        Ovl_ApplyFrame(overlay, overlay->frame);
        if (overlay->secondaryDisplay) {
            SortDisplay_Show(overlay->secondaryDisplay);
            Ovl_ApplyFrame(overlay, overlay->frame);
        }
    }
}

extern "C" Overlay *__fastcall Ovl_CreateAtPixels(int typeIndex, unsigned id, int palette,
    unsigned level, Sprite *image, unsigned first, unsigned second,
    int pixelX, int pixelY) {
    Overlay *op = static_cast<Overlay *>(Game_Allocate(sizeof(Overlay)));
    if (!op) {
        DR_ASSERT_AT(577, ovl_file_577, ovl_condition_577, "op");
    }
    memset(op, 0, sizeof(Overlay));
    if (typeIndex != -1) {
        ++g_overlayTypes[typeIndex].liveCount;
    }
    op->pixelX = pixelX;
    op->pixelY = pixelY;
    op->display = SortDisplay_Create(image, 0, palette, 0, 0, pixelX, pixelY, level, 0);
    op->secondaryDisplay = 0;
    SortDisplay_Hide(op->display);
    op->typeIndex = typeIndex;
    op->partId = id;
    op->palette = palette;
    op->first = first;
    op->second = second;
    op->hiddenByFog = 1;
    op->markedForRemoval = 0;
    op->cellNext = 0;
    op->cellPrevious = 0;
    op->runtimeStateC = 0;
    op->runtimeStateA = 0;
    op->typeData = 0;
    op->frame = 0;
    AnimIterator_Clear(&op->primaryAnim);
    AnimIterator_Clear(&op->secondaryAnim);
    op->tileX = pixelX / 24;
    op->tileY = pixelY / 24;
    if (typeIndex >= 0) {
        OverlayType *type = &g_overlayTypes[typeIndex];
        op->typeData = type->unknown168[3];
        AnimIterator_Initialize(&op->primaryAnim, reinterpret_cast<AnimType *>(type->unknown154[0]));
        if (type->unknown154[1]) {
            AnimIterator_Initialize(&op->secondaryAnim, reinterpret_cast<AnimType *>(type->unknown154[1]));
            op->secondaryDisplay = SortDisplay_Create(op->secondaryAnim.sprite, 0, palette, 0, 0, pixelX, pixelY, 1, 0);
            SortDisplay_Hide(op->secondaryDisplay);
            SortDisplay_SetState(op->secondaryDisplay, 2);
            SortDisplay_SetPalette(op->secondaryDisplay, 0x30);
        }
    } else {
        SpriteSectionInfo sectionInfo;
        Sprite_ReadSectionInfo(op->display->sprite, 0, &sectionInfo);
        op->primaryAnim.type = 0;
        op->primaryAnim.span = 0;
        op->primaryAnim.step = sectionInfo.step;
        op->primaryAnim.frame = sectionInfo.startFrame << 16;
    }
    op->next = statsEntryHead;
    op->previous = 0;
    if (statsEntryHead) {
        statsEntryHead->previous = op;
    }
    statsEntryHead = op;
    Mapgrid_AddOverlay(op);
    Ovl_UpdateOverlayVisibility(op);
    return op;
}
