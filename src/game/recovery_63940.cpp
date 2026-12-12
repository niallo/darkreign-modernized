// Retail RVA: 0x63940 (19 B, [0x63940, 0x63953))
// Profile: vc42-squad
// Binding: @Gamemsg_Play@4

extern "C" {
int __fastcall Gamemsg_Dispatch(void *msg, int flags, int x, int y);

int __fastcall Gamemsg_Play(void *msg) {
    if (msg != 0) {
        return Gamemsg_Dispatch(msg, 0, -1, -1);
    }
    return 0;
}
}
