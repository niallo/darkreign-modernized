// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc3a40, 0xc3c1f) (479 bytes).
// Source unit: Build.c (Game_Assert at line 584, file 0x1faaf0, condition 0x1faaec "b").
// Queue provenance: sub_c3a40. Proposed semantic name: Build_UpdateStatusOverlay.
// Immediately follows Build_UpdateAnimation (0xc3930, Build.c lines 530-532).

#include "overlay_type.h"
#include "retail_strings.h"
#include "sortdisp.h"
#include "sprite.h"
#include "team_data.h"

struct SpriteFrameOffsets {
    unsigned char x, y, value;
};

struct PixelPosition {
    int x, y;
};

struct Overlay {
    unsigned partId;
    SortDisplayElement *display;
    unsigned char unknown08[0x5c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_0[36];
#endif
    int frame;
};

struct BuildingStatusDefinition {
    unsigned char unknown00[112];
    int statusOverlayTypes[5];
};

struct BuildingStatusView {
    BuildingStatusDefinition *definition;
    Overlay *groundOverlay;
    Overlay *baseOverlay;
    Overlay *animOverlay;
    Overlay *extraOverlay;
    Overlay *statusOverlay;
    unsigned char unknown18[140 - 48];
    int currentStatusOverlay;         // arm64: 140 (Building::unknown48)
    unsigned char unknown4c[152 - 144];
    int team;                         // arm64: 152
    int state;                        // arm64: 156
    unsigned char unknown58[184 - 160];
    int tileX;                        // arm64: 184
    int tileY;                        // arm64: 188
    unsigned char unknown78[460 - 192];
    int statusOverride;               // arm64: 460
};

extern "C" {

extern int g_viewTeam;
extern OverlayType g_overlayTypes[];
// Missing from config/bindings.json (COFF underscore symbols):
//   0x1faaec: "b"
//   0x1faaf0: "D:\\Dev\\Projects\\DarkReign\\Build.c" (non-underscore key retail_source_path_001faaf0 exists)
extern const char g_buildStatusOverlayAssertCond[];
extern const char g_buildStatusOverlayAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Ovl_Remove(Overlay *overlay);
Overlay *__fastcall Ovl_CreateAtPixels(
    int typeIndex,
    unsigned id,
    unsigned palette,
    unsigned level,
    dr_uptr image,
    unsigned first,
    unsigned second,
    int pixelX,
    int pixelY);
Sprite *__fastcall SortDisplay_GetSprite(const SortDisplayElement *element);
void __fastcall SortDisplay_GetPosition(SortDisplayElement *element, int *x, int *y);
void __fastcall Sprite_ReadFrameOffsets(
    Sprite *sprite,
    int variant,
    int frame,
    int rotation,
    SpriteFrameOffsets *offsets);

void __fastcall Build_UpdateStatusOverlay(BuildingStatusView *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            584,
            g_buildStatusOverlayAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildStatusOverlayAssertCond,
            "b");
    }

    int statusSlot;
    if (b->statusOverride) {
        statusSlot = 1;
    } else {
        switch (b->state) {
        case 3:
            statusSlot = 0;
            break;
        case 12:
        case 13:
            statusSlot = 0;
            break;
        case 4:
            statusSlot = 4;
            break;
        case 10:
            statusSlot = 2;
            break;
        case 11:
            statusSlot = 3;
            break;
        default:
            statusSlot = -1;
            break;
        }
    }

    if (b->currentStatusOverlay == statusSlot) {
        return;
    }

    if (b->team != g_viewTeam) {
        return;
    }

    int overlayTypeIndex = (statusSlot >= 0 && statusSlot < 5)
        ? b->definition->statusOverlayTypes[statusSlot]
        : -1;
    if (b->statusOverlay) {
        Ovl_Remove(b->statusOverlay);
        b->statusOverlay = 0;
    }

    if (statusSlot != -1 && overlayTypeIndex != -1) {
        OverlayType *ovlType = &g_overlayTypes[overlayTypeIndex];
        PixelPosition pos;
        Sprite *sprite;

        if (b->baseOverlay && b->baseOverlay->display &&
            (sprite = SortDisplay_GetSprite(b->baseOverlay->display)) != 0) {
            SpriteFrameOffsets baseOffset;
            SpriteFrameOffsets attachOffset;

            SortDisplay_GetPosition(b->baseOverlay->display, &pos.x, &pos.y);
            Sprite_ReadFrameOffsets(sprite, 0, b->baseOverlay->frame, 0, &baseOffset);
            Sprite_ReadFrameOffsets(sprite, 1, b->baseOverlay->frame, 0, &attachOffset);
            pos.x += attachOffset.x - baseOffset.x;
            pos.y += attachOffset.y - baseOffset.y;
        } else {
            pos.x = b->tileX * 24;
            pos.y = b->tileY * 24;
        }

        b->statusOverlay = Ovl_CreateAtPixels(
            overlayTypeIndex,
            static_cast<unsigned>(-1),
            g_teamData[b->team].palette,
            ovlType->unknown168[2],
            ovlType->unknown154[2],
            ovlType->unknown168[0],
            ovlType->unknown168[1],
            pos.x,
            pos.y);
    }

    b->currentStatusOverlay = statusSlot;
}

}  // extern "C"
