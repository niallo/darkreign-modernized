#include <cstdint>
#include <cstring>

extern "C" {
extern unsigned int g_monochromeOffset;
extern unsigned int g_monochromeColumnBytes;
extern unsigned int g_monochromeRow;
}

namespace {
constexpr unsigned int kMonoCols = 80;
constexpr unsigned int kMonoRows = 25;
constexpr unsigned int kMonoRowBytes = kMonoCols * 2;
constexpr uint16_t kBlankCell = 0x0720;

uint16_t g_monoShadowScreen[kMonoRows * kMonoCols];
}

extern "C" void Monochrome_Scroll(void) {
    unsigned int startCell = g_monochromeOffset / 2;
    if (startCell < (kMonoRows - 1) * kMonoCols) {
        unsigned int count = (kMonoRows - 1) * kMonoCols;
        if (startCell + kMonoCols + count > kMonoRows * kMonoCols) {
            count = (kMonoRows * kMonoCols) - (startCell + kMonoCols);
        }
        std::memmove(
            &g_monoShadowScreen[startCell],
            &g_monoShadowScreen[startCell + kMonoCols],
            count * sizeof(uint16_t));
    }
    for (unsigned int c = 0; c < kMonoCols; ++c) {
        g_monoShadowScreen[(kMonoRows - 1) * kMonoCols + c] = kBlankCell;
    }
}

extern "C" void Monochrome_Clear(void) {
    for (unsigned int i = 0; i < kMonoRows * kMonoCols; ++i) {
        g_monoShadowScreen[i] = kBlankCell;
    }
    g_monochromeColumnBytes = g_monochromeOffset % kMonoRowBytes;
    g_monochromeRow = g_monochromeOffset / kMonoRowBytes;
}

extern "C" void Monochrome_Newline(void) {
    g_monochromeRow++;
    if (g_monochromeRow >= kMonoRows) {
        Monochrome_Scroll();
        g_monochromeRow--;
    }
    g_monochromeColumnBytes = 0;
}

extern "C" void Monochrome_SetOffset(unsigned int offset) {
    g_monochromeOffset = offset;
}

extern "C" void Monochrome_Write(const char *text) {
    if (!text) return;
    while (*text) {
        unsigned char ch = static_cast<unsigned char>(*text++);
        if (ch == '\n') {
            Monochrome_Newline();
            continue;
        }
        if (g_monochromeRow < kMonoRows && g_monochromeColumnBytes < kMonoCols) {
            g_monoShadowScreen[g_monochromeRow * kMonoCols + g_monochromeColumnBytes] =
                static_cast<uint16_t>(0x0700u | ch);
        }
        g_monochromeColumnBytes++;
        if (g_monochromeColumnBytes >= kMonoCols) {
            Monochrome_Newline();
        }
    }
}
