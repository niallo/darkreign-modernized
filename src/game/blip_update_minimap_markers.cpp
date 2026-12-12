// GOG 2.1.0.46 DKREIGN.EXE RVA [0x55d90, 0x55e49) (185 bytes).
// Updates active minimap blip markers: shrinks circle blips according to their
// definition speed, resets radius and decrements remaining repeats when the
// radius reaches zero or below, marks exhausted blips expired, and unlinks and
// frees expired nodes from blipRecordCreateHead.

struct BlipDefinition {
    int form;
    int color;
    int life;
    int speed;
    int repeats;
};

struct BlipMarker {
    BlipDefinition *definition;
    unsigned char expired;
    float radius;
    int x;
    int y;
    int repeatsRemaining;
    BlipMarker *previous;
    BlipMarker *next;
};

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
extern BlipMarker *blipRecordCreateHead;

void __fastcall Blip_UpdateMinimapMarkers()
{
    BlipMarker *marker = blipRecordCreateHead;
    while (marker) {
        if (marker->definition->form == 0) {
            marker->radius += (float)(marker->definition->speed / -100);
            if (marker->radius <= 0.0f) {
                marker->radius = (float)marker->definition->life;
                marker->repeatsRemaining--;
            }
            marker->expired = (unsigned char)(marker->repeatsRemaining <= 0);
        }
        marker = marker->next;
    }

    marker = blipRecordCreateHead;
    while (marker) {
        BlipMarker *next = marker->next;
        if (marker->expired == 1) {
            BlipMarker *expired = marker;
            if (expired->previous) {
                expired->previous->next = expired->next;
            }
            if (expired->next) {
                expired->next->previous = expired->previous;
            }
            if (expired == blipRecordCreateHead) {
                blipRecordCreateHead = expired->next;
            }
            Game_FreeSlot(&expired);
        }
        marker = next;
    }
}
}
