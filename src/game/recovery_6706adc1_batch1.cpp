// Batched recovery TU for lane DRAIN-6706adc1-batch1 (GOG 2.1.0.46 DKREIGN.EXE).
// Units:
// 1. [0xd6190, 0xd61fe)  110 B  @Orders_EnqueueCommand60@4 (existing binding: @update_d6190@4)
// 2. [0xd87d1, 0xd8846)  117 B  _Raster_DrawCircleOctantTopRightX
// 3. [0xd891a, 0xd898a)  112 B  _Raster_DrawCircleOctantBottomRightY
// 4. [0xd8a60, 0xd8ac6)  102 B  _Raster_DrawCircleOctantTopLeftY
// 5. [0x179c50, 0x179ca6) 86 B  @Shell_CreateMainTextButton@28

#include "orders_payload_views.h"

extern "C" void* __fastcall RedWin_CreateControl(
    unsigned long controlType,
    void* parent,
    int flags,
    int x,
    int y,
    int width,
    int height,
    unsigned long param,
    unsigned long styleA,
    unsigned long styleB,
    unsigned long styleC);

// ---------------------------------------------------------------------------
// Unit 1: GOG 2.1.0.46 DKREIGN.EXE [0xd6190, 0xd61fe) (110 bytes).
// Existing binding: @update_d6190@4. Semantic name: Orders_EnqueueCommand60.
// Allocates/pops a 20-byte FileRecord from g_fileRecordFreeList (or calls
// Game_Allocate(20)), stores kind=0x3c (60), payloadSize=0, flags=(unsigned char)team,
// and appends it to g_fileRecordChain1.
// ---------------------------------------------------------------------------
extern "C" void __fastcall Orders_EnqueueCommand60(unsigned team)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    }
    // Retail writes before checking for null. This relies on pinned VC4.2
    // preserving the null-path stores and test; other profiles need review.
    record->next = 0;
    record->kind = 0x3c;
    record->payloadSize = 0;
    record->flags = (unsigned char)team;
    if (record) {
        record->next = 0;
        if (!g_fileRecordChain1.tail) {
            g_fileRecordChain1.head = record;
        } else {
            g_fileRecordChain1.tail->next = record;
            record = g_fileRecordChain1.tail->next;
        }
        g_fileRecordChain1.tail = record;
        ++g_fileRecordChain1.count;
    }
}

// ---------------------------------------------------------------------------
// Unit 2: GOG 2.1.0.46 DKREIGN.EXE [0xd87d1, 0xd8846) (117 bytes).
// Existing binding: _Raster_DrawCircleOctantTopRightX.
// Caller: Graph_DrawCircle at 0x9ddc4 (12-argument __cdecl).
// Hand-assembled 8-bit clipped circle-octant step-line rasterizer
// (increasing X, increasing Y octant). Takes one unconditional initial step
// so the shared top-center pixel is not double-drawn, skips pixels outside
// the clip region while x <= maxX && y <= maxY && (x < clipLeft || y < clipTop),
// then writes (unsigned char)color to rowPtr[x] while y <= maxY && x <= maxX.
// clipRight and clipBottom are unused (already incorporated into maxX/maxY).
// ---------------------------------------------------------------------------
extern "C" void __cdecl Raster_DrawCircleOctantTopRightX(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int startX,
    int startY,
    int maxX,
    int maxY,
    int clipLeft,
    int clipTop,
    int clipRight,
    int clipBottom,
    int color)
{
    int x = startX;
    int y = startY;
    unsigned char pixel = (unsigned char)color;

    (void)clipRight;
    (void)clipBottom;

    if (*stepTable++ != 0) {
        ++y;
        rowPtr += rowPitch;
    }
    ++x;

    while (x <= maxX && y <= maxY && (x < clipLeft || y < clipTop)) {
        ++x;
        if (*stepTable++ != 0) {
            ++y;
            rowPtr += rowPitch;
        }
    }

    while (y <= maxY && x <= maxX) {
        rowPtr[x] = pixel;
        ++x;
        if (*stepTable++ != 0) {
            ++y;
            rowPtr += rowPitch;
        }
    }
}

// ---------------------------------------------------------------------------
// Unit 3: GOG 2.1.0.46 DKREIGN.EXE [0xd891a, 0xd898a) (112 bytes).
// Existing binding: _Raster_DrawCircleOctantBottomRightY.
// Caller: Graph_DrawCircle at 0x9df36 (12-argument __cdecl).
// Hand-assembled 8-bit clipped circle-octant step-line rasterizer
// (increasing Y, decreasing X octant). Takes one unconditional initial step
// (++y, x -= *stepTable++, rowPtr += rowPitch), skips pixels while
// x >= minX && y <= maxY && (x >= clipRight || y < clipTop), then writes
// (unsigned char)color to rowPtr[x] while y <= maxY && x >= minX.
// clipLeft and clipBottom are unused (already incorporated into minX/maxY).
// ---------------------------------------------------------------------------
extern "C" void __cdecl Raster_DrawCircleOctantBottomRightY(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int minX,
    int startY,
    int startX,
    int maxY,
    int clipLeft,
    int clipTop,
    int clipRight,
    int clipBottom,
    int color)
{
    int x = startX;
    int y = startY;
    unsigned char pixel = (unsigned char)color;

    (void)clipLeft;
    (void)clipBottom;

    ++y;
    x -= *stepTable++;
    rowPtr += rowPitch;

    while (x >= minX && y <= maxY && (x >= clipRight || y < clipTop)) {
        ++y;
        x -= *stepTable++;
        rowPtr += rowPitch;
    }

    while (y <= maxY && x >= minX) {
        rowPtr[x] = pixel;
        ++y;
        x -= *stepTable++;
        rowPtr += rowPitch;
    }
}

// ---------------------------------------------------------------------------
// Unit 4: GOG 2.1.0.46 DKREIGN.EXE [0xd8a60, 0xd8ac6) (102 bytes).
// Existing binding: _Raster_DrawCircleOctantTopLeftY.
// Caller: Graph_DrawCircle at 0x9e097 (12-argument __cdecl).
// Hand-assembled 8-bit clipped circle-octant step-line rasterizer
// (decreasing Y, increasing X octant). No initial step (shared left-center
// pixel is drawn here and skipped by Raster_DrawCircleOctantBottomLeftY).
// Skips pixels while x <= maxX && y >= minY && (x < clipLeft || y >= clipBottom),
// then writes (unsigned char)color to rowPtr[x] while y >= minY && x <= maxX.
// clipTop and clipRight are unused (already incorporated into minY/maxX).
// ---------------------------------------------------------------------------
extern "C" void __cdecl Raster_DrawCircleOctantTopLeftY(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int startX,
    int minY,
    int maxX,
    int startY,
    int clipLeft,
    int clipTop,
    int clipRight,
    int clipBottom,
    int color)
{
    int x = startX;
    int y = startY;
    unsigned char pixel = (unsigned char)color;

    (void)clipTop;
    (void)clipRight;

    while (x <= maxX && y >= minY && (x < clipLeft || y >= clipBottom)) {
        --y;
        x += *stepTable++;
        rowPtr -= rowPitch;
    }

    while (y >= minY && x <= maxX) {
        rowPtr[x] = pixel;
        --y;
        x += *stepTable++;
        rowPtr -= rowPitch;
    }
}

// ---------------------------------------------------------------------------
// Unit 5: GOG 2.1.0.46 DKREIGN.EXE [0x179c50, 0x179ca6) (86 bytes).
// Existing binding: @Shell_CreateMainTextButton@28.
// Creates a 'BTTN' (0x4254544e) control under parent and, if non-null, a child
// 'TEXT' (0x54455854) control with flags 0xa3 and style args 0xa, 0xb, 0xc.
// ---------------------------------------------------------------------------
extern "C" void* __fastcall Shell_CreateMainTextButton(
    void* parent,
    int x,
    int y,
    int width,
    int height,
    unsigned long buttonParam,
    unsigned long textParam)
{
    void* button = RedWin_CreateControl(
        0x4254544e,
        parent,
        0,
        x,
        y,
        width,
        height,
        buttonParam,
        0,
        0,
        0);
    if (button != 0) {
        RedWin_CreateControl(
            0x54455854,
            button,
            0xa3,
            0,
            0,
            width,
            height,
            textParam,
            0xa,
            0xb,
            0xc);
    }
    return button;
}
