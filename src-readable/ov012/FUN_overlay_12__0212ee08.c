// FUN_overlay_12__0212ee08 - readable. matched: src/ov012/FUN_overlay_12__0212ee08.c
/* Dispatch per-frame input to the 2D list or 3D model preview mode. */
#define OV_SELF_0212EE08
#include "psz_ov012_b.h"

void CityFacB_Bestiary_Update(int *self) {
    int old;
    if (self[16] == 4 && self[9]) {
        old = self[60];
        switch (self[17]) {
        case 1:
            CityFacB_Bestiary_Update3DPreview(self);
            break;
        case 0:
            CityFacB_Bestiary_UpdateListMode(self);
            break;
        }
        if (old != self[60]) self[62] = 1;
    }
}
