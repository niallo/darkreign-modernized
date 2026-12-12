/*
 * Tfweapon_LoadWeaponDefinition
 * Retail RVA: 0x5ea20 (50 bytes), queue symbol: @provisional_sub_5ea20@8
 * Opens a text-file parser reader, parses a weapon definition, and destroys the reader.
 */

struct TfparseReader;

extern "C" {
TfparseReader* __fastcall Tfparse_OpenReader(const char* filename, int flags);
void __fastcall Tfparse_DestroyReader(TfparseReader* reader);
int __fastcall Tfweapon_ParseWeaponDefinition(TfparseReader* reader);
}

extern "C" int __fastcall Tfweapon_LoadWeaponDefinition(const char* filename, int flags)
{
    TfparseReader* reader = Tfparse_OpenReader(filename, flags);
    if (reader == 0) {
        return 0;
    }

    if (!Tfweapon_ParseWeaponDefinition(reader)) {
        Tfparse_DestroyReader(reader);
        return 0;
    }

    Tfparse_DestroyReader(reader);
    return 1;
}
