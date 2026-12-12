// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c3d0, 0x5c505) (309 bytes).
// Queue symbol: @tfweapon_speed_5c3d0@12 (Tfparse 'SetSpeed' parser in Tfweapon.c).
// Called from weapon definition parser at RVA 0x5d520 after matching "SetSpeed"
// with keywordRead=1.

#include "retail_strings.h"
#include "text_reader.h"

// Local view of WeaponDefinition with speed and turn-rate fields at +0x64..+0x73.
// Promote these fields into struct WeaponDefinition (include/part_type.h) during integration.
struct SpeedWeaponDefinition {
    unsigned char unknown00[0x64];
    float initialSpeed;
    float maxSpeed;
    float acceleration;
    int turnRate;
};

extern "C" {
extern const char g_tfweaponSetSpeedKeyword[];      // RVA 0x1df83c: "SetSpeed"
extern const char g_tfweaponInitialSpeedExpected[]; // RVA 0x1df848: ""
extern const char g_tfweaponMaxSpeedExpected[];     // RVA 0x1df84c: ""
extern const char g_tfweaponAccelerationExpected[]; // RVA 0x1df850: ""
extern const char g_tfweaponTurnRateExpected[];     // RVA 0x1df854: ""
extern const float g_tfweaponDegreesToBinaryAngle;  // RVA 0x1b2290: 46603.37890625f (16777216.0f / 360.0f)

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ExpectOpenParen(TextReader *reader);
unsigned __fastcall Tfparse_ReadDoubleToken(TextReader *reader, char *tokenBuffer, double *outValue);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
void __fastcall Tfparse_ReportExpected(TextReader *reader, const char *expected, const char *found);
unsigned __fastcall Tfparse_ExpectCloseParen(TextReader *reader);

unsigned __fastcall Tfweapon_ParseSpeed(
    TextReader *reader,
    int keywordRead,
    SpeedWeaponDefinition *weapon)
{
    int turnRateDegrees;
    double acceleration;
    double maxSpeed;
    double initialSpeed;
    char token[64];

    if (!Tfparse_ExpectKeyword(
            reader,
            keywordRead,
            DR_STR(g_tfweaponSetSpeedKeyword, "SetSpeed"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadDoubleToken(reader, token, &initialSpeed)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponInitialSpeedExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadDoubleToken(reader, token, &maxSpeed)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponMaxSpeedExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadDoubleToken(reader, token, &acceleration)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponAccelerationExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &turnRateDegrees)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfweaponTurnRateExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->initialSpeed = (float)initialSpeed;
    weapon->maxSpeed = (float)maxSpeed;
    weapon->acceleration = (float)acceleration;
    weapon->turnRate = ((int)((float)turnRateDegrees * g_tfweaponDegreesToBinaryAngle)) & 0xffffff;
    return 1;
}
}
