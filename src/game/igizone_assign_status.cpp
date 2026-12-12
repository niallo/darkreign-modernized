// GOG 2.1.0.46 DKREIGN.EXE [0x66a70,0x66ac6).
// Names and field interpretations provisional. Partial record view follows
// src/igizone_set_status.cpp and src/igizone_activate_mask.cpp.
struct ProvisionalZone {
    int firstId, secondId, unknown08;
    unsigned short bounds[4], value;
    unsigned char dirty, status;
    void (__fastcall *notify)(int);
#ifdef DR_PORT_LP64
    char unknown1c[104];
#else
    char unknown1c[88];
#endif
};
extern "C" {
extern ProvisionalZone zones[98];
extern char igiIndexCondition66a70[], igiIndexFile66a70[];
extern char igiStatusCondition66a70[], igiStatusFile66a70[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall IgiZone_SetVisible(int id, int status)
{
    if (!(id >= 0 && id < 98))
        Game_Assert(250, igiIndexFile66a70, igiIndexCondition66a70);
    if (!(status == 1 || status == 0))
        Game_Assert(251, igiStatusFile66a70, igiStatusCondition66a70);
    zones[id].status = (unsigned char)status;
}
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x66b80,0x66bb5).
// Provisional names. Partial record follows adjacent retail helpers and the
// already recovered zones owner; only status at +0x17 is read here.
extern "C" {
extern ProvisionalZone zones[98];
extern char provisional_condition_66b80[], provisional_file_66b80[];
void __fastcall Game_Assert(int, const char *, const char *);
unsigned char __fastcall provisional_Igizone_066b80(int zd)
{
    if (!(zd >= 0 && zd < 98))
        Game_Assert(300, provisional_file_66b80, provisional_condition_66b80);
    return zones[zd].status;
}
}
