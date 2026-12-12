extern "C" int __fastcall OverlayType_FindIndex(const char *name);

extern "C" int __fastcall Types_FindOverlay(const char *name) {
    return OverlayType_FindIndex(name);
}
