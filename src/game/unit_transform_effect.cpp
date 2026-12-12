// GOG 2.1.0.46 decoded engine RVA 0x6cdf0. Original names unknown.
// These are partial memory views, not established original class layouts.
struct TypeView {
    unsigned char unknown000[0xedc];
    void *field_edc;
    unsigned long unknownee0;
    int field_ee4;
};
struct PartView {
    unsigned char unknown000[0xb8];
    PartView *next;
};
struct UnitView {
    TypeView *type;
    unsigned char unknown004[0xc];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char owner;
    unsigned char unknown011[7];
    unsigned long flags;
    unsigned char unknown01c[0x110];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_1[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_12[8];
#endif
    int x;
    int y;
    unsigned char unknown134[0xe4];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_2[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_4[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_9[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_11[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix6_536[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_13[8];
#endif
    PartView *parts;
};
extern "C" {
extern char assertStartUnit[], assertStartFile[];
extern int g_viewTeam;
extern void *g_msgSfxVetAchieved;
UnitView *__fastcall provisional_ConvertUnit(UnitView *, void *, int);
void __fastcall Part_RestartDefaultAnim(PartView *);
void __fastcall Anim_Start(PartView *, int, int, int);
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall Effect_PlayAt(void *, int, int);
}
extern "C" void __fastcall provisional_sub_6cdf0(UnitView *unit)
{
    PartView *part;
    int value;
    TypeView *type = unit->type;
    UnitView *other = provisional_ConvertUnit(unit, type->field_edc, 1);
    if (other && other->type != type) {
        Part_RestartDefaultAnim(other->parts);
        value = other->type->field_ee4;
        if (!(unsigned long)other)
            Game_Assert(0xabf, assertStartFile, assertStartUnit);
        for (part = other->parts; part; part = part->next)
            Anim_Start(part, value, 0x10000, 2);
        other->flags |= 0x10;
        if (other->owner == g_viewTeam)
            Effect_PlayAt(g_msgSfxVetAchieved, other->x, other->y);
    }
}
