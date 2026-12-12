// Retail RVA: 0x18b6c0 (34 B), profile: vc42-squad
// Legacy binding: @sub_18b6c0@0 -> @Anim_RegisterWindowHandler@0

extern "C" {
void* __fastcall Sound_GetDriver();
__declspec(dllimport) int __stdcall SmackSoundUseDriver(void* driver);
void __fastcall Anim_WindowHandler();
void __fastcall Redwin_RegisterControlClass(unsigned int tag, void (__fastcall *handler)(), int priority);

void __fastcall Anim_RegisterWindowHandler() {
    void* driver = Sound_GetDriver();
    if (driver) {
        SmackSoundUseDriver(driver);
    }
    Redwin_RegisterControlClass(0x414E494D, Anim_WindowHandler, 2);
}
}
