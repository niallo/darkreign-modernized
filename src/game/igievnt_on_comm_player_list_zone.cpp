// Recovery of IgiEvnt_OnCommPlayerListZone (GOG 2.1.0.46 DKREIGN.EXE RVA 0xb7ef0, 199 bytes)
// Zone event handler for the communications / alliance player list zone (zone 0x44).

#include "igizone.h"

struct IgiAllianceSlot {
    int active;
    int team;
    int available;
};

struct TeamActiveRecord {
    int active;
#ifdef DR_PORT_LP64
    unsigned char pad04[904 - 4];
#else
    unsigned char pad04[0x270];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamActiveRecord) == 904, "TeamActiveRecord LP64 stride");
#endif

extern "C" {

extern int g_igiInputMouseY;                   // RVA 0x346fbc
extern int g_igiInputEventType;                // RVA 0x346fc0
extern int g_igiAllianceSelectedRow;           // RVA 0x34729c
extern IgiAllianceSlot g_igiAllianceSlots[7];  // RVA 0x3474a8
extern TeamActiveRecord g_teamData[9];         // RVA 0x3611a0 (stride 0x274)

void __fastcall IgiDisp_DrawAllianceZones(int zoneId); // RVA 0x2e2d0

void __fastcall IgiEvnt_OnCommPlayerListZone(int event) {
    switch (event) {
        case 0:
            IgiDisp_DrawAllianceZones(0x44);
            break;

        case 1: {
            int i;
            for (i = 0; i < 7; i++) {
                if (g_igiAllianceSlots[i].active) {
                    if (!g_teamData[g_igiAllianceSlots[i].team].active) {
                        g_igiAllianceSlots[i].active = 0;
                    }
                }
            }
            if (g_igiAllianceSelectedRow != -1 &&
                !g_igiAllianceSlots[g_igiAllianceSelectedRow].active) {
                g_igiAllianceSelectedRow = -1;
            }
            break;
        }

        case 2:
            if (g_igiInputEventType == 0x200) {
                int row = (g_igiInputMouseY - zones[0x44].ly) / 18;
                if (row >= 6) {
                    row = 6;
                }
                if (g_igiAllianceSlots[row].active) {
                    g_igiAllianceSelectedRow = row;
                }
                IgiZone_Invalidate(0x44);
            }
            break;
    }
}

}
