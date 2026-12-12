// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xc0360, 0xc03c1) (97 bytes).
// Queue provenance: sub_c0360 (lane DRAIN-fdfbeffc-c0360).
// Teardown counterpart to IgiEvnt_InitListBoxes (RVA 0xbf3c0), called from
// IGI session shutdown (RVA 0x16db1).
//
// Destroys the IGI scrollable list boxes in reverse creation order:
//   - g_igiChatTargetListBox (when !g_singleByteText)
//   - g_igiCommListBox
//   - g_igiSaveListBox
//   - g_igiTrailListBox
//   - g_igiBuildListBoxes[3..0]

struct Slist;

extern "C" {
extern int g_singleByteText;                // RVA 0x32bfe0 (_g_singleByteText)
extern Slist *g_igiChatTargetListBox;       // RVA 0x343fa0 (_g_igiChatTargetListBox)
extern Slist *g_igiCommListBox;             // RVA 0x347608 (_g_igiCommListBox)
extern Slist *g_igiSaveListBox;             // RVA 0x3474fc (_g_igiSaveListBox)
Slist *g_igiTrailListBox = {};            // RVA 0x34716c (_g_igiTrailListBox)
extern Slist *g_igiBuildListBoxes[4];       // RVA 0x34714c (_g_igiBuildListBoxes)

void __fastcall Slist_Destroy(Slist *list); // RVA 0x34cb0 (@Slist_Destroy@4)
}

extern "C" void __fastcall IgiEvnt_DestroyListBoxes(void)
{
    if (!g_singleByteText) {
        Slist_Destroy(g_igiChatTargetListBox);
    }
    Slist_Destroy(g_igiCommListBox);
    Slist_Destroy(g_igiSaveListBox);
    Slist_Destroy(g_igiTrailListBox);
    Slist_Destroy(g_igiBuildListBoxes[3]);
    Slist_Destroy(g_igiBuildListBoxes[2]);
    Slist_Destroy(g_igiBuildListBoxes[1]);
    Slist_Destroy(g_igiBuildListBoxes[0]);
}
