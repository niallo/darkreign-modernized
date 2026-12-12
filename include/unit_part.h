#pragma once

struct PartType;
struct SortDisplayElement;
struct UnitPart {
    PartType *type;
    int id;
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_0[20];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix_8[12];
#endif
    int kind;
    unsigned char unknown0c[0x2c - 0x0c];
    int motionState;
    unsigned char unknown30[0x64 - 0x30];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix_100[8];
#endif
    SortDisplayElement *display;
    unsigned char unknown68[0x80 - 0x68];
    unsigned direction;
    unsigned char unknown84[0xb4 - 0x84];
    struct SquadMember *owner;
    UnitPart *next;
};
