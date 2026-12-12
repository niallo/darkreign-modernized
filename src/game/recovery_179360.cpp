#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x179360..0x17946c.
// Queue provenance: provisional_sub_179360. Semantic name inferred from effects.
// Fastcall: scenario name in ECX, section index in EDX, three stack arguments.
extern "C" {
void __fastcall Shell_ReadBriefing(const char *scenarioBaseName);
void __fastcall Shell_PopulateTextBox(const char *text, void *textBox, int fontIndex, int maxWidth);
char *__fastcall Shell_WrapBriefingLine(char *outLine, char *text, int fontIndex, int maxWidth, int maxLength);
int __fastcall Redwin_SendMessage(void *control, unsigned short message, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
extern char g_briefingText[];
extern int g_singleByteText;
extern int g_hasExpansionCd;
}

static inline char *Shell_FindBriefingSection(unsigned char marker) {
    char *cursor = g_briefingText;
    unsigned char ch;
    do {
        ch = (unsigned char)*cursor++;
        if (!g_singleByteText && ch > 0x7f && (ch < 0xa0 || ch > 0xdf))
            ++cursor;
        if (ch == '\\') {
            ch = (unsigned char)*cursor++;
            if (ch == marker)
                return cursor;
        }
    } while (ch);
    return 0;
}

extern "C" void __fastcall Shell_LoadBriefingSection(
    const char *scenarioBaseName, int sectionIndex, void *textBox, int fontIndex, int maxWidth) {
    char line[256];
    if (!g_singleByteText && !g_hasExpansionCd) {
        unsigned char marker = (unsigned char)(sectionIndex + '0');
        Shell_ReadBriefing(scenarioBaseName);
        char *text = Shell_FindBriefingSection(marker);
        if (!text) text = g_briefingText;
        Shell_PopulateTextBox(text, textBox, fontIndex, maxWidth);
    } else {
        unsigned char marker = (unsigned char)(sectionIndex + '0');
        Shell_ReadBriefing(scenarioBaseName);
        char *text = Shell_FindBriefingSection(marker);
        if (!text) text = g_briefingText;
        if (text) {
            for (;;) {
                line[0] = 0;
                text = Shell_WrapBriefingLine(line, text, 0, maxWidth, 255);
                if (!text || line[0] == 1) break;
                Redwin_SendMessage(textBox, 0x60, (dr_iptr)line, 0, 0, 0);
            }
        }
    }
}
