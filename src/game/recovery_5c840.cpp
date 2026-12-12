// LP64 override for src/recovery_5c840.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0xa3 -> 0xbb).
/*
 * Clean-room reconstruction of RVA 0x5c840 (83 B, queue provisional_sub_5c840)
 * Source provenance: Tfweapon.c ('CanOnlyShootNonHumans')
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 */

#include "retail_strings.h"

struct TfweaponRecord {
    unsigned char pad[0xbb];
    unsigned char canOnlyShootNonHumans;
};

extern "C" {
int __fastcall Tfparse_ExpectKeyword(void *reader, int unusedEdx, const char *keyword);
int __fastcall Tfparse_ExpectOpenParen(void *reader);
int __fastcall Tfparse_ExpectCloseParen(void *reader);
extern char text_1df8bc[];
}

extern "C" int __fastcall Tfweapon_ParseCanOnlyShootNonHumans(void *reader, int unusedEdx, TfweaponRecord *weapon)
{
    if (!Tfparse_ExpectKeyword(reader, unusedEdx, DR_STR(text_1df8bc, "CanOnlyShootNonHumans"))) {
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    weapon->canOnlyShootNonHumans = 1;
    return 1;
}
