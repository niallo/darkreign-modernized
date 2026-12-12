#ifndef DARKREIGN_MULTIMENU_SCREEN_MANAGER_H
#define DARKREIGN_MULTIMENU_SCREEN_MANAGER_H

/* Shared MultiMenuScreenManager layout promoted from GOG 2.1.0.46 DKREIGN.EXE
 * MultiMenu anchors:
 *   - MultiMenuMain_HandleActiveNet (RVA 0x16f070, src/multimenu_main_handle_active_net.cpp)
 *   - MultiMenuModem_HandleBack     (RVA 0x16b540, src/multimenu_modem_handle_back.cpp)
 *   - MultiMenu_ModemSessionCallback (RVA 0x16b7b0, pending review)
 *   - @MultiMenu_DefaultIdle@0       (RVA 0x16ed00, pending review)
 *
 * Vtable slots:
 *   +0x6c: activateScreen(void *screen)
 *   +0x70: deactivateScreen(void *screen)
 *   +0x78: redraw()
 *
 * Data fields:
 *   +0x144: void *idleCallback
 */
struct MultiMenuScreenManager {
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0c();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1c();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2c();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3c();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4c();
    virtual void vslot50();
    virtual void vslot54();
    virtual void vslot58();
    virtual void vslot5c();
    virtual void vslot60();
    virtual void vslot64();
    virtual void vslot68();
    virtual void activateScreen(void *screen);   /* vtable +0x6c */
    virtual void deactivateScreen(void *screen); /* vtable +0x70 */
    virtual void vslot74();
    virtual void redraw();                       /* vtable +0x78 */

    unsigned char pad04[0x140];
    void *idleCallback;                          /* +0x144 */
};

#endif /* DARKREIGN_MULTIMENU_SCREEN_MANAGER_H */
