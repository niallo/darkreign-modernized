#ifndef DR_ME_BRUSH_BUILD_H
#define DR_ME_BRUSH_BUILD_H

#include "dr_types.h"
// Shared MapEditor building-brush and point-probe types for
// GOG 2.1.0.46 DKREIGN.EXE (MeBrushBuild / Me.cpp).
//
// Verified retail identities:
//   0x6bf30   @BuildTeamIterator_Start@12
//   0x6c0a0   @BuildTeamIterator_Next@4
//   0xe7fa0   ?MeBrushBuild_FindAtPoint@@YGPAUMeBrushBuild@@PBUEditorPoint@@@Z
//   0xe89d0   ??1MeBrushBuild@@UAE@XZ
//   0x11e070  ??0MeBrushBuild@@QAE@PAUBrushBuilding@@@Z
//   0x1b2780  _menuBoundsTable (UiBounds vtable)

struct BrushBuilding;

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {
    extern const char rectMethods[]; // RVA 0x1b2780
    void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
    BrushBuilding * __fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
}

struct EditorPoint {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08
};

struct UiBounds {
    const char *vtable;  // +0x00
    int x;               // +0x04
    int y;               // +0x08
    int width;           // +0x0c
    int height;          // +0x10

    UiBounds(int left, int top, int w, int h)
        : vtable(rectMethods), x(left), y(top), width(w), height(h) {}
};

struct UiListNode {
    UiListNode *next;    // +0x04
    UiListNode *prev;    // +0x08

    virtual ~UiListNode();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual int IntersectsBounds(const UiBounds &bounds); // +0x3c
};

struct MeBrushItem : public UiListNode {
    int worldX;          // +0x0c
    int worldY;          // +0x10
    unsigned int flags;  // +0x14
};

struct MeBrushBuild : public MeBrushItem {
    unsigned char placementMask[0x1a8 - 0x18]; // +0x18..+0x1a7
    BrushBuilding *selectedBuilding;           // +0x1a8
    int unknown1ac;                            // +0x1ac
    EditorPoint dragOffset;                    // +0x1b0..+0x1bb

    MeBrushBuild(BrushBuilding *building);     // RVA 0x11e070
    virtual ~MeBrushBuild();                   // RVA 0xe89d0
};

DR_I386_SIZE_CHECK(DrMeBrushBuildSizeCheck, sizeof(MeBrushBuild) == 0x1bc);

MeBrushBuild * __stdcall MeBrushBuild_FindAtPoint(const EditorPoint *point);

#endif // DR_ME_BRUSH_BUILD_H
