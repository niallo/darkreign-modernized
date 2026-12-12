// Reconstruction of TIEdit::TIEdit(const char *, void *, const void *,
// const EditLayout *, int, int, int, int, int, EditStyle *) at RVA 0x1ae6a0
// (GOG 2.1.0.46 DKREIGN.EXE, IfTactics/TiEdit.cpp, 268 B body + 18 B EH
// unwind/cleanup tail = 286 B [0x1ae6a0, 0x1ae7be)).

#include "tiedit.h"

TIEdit::TIEdit(const char *name, void *owner, const void *bounds,
               const EditLayout *layout, int align, int flags, int a, int b,
               int maxLength, EditStyle *appearance)
    : EditBase(name, owner, bounds, flags, a, b)
{
    primary = editPrimaryTable;
    memberTable = pointDispatch;
    secondary = editSecondaryTable;
    inset = layout->inset;
    vertical = layout->vertical;
    justification = align;
    style = appearance;
    option = maxLength;
    switch (align) {
    case 0:
        position = inset;
        break;
    case 1:
        position = width / 2 - Font_MeasureText(text, style->font) / 2;
        break;
    case 2:
        position = width - Font_MeasureText(text, style->font) - inset;
        break;
    default:
        g_reportFile = retail_source_path_00213100;
        g_reportLine = 101;
        Game_Report(1, invalidJustification);
    }
}
