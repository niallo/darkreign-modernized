#include "win32_shims/windows.h"
#include "win32_shims/mmsystem.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

extern "C" {
extern unsigned char g_reportInitialized;
extern CRITICAL_SECTION g_reportCriticalSection;
extern volatile unsigned g_reportCategoryMask;
extern const char *g_reportFile;
extern int g_reportLine;
extern unsigned g_reportOptions;
extern const char *g_reportCategories[16];
extern DWORD g_reportStartTick;
extern unsigned char g_reportMonochrome;
extern int g_reportMonochromeColumns;
extern unsigned char g_reportToFile;
extern char g_reportPath[MAX_PATH];
extern char g_reportBuffer[1024];

void __cdecl Monochrome_Write(const char *text);

void __cdecl Game_Report(unsigned category, char *format, ...) {
    if (!g_reportInitialized)
        return;

    if (!(category & g_reportCategoryMask)) {
        g_reportFile = 0;
        return;
    }

    EnterCriticalSection(&g_reportCriticalSection);

    char *out = g_reportBuffer;
    g_reportBuffer[0] = '\0';

    for (int i = 0, bit = 1; i < 20; ++i, bit += bit) {
        if (category & bit) {
            if (g_reportOptions & 1) {
                *out++ = g_reportCategories[i][0];
                *out++ = ' ';
                *out = '\0';
            }
            if (g_reportOptions & 2) {
                sprintf(out, "%-5s ", g_reportCategories[i] + 1);
                out += 6;
            }
            break;
        }
    }

    if (out == g_reportBuffer) {
        if (g_reportOptions & 1)
            strcat(out, "- ");
        if (g_reportOptions & 2)
            strcat(out, "      ");
        out += strlen(out);
    }

    int pad = 0;
    if (format[0] == '[') {
        const char *close = strchr(format + 1, ']');
        if (close) {
            char tag[64];
            size_t tlen = static_cast<size_t>(close - (format + 1));
            if (tlen >= sizeof(tag)) tlen = sizeof(tag) - 1;
            memcpy(tag, format + 1, tlen);
            tag[tlen] = '\0';
            if (!strchr(tag, '%')) {
                char *dot = strchr(tag, '.');
                if (dot) *dot = '\0';
                if (g_reportOptions & 4) {
                    sprintf(out, "%-8s", tag);
                    out += strlen(out);
                }
                format = const_cast<char *>(close + 1);
            } else {
                pad = 8;
            }
        }
    } else {
        pad = 8;
    }

    if (g_reportOptions & 4) {
        if (pad == 8 && g_reportFile) {
            const char *base = g_reportFile;
            const char *sep = strrchr(base, '\\');
            if (!sep) sep = strrchr(base, '/');
            if (!sep) sep = strrchr(base, ':');
            if (sep) base = sep + 1;
            char modName[16];
            size_t mlen = 0;
            while (base[mlen] && base[mlen] != '.' && mlen < 8) {
                modName[mlen] = base[mlen];
                ++mlen;
            }
            modName[mlen] = '\0';
            sprintf(out, "%-8s", modName);
            out += strlen(out);
            pad -= 8;
        }
    } else {
        pad = 0;
    }

    if (g_reportOptions & 8) {
        if (g_reportFile)
            sprintf(out, "%4d", g_reportLine);
        else
            strcat(out, "    ");
        out += strlen(out);
    }

    while (format[0] == ' ')
        ++format;

    while (pad--)
        *out++ = ' ';

    *(unsigned char *)out++ = (g_reportOptions & 0x20) ? 0xb3 : '|';
    *out = '\0';

    if (g_reportOptions & 0x10) {
        char timeBuf[12];
        sprintf(timeBuf, "%8d%c", timeGetTime() - g_reportStartTick,
                (g_reportOptions & 0x20) ? 0xb3 : '|');
        strcat(g_reportBuffer, timeBuf);
        out += 9;
    }

    va_list args;
    va_start(args, format);
    vsprintf(out, format, args);

    int len = static_cast<int>(strlen(g_reportBuffer));
    if (len == 0)
        len = 1;
    if (g_reportBuffer[len - 1] != '\n')
        strcat(g_reportBuffer, "\n");

    if (g_reportMonochrome) {
        char savedNext, savedCh;
        if (g_reportMonochromeColumns) {
            savedCh = g_reportBuffer[g_reportMonochromeColumns];
            savedNext = g_reportBuffer[g_reportMonochromeColumns + 1];
            g_reportBuffer[g_reportMonochromeColumns] = '\0';
        }
        int mlen = static_cast<int>(strlen(g_reportBuffer));
        if (mlen == 0)
            mlen = 1;
        if (g_reportBuffer[mlen - 1] != '\n')
            strcat(g_reportBuffer, "\n");
        Monochrome_Write(g_reportBuffer);
        if (g_reportMonochromeColumns) {
            g_reportBuffer[g_reportMonochromeColumns] = savedCh;
            g_reportBuffer[g_reportMonochromeColumns + 1] = savedNext;
        }
    }

    if (g_reportToFile && !(category & 0x2000)) {
        FILE *fp = fopen(g_reportPath, "a+");
        if (!fp) {
            LeaveCriticalSection(&g_reportCriticalSection);
            return;
        }
        setvbuf(fp, 0, _IONBF, 0);
        fprintf(fp, "%s", g_reportBuffer);
        fclose(fp);
    }

    g_reportFile = 0;
    LeaveCriticalSection(&g_reportCriticalSection);
}
}
