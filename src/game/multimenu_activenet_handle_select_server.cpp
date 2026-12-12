/* GOG 2.1.0.46 DKREIGN.EXE RVA 0x178070..0x178145 (213 bytes).
 * Queue provenance: provisional_sub_178070. Semantic name is reconstructed.
 * ActiveNet server-selection button callback: resolves the selected server
 * list item from g_multiMenuActiveNetWindow, persists it via Tactics, shuts
 * down and re-initializes ActiveNet, and switches from the ActiveNet lobby
 * screen to the ActiveNet screen (or shows an error if no server is selected).
 */
#include <string.h>
#include "retail_strings.h"

#pragma intrinsic(strcpy)

struct ActiveNetServerListItem {
    void *prev;
    ActiveNetServerListItem *next;
    unsigned char pad08[0xb4];
    char serverName[1];
};

struct MultiMenuActiveNetWindow {
    unsigned char pad00[0x50];
    int selectedIndex;
    unsigned char pad54[0x40];
    ActiveNetServerListItem *itemsHead;
};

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
};

extern "C" {
MultiMenuActiveNetWindow *g_multiMenuActiveNetWindow = {}; /* RVA 0x30fbac */
extern MultiMenuScreenManager *g_mmScreenManager;            /* RVA 0x30f44c */
extern void *g_mmActiveNetScreen;                            /* RVA 0x30f688 */
extern void *g_mmActiveNetLobbyScreen;                       /* RVA 0x30fba8 */
extern unsigned char g_mmMessageContext;                     /* RVA 0x30f448 */
extern int g_tacticsActiveNetScan;                           /* RVA 0x34f33c */
extern char g_tacticsActiveNetServer[];                      /* RVA 0x34f2f9 */
extern const char g_mmActiveNetNoServerDetail[];             /* RVA 0x20bf80 */
extern const char g_mmActiveNetNoServerKey[];                /* RVA 0x20bf9c */

void __fastcall Tactics_WriteActiveNetServer(const char *serverName); /* RVA 0x46860 */
void __fastcall Tactics_DisableActiveNetScan(void);                   /* RVA 0x46880 */
void __fastcall ActiveNet_Shutdown(void);                             /* RVA 0x15c5c0 */
int __fastcall MultiMenu_InitActiveNet(int mode);                     /* RVA 0x15c190 */
void __fastcall NetServer_Done(void);                                 /* RVA 0x195820 */
void __cdecl MultiMenu_ShowMessage(void *context, const char *key, const char *detail); /* RVA 0x120460 */
}

extern "C" int __fastcall MultiMenuActiveNet_HandleSelectServer(void *receiver, int eventCode, void *eventPayload) {
    (void)receiver;
    (void)eventPayload;
    if (eventCode == 18) {
        int selectedIndex = g_multiMenuActiveNetWindow->selectedIndex;
        ActiveNetServerListItem *item = g_multiMenuActiveNetWindow->itemsHead;
        while (item != 0 && selectedIndex != 0) {
            item = item->next;
            selectedIndex--;
        }
        if (item != 0) {
            char *serverName = item->serverName;
            Tactics_WriteActiveNetServer(serverName);
            Tactics_DisableActiveNetScan();
            g_tacticsActiveNetScan = 0;
            ActiveNet_Shutdown();
            strcpy(g_tacticsActiveNetServer, serverName);
            if (MultiMenu_InitActiveNet(0) == 1) {
                NetServer_Done();
                g_mmScreenManager->deactivateScreen(g_mmActiveNetLobbyScreen);
                g_mmScreenManager->activateScreen(g_mmActiveNetScreen);
                return 0;
            }
        } else {
            MultiMenu_ShowMessage(
                &g_mmMessageContext,
                DR_STR(g_mmActiveNetNoServerKey, "ASvrNoServer"),
                DR_STR(g_mmActiveNetNoServerDetail, "No server has been selected"));
        }
    }
    return 0;
}
