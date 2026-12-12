// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0xa9dc0,0xaa056).
// Original name unknown. Layout and helper names remain provisional.
#include "tfparse.h"
#include "overlay_type.h"
#include "game_report.h"
extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
int __fastcall Types_FindOverlay(const char *);
void __fastcall Ovl_GetTypeEffectOrigin(OverlayType *, int, int, int *, int *);
int __fastcall Ovl_CanPlaceEffect(OverlayType *, int, int, int, int);
int __fastcall Part_ReserveId(int);
void __fastcall Ovl_CreateAtTile(int, int, int, unsigned, dr_uptr, unsigned, unsigned, int, int);
void __fastcall Ovl_ApplyOverlayEffect(OverlayType *, int, int);
extern OverlayType g_overlayTypes[];
extern int g_mapWidth, g_mapHeight;
extern int g_tacticsPostInitFlag, accountErrorExpansion, accountErrorBase;
extern const char text_1f7e3c[], text_1f7e48[], text_1f7e6c[], text_1f7e98[], text_1f7ebc[];
extern const char text_1f7f04[], text_1f7f28[], text_1f7f4c[], text_1f7f70[];
}

extern "C" int __fastcall provisional_Tfscen_c_routine_at_0xa9dc0(TextReader *reader, int tokenAlreadyRead) {
    int x = -1;
    int y = -1;
    int localX, localY, id;
    char name[64];
    char token[64];
    if (!tokenAlreadyRead && !Tfparse_ExpectToken(reader, text_1f7e3c, token)) return 0;
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &id)) return 0;
    if (!Tfparse_ReadStringToken(reader, name, 64)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &x)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &y)) return 0;
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    int index = Types_FindOverlay(name);
    if (index < 0) {
        if (g_tacticsPostInitFlag) {
            g_reportFile = text_1f7e48;
            g_reportLine = 1605;
            Game_Report(1, text_1f7e6c, name);
            accountErrorExpansion = 1;
        } else {
            g_reportFile = text_1f7e98;
            g_reportLine = 1611;
            Game_Report(1, text_1f7ebc, name);
            accountErrorBase = 1;
        }
        return 1;
    }
    if (x > 0 && y > 0 && x < g_mapWidth && y < g_mapHeight) {
        OverlayType *type = &g_overlayTypes[index];
        Ovl_GetTypeEffectOrigin(type, x, y, &localX, &localY);
        if (!Ovl_CanPlaceEffect(type, localX, localY, 0, 0)) {
            g_reportFile = text_1f7f4c;
            g_reportLine = 1630;
            Game_Report(1, text_1f7f70, name, x, y);
            return 1;
        }
        Part_ReserveId(id);
        Ovl_CreateAtTile(index, id, -1, type->unknown168[2], type->unknown154[2],
                         type->unknown168[0], type->unknown168[1], x, y);
        Ovl_ApplyOverlayEffect(type, localX, localY);
        return 1;
    }
    g_reportFile = text_1f7f04;
    g_reportLine = 1620;
    Game_Report(1, text_1f7f28, name, x, y);
    return 1;
}
