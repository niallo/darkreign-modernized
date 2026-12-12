// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Span: [0x1a9ef0, 0x1a9f85) (149 B body; [0x1a9ef0, 0x1a9f97) = 167 B
// including the 18 B VC4.2 EH unwind tail) — UiStepButton constructor
// (queue symbol: provisional_sub_1a9ef0).
//
// Identity and ABI evidence:
// - Eight direct __thiscall callers (0xe05ca "ZoomInc", 0xe08f3, 0xe0d5c,
//   0xe1074, 0x114c0d "ZoomInc", 0x114f11, 0x11534c, 0x115643) pass receiver
//   in ECX and 10 stack dwords (ret 0x28).
// - Calls base UiButtonBase constructor at RVA 0x1a92b0 (11 stack args,
//   passing 0 for caption, styleSpec, owner, and flags) with EH unwind to
//   base destructor ??1UiButtonBase@@QAE@XZ at RVA 0x14e110.
// - Installs primary/secondary vtables at RVAs 0x1b36a0 (+0x00) and 0x1b3698
//   (+0x10), then stores valueTarget (+0x138), limitValue (+0x13c), and
//   stepDelta (+0x140).
// - Primary vtable slot +0x04 (RVA 0x1a9fa0) handles message 0x11 by adding
//   stepDelta to *valueTarget, clamping against limitValue (upper bound when
//   stepDelta > 0, lower bound when stepDelta <= 0), and notifying with
//   message 0x0c when the value changes, confirming bounded step-button
//   semantics.
// - Class, base-class, and unobserved parameter names remain provisional.

extern "C" {
extern const void *g_uiStepButtonPrimaryVtable[];   // RVA 0x1b36a0 (.rdata)
extern const void *g_uiStepButtonSecondaryVtable[]; // RVA 0x1b3698 (.rdata)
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

struct UiStepButton : public UiButtonBase {
    int *valueTarget; // +0x138
    int limitValue;   // +0x13c
    int stepDelta;    // +0x140

    UiStepButton(const char *name,
                 void *callback,
                 const void *bounds,
                 const void *graphicA,
                 const void *graphicB,
                 const void *graphicC,
                 const void *graphicD,
                 int *targetValue,
                 int delta,
                 int limit);
};

UiStepButton::UiStepButton(const char *name,
                           void *callback,
                           const void *bounds,
                           const void *graphicA,
                           const void *graphicB,
                           const void *graphicC,
                           const void *graphicD,
                           int *targetValue,
                           int delta,
                           int limit)
    : UiButtonBase(name, callback, bounds, graphicA, graphicB, graphicC,
                   graphicD, 0, 0, 0, 0)
{
    primaryVtable = g_uiStepButtonPrimaryVtable;
    secondaryVtable = g_uiStepButtonSecondaryVtable;
    valueTarget = targetValue;
    limitValue = limit;
    stepDelta = delta;
}
