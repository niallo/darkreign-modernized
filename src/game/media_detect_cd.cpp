// The launcher selects the installed asset set before starting the game.
extern "C" {
extern int g_expansionInstalled;
char g_originalDiscVolume[] = "Dkreign";
char g_expansionDiscVolume[] = "Shadowhand";

int __fastcall Media_DetectCd() {
    return g_expansionInstalled ? 2 : 1;
}
}
