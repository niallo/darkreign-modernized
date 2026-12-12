#include "game_report.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x18b730, formerly provisional_sub_18b730.
// Observed Smacker handle prefix only; no assertion about its full extent.
// No existing shared Smacker type was found in include/ or src/.
struct SmackerFrame {
    unsigned long version;
    unsigned long width;
    unsigned long height;
};
extern "C" {
int __fastcall Video_GetMovieSurfaceFormat();
extern const char g_redsmkSourcePath[];
extern const char g_redsmkUnknownPixelFormat[];
// IAT slot RVA 0x368944, smackw32.DLL ordinal 23. Semantic name inferred
// from seven pushed arguments and centering; exact SDK declaration unknown.
typedef unsigned long (__stdcall *SmackerCopyToBuffer)(SmackerFrame *,
    unsigned long, unsigned long, unsigned long, unsigned long, void *, unsigned long);
extern SmackerCopyToBuffer g_smackerCopyToBuffer;
}

static inline unsigned long CopyCenteredFrame(void *pixels, unsigned long pitch,
    unsigned long bufferHeight, SmackerFrame *frame, unsigned long flags)
{
    // Unsigned wrap and logical shifts are deliberate, including oversized frames.
    return g_smackerCopyToBuffer(frame, (640UL - frame->width) >> 1,
        (480UL - frame->height) >> 1, pitch, bufferHeight, pixels, flags);
}

extern "C" unsigned long __fastcall RedSmk_CopyCentered16BitFrame(
    void *pixels, unsigned long pitch, unsigned long bufferHeight, SmackerFrame *frame)
{
    int format = Video_GetMovieSurfaceFormat();
    if (format == 0x22b)
        return CopyCenteredFrame(pixels, pitch, bufferHeight, frame, 0x80000000UL);
    if (format == 0x235)
        return CopyCenteredFrame(pixels, pitch, bufferHeight, frame, 0xc0000000UL);
    if (format == 0x22c)
        return CopyCenteredFrame(pixels, pitch, bufferHeight, frame, 0xa0000000UL);
    if (format == 0x28f)
        return CopyCenteredFrame(pixels, pitch, bufferHeight, frame, 0xe0000000UL);
    g_reportFile = DR_STR(g_redsmkSourcePath, "D:\\Dev\\Projects\\DarkReign\\Shell\\redsmk.c");
    g_reportLine = 164;
    Game_Report(1, DR_STR(g_redsmkUnknownPixelFormat,
        "Unrecognized 16 bit pixel format on video card"));
    // Read dimensions after Game_Report, which may mutate aliased state.
    return CopyCenteredFrame(pixels, pitch, bufferHeight, frame, 0x80000000UL);
}
