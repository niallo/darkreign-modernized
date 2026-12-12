#ifndef DR_ME_RELATION_EDITOR_H
#define DR_ME_RELATION_EDITOR_H

// Canonical shared map/mission editor owner and control interfaces
// for GOG 2.1.0.46 DKREIGN.EXE (Me.cpp).
//
// Consolidates the shared declarations used by:
//   - src/me_relation_editor_refresh_controls.cpp (0xdac80)
//   - src/editor_refresh_dbd60.cpp                (0xdbd60)
//   - 0xdae70  @MeRelationEditor_ApplyTeamValue@4
//   - 0xfe810  ?SelectEndCondition@MeRelationEditor@@QAEHIII@Z
//   - 0x10d0b0 ?ResetValueControls@EditorValueControls@@QAEXXZ
//
// Verified retail methods:
//   0xdba70  ?RefreshSideLists@MeRelationEditor@@QAEXXZ
//   0xf4e00  ?SelectFile@MeRelationEditor@@QAEHPBD0PAUEditorString@@0@Z
//   0xfe200  ?Refresh@MeScriptControls@@QAEXHPAUEditorReference@@@Z
//   0xfe510  ?Refresh@MeAiControls@@QAEXHPAUEditorReference@@@Z
//   0x10d240 ?update@EditorPart324@@QAEXXZ (EditorValueControls refresh)

#include "editor_string.h"

struct EditorReference;
struct MeRelationEditor;

// Shared editor widget contract: virtual slot 15 (+0x3c) is Refresh().
struct MeControl {
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Refresh() = 0;
};

struct MeValuePanel {
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void SetValue(int value) = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Refresh() = 0;
};

struct MeFrame {
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Notify(int value) = 0;
};

// Embedded at MeRelationEditor + 0x324 (call sites 0xf3d17, 0xf68d3).
// Size 0x64 bytes (spans [0x324, 0x388) before MeAiControls).
struct EditorValueControls {
    unsigned char opaquePrefix[0x10];
    MeControl *firstControl;
    MeControl *secondControl;
    MeControl *thirdControl;
    MeControl *fourthControl;
    int firstSelection;
    int secondSelection;
    int thirdSelection;
    int fourthSelection;
    int firstDefault;
    int secondDefault;
    int thirdDefault;
    int firstPending;
    int secondPending;
    int thirdPending;
    unsigned char opaqueTail[0x1c];

    void ResetValueControls(); // RVA 0x10d0b0
};

// Embedded at MeRelationEditor + 0x388 (size 0x0c bytes).
// Verified in 0xfe510 and 0xfe810:
//   +0x04  EditorString *endCondition (accessed via [editor + 0x38c] in 0xfe810)
struct MeAiControls {
    void *opaqueHeader;
    EditorString *endCondition;
    unsigned int opaque08;

    void Refresh(int team, EditorReference *reference); // RVA 0xfe510
};

// Embedded at MeRelationEditor + 0x394 (size 0x14 bytes).
struct MeScriptControls {
    unsigned char opaque[0x14];

    void Refresh(int team, EditorReference *reference); // RVA 0xfe200
};

struct MeRelationEntry {
    int selection;
    MeControl *widget;
    unsigned char opaque[12];
};

struct MeRelationEditor {
    unsigned char opaquePrefix[4];
    MeFrame *frame;
    unsigned char opaqueBeforeReference[0x58 - 8];
    EditorReference *reference;
    unsigned char opaqueBeforeFlags[0x288 - 0x5c];
    unsigned int flags;
    unsigned char opaqueBeforeValueControls[0x324 - 0x28c];
    EditorValueControls valueControls;
    MeAiControls aiControls;
    MeScriptControls scriptControls;
    int team;
    int side;
    unsigned int opaqueBeforeSideWidget;
    MeControl *sideWidget;
    unsigned char opaqueBeforeRelations[0x40c - 0x3b8];
    MeRelationEntry relations[8];
    unsigned char opaqueBeforeValuePanel[0x4cc - 0x4ac];
    MeValuePanel *valuePanel;

    void RefreshControls();  // RVA 0xdac80
    void RefreshSideLists(); // RVA 0xdba70
    int SelectFile(
        const char *dialog,
        const char *title,
        EditorString *selection,
        const char *pattern
    ); // RVA 0xf4e00
    int SelectEndCondition(unsigned int a, unsigned int b, unsigned int c); // RVA 0xfe810
};

#endif
