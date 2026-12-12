// GOG 2.1.0.46 DKREIGN.EXE: Tfendcnd.c parser callbacks.
// Profile vc42-squad, VC4.2 /Gy /MD /Gr /G5 /O2 /Oy-.
// Callback-specific condition kinds are unknown: names describe slot routing only.
// CriteriaNode slots are variant storage: these callbacks parse integer IDs into
// the shared childSlot/regionSlot words before any pointer resolution. The
// pinned compiler permits integer writes through these addresses.
#include "save_condition.h"
#include "tfparse.h"
extern "C" {
unsigned __fastcall Tfparse_ReadInteger(TextReader *, int *);
unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *, int *, int *);
unsigned __fastcall Tfparse_ExpectEmptyParens(TextReader *);

// RVA 0x9ab50; queue provenance: provisional_sub_9ab50.
unsigned __fastcall Tfendcnd_ParseRegionThenChild(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadIntegerPair(reader, (int *)&criteria->regionSlot, (int *)&criteria->childSlot);
}

// RVA 0x9ab60; queue provenance: provisional_sub_9ab60.
unsigned __fastcall Tfendcnd_ParseChildThenRegion(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadIntegerPair(reader, (int *)&criteria->childSlot, (int *)&criteria->regionSlot);
}

// RVA 0x9ab70; queue provenance: provisional_sub_9ab70.
unsigned __fastcall Tfendcnd_ParseRegionOperand(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->regionSlot);
}

// RVA 0x9ab80; queue provenance: provisional_sub_9ab80.
unsigned __fastcall Tfendcnd_ParseRegionOperandAlternate(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->regionSlot);
}

// RVA 0x9ab90; queue provenance: provisional_sub_9ab90.
unsigned __fastcall Tfendcnd_ParseRegionOperandAdditional(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->regionSlot);
}

// RVA 0x9aba0; queue provenance: provisional_sub_9aba0.
unsigned __fastcall Tfendcnd_ParseChildOperand(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->childSlot);
}

// RVA 0x9abb0; queue provenance: provisional_sub_9abb0.
unsigned __fastcall Tfendcnd_ParseChildOperandAlternate(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->childSlot);
}

// RVA 0x9acc0; queue provenance: provisional_sub_9acc0.
unsigned __fastcall Tfendcnd_ParseChildThenRegionAlternate(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadIntegerPair(reader, (int *)&criteria->childSlot, (int *)&criteria->regionSlot);
}

// RVA 0x9acd0; queue provenance: provisional_sub_9acd0.
unsigned __fastcall Tfendcnd_ParseRegionOperandExtended(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->regionSlot);
}

// RVA 0x9ace0; queue provenance: provisional_sub_9ace0.
unsigned __fastcall Tfendcnd_ParseChildOperandExtended(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->childSlot);
}

// RVA 0x9acf0; queue provenance: provisional_sub_9acf0.
unsigned __fastcall Tfendcnd_ParseRegionOperandFinal(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ReadInteger(reader, (int *)&criteria->regionSlot);
}

// RVA 0x9ad00; queue provenance: provisional_sub_9ad00.
unsigned __fastcall Tfendcnd_ParseEmptyOperands(TextReader *reader, CriteriaNode *criteria)
{
    return Tfparse_ExpectEmptyParens(reader);
}
}
