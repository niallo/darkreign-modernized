typedef int (__fastcall *TextFileCharWidthCallback)(unsigned int ch);
typedef void (__fastcall *TextFileLineCallback)(const char *line);

extern "C" {
extern int g_singleByteText; // RVA 0x32bfe0 (_g_singleByteText)
extern int g_hasExpansionCd; // RVA 0x34d6f8 (_g_hasExpansionCd)

// RVA 0x74740 (@TextFile_WrapAndEmitLines@20)
int __fastcall TextFile_WrapAndEmitLines(
    const char *filename,
    int sectionIndex,
    int maxWidth,
    TextFileCharWidthCallback charWidthCallback,
    TextFileLineCallback emitLineCallback);

// RVA 0x74930 (@TextFile_WrapAndEmitSingleByteLines@20)
int __fastcall TextFile_WrapAndEmitSingleByteLines(
    const char *filename,
    int sectionIndex,
    int maxWidth,
    TextFileCharWidthCallback charWidthCallback,
    TextFileLineCallback emitLineCallback);
}

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x74c80, 0x74cc5) (69 bytes).
// Queue symbol: sub_74c80; bound as @Briefing_LoadWrappedText@20.
// Dispatches wrapped text loading to either the alternate-font multi-byte
// wrapper (TextFile_WrapAndEmitLines, when neither g_singleByteText nor
// g_hasExpansionCd is set) or the single-byte wrapper
// (TextFile_WrapAndEmitSingleByteLines).
extern "C" int __fastcall Briefing_LoadWrappedText(
    const char *filename,
    int sectionIndex,
    int maxWidth,
    TextFileCharWidthCallback charWidthCallback,
    TextFileLineCallback emitLineCallback)
{
    if (!g_singleByteText && !g_hasExpansionCd) {
        return TextFile_WrapAndEmitLines(
            filename, sectionIndex, maxWidth, charWidthCallback, emitLineCallback);
    }
    return TextFile_WrapAndEmitSingleByteLines(
        filename, sectionIndex, maxWidth, charWidthCallback, emitLineCallback);
}
