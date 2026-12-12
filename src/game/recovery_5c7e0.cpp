// LP64 override for src/recovery_5c7e0.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0xa2 -> 0xba).
/*
 * Clean-room reconstruction of RVA 0x5c7e0 (83 B, queue provisional_sub_5c7e0)
 * Source provenance: Tfweapon.c ('CanOnlyShootHumans')
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 */

#include "retail_strings.h"

struct TfweaponRecord {
    unsigned char pad[0xba];
    unsigned char canOnlyShootHumans;
};

extern "C" {
int __fastcall Tfparse_ExpectKeyword(void *reader, int unusedEdx, const char *keyword);
int __fastcall Tfparse_ExpectOpenParen(void *reader);
int __fastcall Tfparse_ExpectCloseParen(void *reader);
extern char text_1df8a8[];
}

extern "C" int __fastcall Tfweapon_ParseCanOnlyShootHumans(void *reader, int unusedEdx, TfweaponRecord *weapon)
{
    if (!Tfparse_ExpectKeyword(reader, unusedEdx, DR_STR(text_1df8a8, "CanOnlyShootHumans"))) {
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    weapon->canOnlyShootHumans = 1;
    return 1;
}
