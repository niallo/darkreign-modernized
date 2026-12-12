// Independent reconstruction for GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x75d80, 0x75eed) (365 B).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (asserts at lines 476, 477, 286, 462, 463).
// Function: @Ovl_AdvanceAnimation@4 (profile: vc42-squad).

#include "overlay.h"
#include "retail_strings.h"

struct SpriteSectionInfo {
    int startFrame;
    int endFrame;
    int field08;
    int field0c;
};

struct OverlayWithAnim {
    unsigned partId;                      // +0x00
    SortDisplayElement *display;          // +0x04
    SortDisplayElement *secondaryDisplay; // +0x08
    int animMode;                         // +0x0c
    int animSection;                      // +0x10
    int animFrameFixed;                   // +0x14
    int animStepFixed;                    // +0x18
    unsigned animPad[4];                  // +0x1c..+0x2b
    AnimIterator secondaryAnim;           // +0x2c
    int typeIndex;                        // +0x4c
    int palette;                          // +0x50
    int tileX;                            // +0x54
    int tileY;                            // +0x58
    unsigned first;                       // +0x5c
    unsigned second;                      // +0x60
    int frame;                            // +0x64
    int pixelX;                           // +0x68
    int pixelY;                           // +0x6c
    unsigned typeData;                    // +0x70
    unsigned runtimeStateA;               // +0x74
    unsigned runtimeStateB;               // +0x78
    unsigned runtimeStateC;               // +0x7c
    unsigned char hiddenByFog;            // +0x80
    unsigned char markedForRemoval;       // +0x81
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Sprite_ReadSectionInfo(Sprite *sprite, int index, SpriteSectionInfo *info);

extern const char ovl_condition_476[]; // RVA 0x1e82cc ("ovl")
extern const char retail_source_path_001e82d0[];      // RVA 0x1e82d0 ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")
extern const char ovl_condition_477[]; // RVA 0x1e82f0 ("ovl->display")
extern const char retail_source_path_001e8300[];      // RVA 0x1e8300 ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")
extern const char ovl_condition_286[]; // RVA 0x1e8230 ("ovl")
extern const char ovl_file_286[];      // RVA 0x1e8234 ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")
extern const char ovl_condition_462[]; // RVA 0x1e8278 ("ovl")
extern const char ovl_file_462[];      // RVA 0x1e827c ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")
extern const char ovl_condition_463[]; // RVA 0x1e829c ("ovl->display")
extern const char ovl_file_463[];      // RVA 0x1e82ac ("D:\\Dev\\Projects\\DarkReign\\Ovl.c")

int __fastcall Ovl_AdvanceAnimation(Overlay *overlay)
{
    OverlayWithAnim *ovl = reinterpret_cast<OverlayWithAnim *>(overlay);
    SpriteSectionInfo sectionInfo;

    if (!ovl) {
        DR_ASSERT_AT(476, retail_source_path_001e82d0, ovl_condition_476, "ovl");
    }
    if (!ovl->display) {
        DR_ASSERT_AT(477, retail_source_path_001e8300, ovl_condition_477, "ovl->display");
    }

    Sprite_ReadSectionInfo(ovl->display->sprite, ovl->animSection, &sectionInfo);

    switch (ovl->animMode) {
    case 0:
        return 1;

    case 1:
        {
            ovl->animFrameFixed += ovl->animStepFixed;
            int endLimit = (sectionInfo.endFrame + 1) << 16;
            if (ovl->animFrameFixed >= endLimit) {
                ovl->animFrameFixed += ((sectionInfo.startFrame - sectionInfo.endFrame - 1) << 16);
                if (ovl->animFrameFixed >= endLimit) {
                    ovl->animFrameFixed = sectionInfo.startFrame << 16;
                }
            }
        }
        break;

    case 2:
        ovl->animFrameFixed += ovl->animStepFixed;
        if (ovl->animFrameFixed >= ((sectionInfo.endFrame + 1) << 16)) {
            return 1;
        }
        break;

    case 3:
        ovl->animFrameFixed -= ovl->animStepFixed;
        if (ovl->animFrameFixed < (sectionInfo.startFrame << 16)) {
            return 1;
        }
        break;
    }

    int frame = ovl->animFrameFixed >> 16;
    if (!ovl) {
        DR_ASSERT_AT(286, ovl_file_286, ovl_condition_286, "ovl");
    }
    int typeIndex = ovl->typeIndex;
    ovl->frame = frame;
    if (typeIndex == -1) {
        if (!ovl) {
            DR_ASSERT_AT(462, ovl_file_462, ovl_condition_462, "ovl");
        }
        if (!ovl->display) {
            DR_ASSERT_AT(463, ovl_file_463, ovl_condition_463, "ovl->display");
        }
        if (!ovl->markedForRemoval && !ovl->hiddenByFog) {
            SortDisplay_SetFrame(ovl->display, frame);
        }
    }
    return 0;
}
}
