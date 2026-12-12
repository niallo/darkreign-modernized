// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Span: [0x1ab250, 0x1ab356) (262 bytes) — UiToggleButton constructor.
//
// Identity and ABI evidence:
// - Four direct __thiscall callers (0xdff8f "BrushMode", 0xffe19 "ToggleIDs",
//   0x100438 "TogglePlayer", 0x15ab8f "ActiveNetPubPriv") pass receiver in ECX
//   and 15 stack dwords (ret 0x3c).
// - Calls base UiButtonBase constructor at RVA 0x1a92b0 (11 stack args,
//   including offText.data as initial caption) with EH unwind to base
//   destructor at RVA 0x14e110.
// - Default-constructs two EditorString members at +0x144 and +0x150 (unwind
//   via existing binding ??1EditorString@@QAE@XZ at RVA 0x1a0820), installs
//   primary/secondary vtables (RVAs 0x1b3778 and 0x1b3770), copy-assigns both
//   labels via EditorString::operator= at RVA 0x1a0380 (returning EditorString
//   by value with temporary cleanup via 0x1a0820), then stores valueTarget
//   (+0x138), onValue (+0x13c), offValue (+0x140), and initializes
//   *valueTarget = offValue.
// - Vtable slot +0x04 (RVA 0x1ab3a0) toggles *valueTarget between offValue
//   and onValue on message 0x12, confirming toggle-button semantics.
// - Class, base-class, and unobserved parameter names remain provisional.

extern "C" {
extern const void *g_uiToggleButtonPrimaryVtable[];   // RVA 0x1b3778 (.rdata)
extern const void *g_uiToggleButtonSecondaryVtable[]; // RVA 0x1b3770 (.rdata)
}

struct EditorString {
    char *data;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }
    ~EditorString(); // Existing binding: ??1EditorString@@QAE@XZ (RVA 0x1a0820)
    EditorString operator=(const EditorString &other); // RVA 0x1a0380
};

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

struct UiToggleButton : public UiButtonBase {
    int *valueTarget;      // +0x138
    int onValue;           // +0x13c
    int offValue;          // +0x140
    EditorString onLabel;  // +0x144..+0x14f
    EditorString offLabel; // +0x150..+0x15b

    UiToggleButton(const char *name,
                   void *callback,
                   const void *bounds,
                   const void *graphicA,
                   const void *graphicB,
                   const void *graphicC,
                   const void *graphicD,
                   const EditorString &onText,
                   const EditorString &offText,
                   const void *styleSpec,
                   void *owner,
                   int flags,
                   int *targetValue,
                   int activeValue,
                   int inactiveValue);
};

UiToggleButton::UiToggleButton(const char *name,
                               void *callback,
                               const void *bounds,
                               const void *graphicA,
                               const void *graphicB,
                               const void *graphicC,
                               const void *graphicD,
                               const EditorString &onText,
                               const EditorString &offText,
                               const void *styleSpec,
                               void *owner,
                               int flags,
                               int *targetValue,
                               int activeValue,
                               int inactiveValue)
    : UiButtonBase(name, callback, bounds, graphicA, graphicB, graphicC,
                   graphicD, offText.data, styleSpec, owner, flags)
{
    primaryVtable = g_uiToggleButtonPrimaryVtable;
    secondaryVtable = g_uiToggleButtonSecondaryVtable;
    onLabel = onText;
    offLabel = offText;
    onValue = activeValue;
    valueTarget = targetValue;
    offValue = inactiveValue;
    *valueTarget = offValue;
}
