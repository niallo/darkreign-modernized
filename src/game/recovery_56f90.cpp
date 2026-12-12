/*
 * Tfgen_LoadSettings
 * Retail RVA: 0x56f90 (37 bytes), queue symbol: @provisional_sub_56f90@8
 * Opens a text-file parser reader, parses general settings via 0x56fc0, and destroys the reader.
 */

struct TfparseReader;

extern "C" {
TfparseReader* __fastcall Tfparse_OpenReader(const char* filename, int flags);
void __fastcall Tfparse_DestroyReader(TfparseReader* reader);
void __fastcall provisional_sub_56fc0(TfparseReader* reader);
}

extern "C" int __fastcall Tfgen_LoadSettings(const char* filename, int flags)
{
    TfparseReader* reader = Tfparse_OpenReader(filename, flags);
    if (reader == 0) {
        return 0;
    }

    provisional_sub_56fc0(reader);
    Tfparse_DestroyReader(reader);
    return 1;
}
