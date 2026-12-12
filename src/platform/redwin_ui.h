#pragma once

extern "C" {
// Native Dark Reign Shell / RedWin UI toolkit
void __fastcall provisional_shell_c_routine_at_0x186480(void); // Shell_InitializeResources
void __fastcall Shell_ShutdownResources(void);
void __fastcall Redwin_RestorePalette(void);
int __fastcall Shell_BaseWindowProc(void *window, dr_uptr msg, dr_iptr p1, dr_iptr p2, dr_iptr p3,
                                    dr_iptr p4);
int __fastcall Redwin_SendMessage(void *control, dr_uptr msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
void *__fastcall RedWin_CreateControl(dr_uptr classTag, void *parent, int style, int x, int y, int width,
                                      int height, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
int __fastcall Redwin_RunModalLoop(void *rootControl);
}

namespace redwin {
struct DrShellDialogWindow {
    unsigned char pad00[0x88];
    int modalResult;
};

constexpr unsigned long DR_RW_MSG_CREATE = 0x01;
constexpr unsigned long DR_RW_MSG_DESTROY = 0x02;
constexpr unsigned long DR_RW_MSG_KEYPRESS = 0x2c;
constexpr unsigned long DR_RW_MSG_COMMAND = 0x30;
constexpr unsigned long DR_RW_MSG_SBOX_ADD = 0x60;
constexpr unsigned long DR_RW_MSG_SBOX_CLR = 0x61;
constexpr unsigned long DR_RW_MSG_SET_TEXT = 0x70;
constexpr unsigned long DR_RW_MSG_IDLE = 0x80000003UL;

constexpr unsigned long DR_RW_TAG_DIAL = 0x4449414cUL; // 'DIAL'
constexpr unsigned long DR_RW_TAG_BTTN = 0x4254544eUL; // 'BTTN'
constexpr unsigned long DR_RW_TAG_TEXT = 0x54455854UL; // 'TEXT'
constexpr unsigned long DR_RW_TAG_SBOX = 0x53424f58UL; // 'SBOX'

inline void *createNativeText(void *parent, int x, int y, int w, int h, const char *text, int style = 0xa3,
                              int font = 2) {
    return RedWin_CreateControl(DR_RW_TAG_TEXT, parent, style, x, y, w, h, reinterpret_cast<dr_iptr>(text),
                                font, font, font);
}

inline void *createNativeButton(void *parent, int x, int y, int w, int h, int controlId, const char *label,
                                void **outTextCtrl = nullptr, int style = 0xa3, int normalFont = 2,
                                int hoverFont = 3, int pressedFont = 4) {
    void *btn = RedWin_CreateControl(DR_RW_TAG_BTTN, parent, 0, x, y, w, h, controlId, 0, 0, 0);
    if (btn) {
        void *txt =
            RedWin_CreateControl(DR_RW_TAG_TEXT, btn, style, 0, 0, w, h, reinterpret_cast<dr_iptr>(label),
                                 normalFont, hoverFont, pressedFont);
        if (outTextCtrl) *outTextCtrl = txt;
    }
    return btn;
}

inline void setNativeText(void *ctrl, const char *text) {
    if (ctrl && text) {
        Redwin_SendMessage(ctrl, DR_RW_MSG_SET_TEXT, reinterpret_cast<dr_iptr>(text), -1, -1, -1);
    }
}

inline void setNativeTextWithFonts(void *ctrl, const char *text, int normalFont, int hoverFont,
                                   int pressedFont) {
    if (ctrl && text) {
        Redwin_SendMessage(ctrl, DR_RW_MSG_SET_TEXT, reinterpret_cast<dr_iptr>(text), normalFont, hoverFont,
                           pressedFont);
    }
}

} // namespace redwin
