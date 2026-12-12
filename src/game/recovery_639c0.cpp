// Retail RVA 0x639c0 (29 B), symbol @Effect_PlayAt@12.
// Dispatches a game message effect at (x, y) when the message pointer is non-null.

extern "C" {

int __fastcall Gamemsg_Dispatch(void *msg, int flags, int x, int y);

int __fastcall Effect_PlayAt(void *msg, int x, int y)
{
    if (msg != 0) {
        return Gamemsg_Dispatch(msg, 0, x, y);
    }
    return 0;
}

}
