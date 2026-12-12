#include "retail_strings.h"

// Retail RVA 0x398b0 (141 B), provisional_sub_398b0, Tfbuild parser helper
struct TextReader;

extern "C" unsigned int __fastcall Tfparse_ExpectToken(
    TextReader *reader,
    const char *expected,
    char *token);
extern "C" void __fastcall Tfparse_ReportExpected(
    TextReader *reader,
    const char *expected,
    const char *actual);
extern "C" unsigned int __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
extern "C" unsigned int __fastcall Tfparse_ReadIntegerToken(
    TextReader *reader,
    char *token,
    int *outValue);
extern "C" unsigned int __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

extern "C" char g_tfbuildSetCpuGainToken[];
extern "C" char g_tfbuildSetCpuGainExpected[];
extern "C" char g_tfbuildSetCpuGainEmptyExpected[];

extern "C" int __fastcall Tfbuild_ReadSetCpuGain(
    TextReader *reader,
    int keywordRead,
    int *outGain)
{
    char token[64];

    if (!keywordRead &&
        !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildSetCpuGainToken, "SetCPUGain"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildSetCpuGainExpected, "SetCPUGain"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, outGain)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildSetCpuGainEmptyExpected, ""), token);
        return 0;
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}
