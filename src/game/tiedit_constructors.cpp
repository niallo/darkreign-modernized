// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "game_report.h"

extern "C" {
extern const char retail_source_path_00213100[];
extern const char invalidJustification[];
extern const void *editPrimaryTable[], *editSecondaryTable[], *pointDispatch[];
int __fastcall Font_MeasureText(const unsigned char *, int);
}


// Partial TIEdit storage recovered from GOG 2.1.0.46 constructor accesses.
// Constructor parameter spellings and unobserved fields remain provisional.
struct EditBase {
    EditBase(int, int, int, int, int, int, int);
    EditBase(void *, void *, void *, void *, unsigned, int, int);
    ~EditBase();
    const void **primary;
    int unknown04[3];
    const void **secondary;
    int unknown14[2];
    int width;
    int unknown20[12];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[32];
#endif
    const unsigned char *text;
    int unknown54[5];
};
struct EditMetrics { int unknown, inset, vertical; };
struct EditLayout { const void *table; int inset, vertical; };
struct EditStyle { int unknown[2], font; };
struct TIEdit : EditBase {
    EditStyle *style;
    const void **memberTable;
    int inset, vertical, position, option, unknown80, justification;
    TIEdit(int, int, int, const EditMetrics *, int, int, int, int, int, int, EditStyle *);
    TIEdit(void *, void *, void *, const EditLayout *, int, void *, unsigned, int, int, int, EditStyle *);
};

TIEdit::TIEdit(int a, int b, int c, const EditMetrics *metrics, int align,
               int d, int e, int f, int g, int opt, EditStyle *appearance)
    : EditBase(a, b, c, d, e, f, g)
{
    primary = editPrimaryTable;
    memberTable = pointDispatch;
    secondary = editSecondaryTable;
    inset = metrics->inset;
    vertical = metrics->vertical;
    justification = align;
    style = appearance;
    option = opt;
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

TIEdit::TIEdit(void *owner, void *callback, void *bounds, const EditLayout *layout,
               int align, void *appearance, unsigned flags, int a, int b,
               int maxLength, EditStyle *settings)
    : EditBase(owner, callback, bounds, appearance, flags, a, b)
{
    primary = editPrimaryTable;
    memberTable = pointDispatch;
    secondary = editSecondaryTable;
    inset = layout->inset;
    vertical = layout->vertical;
    style = settings;
    justification = align;
    option = maxLength;
    switch (justification) {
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
