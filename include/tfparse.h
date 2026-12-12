#pragma once

typedef struct TextReader TextReader;
#ifdef DR_NATIVE_ARCHIVE
typedef struct PackClass PackClass;
#endif

#ifdef __cplusplus
extern "C" {
#endif
#ifdef DR_NATIVE_ARCHIVE
void __fastcall Tfparse_SetPackClass(PackClass *packClass);
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
const unsigned char *Tfparse_ReaderBytes(const TextReader *reader, unsigned *size);
#endif
unsigned __fastcall Tfparse_ExpectToken(TextReader *reader, const char *expected, char *token);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *token);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);
#ifdef __cplusplus
}
#endif
