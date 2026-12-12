// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x4b080, 0x4b0fb) (123 B).
// Queue @provisional_sub_4b080@20.
// Caller RVA 0x4d0b7 supplies team,x in ECX,EDX and y,width,height on stack.
struct BuildReservation {
    short x;
    short y;
    short width;
    short height;
};

extern "C" {
extern unsigned char g_buildReservationUsed[][32];
extern BuildReservation g_buildReservations[][32];

int __fastcall AIBuild_IsRectangleReserved(int team, int x, int y, int width, int height)
{
    int found = 0;
    BuildReservation *area = g_buildReservations[team];
    for (int slot = 0; slot < 32 && !found; ++slot, ++area) {
        if (g_buildReservationUsed[team][slot]) {
            int left = area->x;
            int top = area->y;
            if (x + width - 1 >= left && y + height - 1 >= top &&
                left + area->width > x && top + area->height > y) {
                found = 1;
            }
        }
    }
    return found;
}
}
