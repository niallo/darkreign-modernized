// Target: GOG 2.1.0.46 DKREIGN.EXE
// Span: [0x1aa040, 0x1aa0d5) (149 B body; formerly provisional_sub_1aa040)
// UiHoldButton constructor (provisional class name).
//
// Identity and ABI evidence:
// - Direct __thiscall callers at 0xe1799 ("AltInc") and 0xe1ab7 pass receiver
//   in ECX and 10 stack dwords (ret 0x28).
// - Calls base UiButtonBase constructor at RVA 0x1a92b0 (11 stack args,
//   passing 0 for caption, styleSpec, owner, and flags) with VC4.2 EH unwind
//   to base destructor ??1UiButtonBase@@QAE@XZ at RVA 0x14e110.
// - Installs primary/secondary vtables at RVAs 0x1b36e8 (+0x00) and 0x1b36e0
//   (+0x10), then stores valueTarget (+0x138), pressValue (+0x13c), and
//   releaseValue (+0x140).
// - Primary vtable slot +0x04 (RVA 0x1aa0f0) sets *valueTarget = pressValue
//   on message 0x11 and *valueTarget = releaseValue on message 0x12.

extern "C" {
extern const void *g_uiHoldButtonPrimaryVtable[];   // RVA 0x1b36e8 (.rdata)
extern const void *g_uiHoldButtonSecondaryVtable[]; // RVA 0x1b36e0 (.rdata)
}

struct UiButtonBase {
    const void **primaryVtable;     // +0x00
    unsigned int basePrefix04[3];   // +0x04..+0x0f
    const void **secondaryVtable;   // +0x10
    unsigned int baseFields14[73];  // +0x14..+0x137

    UiButtonBase(const char *name,
                 void *callback,
                 const void *bounds,
                 const void *graphicA,
                 const void *graphicB,
                 const void *graphicC,
                 const void *graphicD,
                 const char *caption,
                 const void *styleSpec,
                 void *owner,
                 int flags); // RVA 0x1a92b0
    ~UiButtonBase();         // RVA 0x14e110
};

struct UiHoldButton : public UiButtonBase {
    int *valueTarget; // +0x138
    int pressValue;   // +0x13c
    int releaseValue; // +0x140

    UiHoldButton(const char *name,
                 void *callback,
                 const void *bounds,
                 const void *graphicA,
                 const void *graphicB,
                 const void *graphicC,
                 const void *graphicD,
                 int *targetValue,
                 int onPressValue,
                 int onReleaseValue);
};

UiHoldButton::UiHoldButton(const char *name,
                           void *callback,
                           const void *bounds,
                           const void *graphicA,
                           const void *graphicB,
                           const void *graphicC,
                           const void *graphicD,
                           int *targetValue,
                           int onPressValue,
                           int onReleaseValue)
    : UiButtonBase(name, callback, bounds, graphicA, graphicB, graphicC,
                   graphicD, 0, 0, 0, 0)
{
    primaryVtable = g_uiHoldButtonPrimaryVtable;
    secondaryVtable = g_uiHoldButtonSecondaryVtable;
    valueTarget = targetValue;
    pressValue = onPressValue;
    releaseValue = onReleaseValue;
}
