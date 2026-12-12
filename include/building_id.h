#pragma once

struct Building {
    unsigned char unknown00[0x4c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[68];
#endif
    int id;
    unsigned char unknown50[4];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_1[4];
#endif
    int state;
};

struct BuildId {
    Building *building;
    int id;
};

extern "C" Building *__fastcall BuildId_Get(BuildId *ref);
