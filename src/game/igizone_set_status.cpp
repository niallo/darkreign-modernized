// GOG 2.1.0.46 DKREIGN.EXE RVA [0x66ad0,0x66b7c).
// All routine/field names are provisional. Partial record layout follows
// retail accesses and the independently recovered zones owner (stride 116).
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
extern char provisional_index_condition[], provisional_index_file[];
extern char provisional_status_condition[], provisional_status_file[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall IgiZone_SetStatus(int id, int status)
{
    if (!(id >= 0 && id < 98))
        Game_Assert(264, provisional_index_file, provisional_index_condition);
    if (!(status == 1 || status == 0))
        Game_Assert(265, provisional_status_file, provisional_status_condition);
    for (unsigned short i = 0; i < 98; ++i) {
        ProvisionalZone *zone = &zones[i];
        if (zone->firstId == id ||
            (zone->secondId == id && zone->status != (unsigned char)status)) {
            if (zone->notify)
                zone->notify(status == 1 ? 3 : 4);
            zone->status = (unsigned char)status;
            zone->dirty = 1;
        }
    }
}
}
