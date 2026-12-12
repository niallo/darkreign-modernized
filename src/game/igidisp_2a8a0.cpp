// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x2a8a0..0x2a8cc (44 bytes).
// Source unit: Igidisp.c (queue symbol: sub_2a8a0).
// Semantic name: Igidisp_CloseTextListBox (original symbol name unresolved).

struct Slist;

struct IgiZoneRecord {
    int id;
    int secondId;
    int type;
    unsigned short lx, ly, rx, ry, value;
    unsigned char flag16, flag17;
    unsigned long argument;
    void *nextactive;
    void *prevactive;
    union {
        Slist *listBox;
        #ifdef DR_PORT_LP64
        unsigned char raw[88];
#else
        unsigned char raw[80];
#endif
    } u;
};

extern "C" {
extern IgiZoneRecord zones[98]; // RVA 0x343dac (_zones), stride 116 bytes; zones[3].u.listBox = 0x343f2c
extern int g_igiCapturedZone;   // RVA 0x343cf8 (_g_igiCapturedZone)

void __fastcall Slist_Destroy(Slist *listBox);             // RVA 0x34cb0
void __fastcall IgiZone_SetStatus(int zoneId, int status); // RVA 0x66ad0 (semantic alias for existing claim @provisional_Igizone_66ad0@8)
}

extern "C" void __fastcall Igidisp_CloseTextListBox() {
    Slist_Destroy(zones[3].u.listBox);
    zones[3].u.listBox = 0;
    IgiZone_SetStatus(3, 0);
    g_igiCapturedZone = 0;
}
