#include "graph_draw.h"
#include "team_data.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);
__declspec(dllimport) unsigned int __stdcall AIL_ms_count();

unsigned int __fastcall provisional_sub_71b40();
unsigned long __fastcall Debug_GetTrackedPayloadBytes();
int __fastcall Sound_GetCdTrack();
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                                      int flag, const unsigned char *remap,
                                      const GraphClipRect *clip, GraphBitmap *bitmap);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
                                     GraphDirtyGrid *dirty, int x, int y, int width,
                                     int height, int color);

extern GraphClipRect *g_graphWorldClip;
extern unsigned char g_paletteRemaps[];
extern unsigned int g_soundCdDeadline;

extern unsigned char igidisp_debugFlags_347914;
extern unsigned int igi_347918;
extern unsigned int igi_34791c;
extern float igi_347920;
extern float igi_347924;
extern float igi_347928;
extern float igi_34792c;
extern float igi_347930;

extern unsigned long g_buildingCount;
extern int data_1d08c4;
extern int data_1d08c8;
extern char buf_217f48[];

extern const char text_1d0bfc[];
extern const char text_1d0c40[];
extern const char text_1d0c50[];
extern const char text_1d0c60[];
extern const char text_1d0c70[];
extern const char text_1d0c80[];
extern const char text_1d0c90[];
extern const char text_1d0ca0[];
}

static inline int *teamUnitCountPtr(int index) {
    #ifdef DR_PORT_LP64
    return reinterpret_cast<int *>(reinterpret_cast<char *>(&g_teamData[index]) + 292);
#else
    return reinterpret_cast<int *>(reinterpret_cast<char *>(&g_teamData[index]) + 0x108);
#endif
}

extern "C" void __fastcall provisional_sub_2a970() {
    if (!igi_347918) {
        igi_347918 = provisional_sub_71b40();
    }

    igi_347920 = (float)(provisional_sub_71b40() - igi_347918);
    if (igi_347920 > 0.0f) {
        igi_347924 += igi_347920;
        igi_34791c++;
        if (igi_34791c && !(igi_34791c % 15)) {
            igi_347928 = igi_347920;
            igi_34792c = 1000.0f / igi_347920;
            igi_347930 = 1000.0f / (igi_347924 / (float)igi_34791c);
        }
    }

    if (igidisp_debugFlags_347914 & 8) {
        sprintf(buf_217f48, text_1d0c50, Debug_GetTrackedPayloadBytes());
        provisional_sub_5a900(10, 300, (const unsigned char *)buf_217f48, 0, 0,
                              g_paletteRemaps, g_graphWorldClip, 0);

        int totalUnits = 0;
        for (int i = 0; i < 9; ++i) {
            totalUnits += *teamUnitCountPtr(i);
        }

        if (igidisp_debugFlags_347914 & 1) {
            sprintf(buf_217f48, text_1d0bfc,
                    *teamUnitCountPtr(0), *teamUnitCountPtr(1), *teamUnitCountPtr(2),
                    *teamUnitCountPtr(3), *teamUnitCountPtr(4), *teamUnitCountPtr(5),
                    *teamUnitCountPtr(6), *teamUnitCountPtr(7), *teamUnitCountPtr(8),
                    totalUnits);
        } else {
            sprintf(buf_217f48, text_1d0c40, totalUnits);
        }
        provisional_sub_5a900(10, 315, (const unsigned char *)buf_217f48, 0, 0,
                              g_paletteRemaps, g_graphWorldClip, 0);

        sprintf(buf_217f48, text_1d0c60, g_buildingCount);
        provisional_sub_5a900(10, 330, (const unsigned char *)buf_217f48, 0, 0,
                              g_paletteRemaps, g_graphWorldClip, 0);

        sprintf(buf_217f48, text_1d0c70, igi_347928);
        provisional_sub_5a900(10, 395, (const unsigned char *)buf_217f48, 0, 0,
                              g_paletteRemaps, g_graphWorldClip, 0);

        sprintf(buf_217f48, text_1d0c80, igi_34792c);
        provisional_sub_5a900(10, 410, (const unsigned char *)buf_217f48, 0, 0,
                              g_paletteRemaps, g_graphWorldClip, 0);

        sprintf(buf_217f48, text_1d0c90, igi_347930);
        provisional_sub_5a900(10, 425, (const unsigned char *)buf_217f48, 0, 0,
                              g_paletteRemaps, g_graphWorldClip, 0);

        if (Sound_GetCdTrack()) {
            unsigned int remaining;
            if (AIL_ms_count() < g_soundCdDeadline) {
                remaining = (g_soundCdDeadline - AIL_ms_count()) / 1000;
            } else {
                remaining = 0;
            }
            sprintf(buf_217f48, text_1d0ca0, Sound_GetCdTrack(),
                    remaining / 60, remaining % 60);
            provisional_sub_5a900(10, 440, (const unsigned char *)buf_217f48, 0, 0,
                                  g_paletteRemaps, g_graphWorldClip, 0);
        }

        Graph_FillBitmapRect(Graph_GetDrawBitmap(), g_graphWorldClip, 0,
                             data_1d08c4 * 10, 477, 10, 3, 22);
        data_1d08c4 += data_1d08c8;
        if (data_1d08c4 > 43 || data_1d08c4 < 0) {
            data_1d08c8 = -data_1d08c8;
        }
    }

    igi_347918 = provisional_sub_71b40();
}
