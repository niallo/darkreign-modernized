// LP64 override for src/tfbuild_teleport.cpp (Tfbuild_ReadIsTeleport).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "explosion.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
ExplosionType *__fastcall provisional_sub_5c080(TextReader *reader, char *name, int capacity);

extern char g_isTeleportKeyword[];
extern char g_expectedIsTeleportKeyword[];
extern char g_expectedTeleportParam[];
extern char g_expectedTeleportExplosion[];
}

extern "C" unsigned __fastcall Tfbuild_ReadIsTeleport(
    BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    int teleportParam;

    if (!keywordRead &&
        !Tfparse_ExpectToken(reader, DR_STR(g_isTeleportKeyword, "IsTeleport"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_expectedIsTeleportKeyword, "IsTeleport"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &teleportParam)) {
        Tfparse_ReportExpected(reader, DR_STR(g_expectedTeleportParam, ""), token);
        return 0;
    }
    ExplosionType *explosion = provisional_sub_5c080(reader, token, sizeof(token));
    if (!explosion) {
        Tfparse_ReportExpected(reader, DR_STR(g_expectedTeleportExplosion, ""), token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    building->flags |= (1u << 9);
    building->teleportExplosion = explosion;
    building->teleportRange = teleportParam;
    return 1;
}
